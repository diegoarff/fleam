#!/bin/bash
# Builds bin/fleam.exe and bin/fleam-window.exe on Linux, without Microsoft's SDK.
#
# Blood writes LLVM IR for Windows, clang compiles it, and lld-link links it with the import
# libraries of mingw-w64. Needs blood, python3 and Ubuntu's clang, lld and mingw-w64-x86-64-dev.
#
# BLOOD  the blood compiler                                  (default: blood)
# LLVM   the directory that holds clang and lld-link         (default: that of clang)
# MINGW  the root that mingw-w64 is installed under          (default: /)
# LINUX  the static fleam for Linux, which the window starts in WSL; without it, the window opens nothing there
set -euo pipefail
cd "$(dirname "$0")/../.."
llvm=${LLVM:-$(dirname "$(readlink -f "$(command -v clang)")")}
include=${MINGW:-}/usr/share/mingw-w64/include
lib=${MINGW:-}/usr/x86_64-w64-mingw32/lib
work=$(mktemp -d)
trap 'rm -r "$work"' EXIT

"$llvm/clang" --target=x86_64-pc-windows-msvc -O2 -c tools/windows/crt.c -o "$work/crt.obj"
"$llvm/lld-link" /lib /machine:x64 /def:tools/windows/more.def "/out:$work/more.lib"
python3 tools/windows/resources.py "$work/fleam.main.res"
python3 tools/windows/resources.py "$work/fleamwindow.main.res" ${LINUX:+"$LINUX"}

# build ENTRY SUBSYSTEM OUT LIBRARY|/OPTION...
build() {
  local entry=$1 subsystem=$2 out=$3 ir=$work/$1 flags libs=()
  shift 3
  "${BLOOD:-blood}" build "$entry" --emit-ir --target x86_64-pc-windows-msvc -o "$ir"
  flags=$(sed -n 's/^cflags: //p' "$ir/MANIFEST.txt")
  printf '%s\0' "$ir"/*.ll | xargs -0 -P "$(nproc)" -I{} "$llvm/clang" $flags -flto=thin -c {} -o {}.obj
  # The window's Direct3D and DirectWrite code, and its typeface.
  if [ -d "$ir/native" ]; then
    find "$ir/native" -name '*.c' -print0 | xargs -0 -P "$(nproc)" -I{} "$llvm/clang" \
      --target=x86_64-w64-windows-gnu -nostdlibinc -isystem "$include" -include tools/windows/d3d12_mingw.h \
      --embed-dir=window/font -O3 -march=x86-64-v3 -std=c23 -w -ffunction-sections -fdata-sections \
      -DWIN32_LEAN_AND_MEAN -DNOMINMAX -DUNICODE -D_UNICODE -DCOBJMACROS -D_UCRT -c {} -o {}.obj
  fi
  for l in kernel32 synchronization bcrypt ws2_32 "$@" ucrtbase ntdll; do
    case $l in /*) libs+=("$l") ;; *) libs+=("$lib/lib$l.a") ;; esac
  done
  find "$ir" -name '*.obj' > "$ir/objects"
  "$llvm/lld-link" /entry:mainCRTStartup "/subsystem:$subsystem" /nodefaultlib /Brepro /opt:ref /opt:icf /debug:none \
    /stack:8388608 "/out:$out" "@$ir/objects" "$work/crt.obj" "${libs[@]}" "$work/more.lib" "$ir.res"
}

mkdir -p bin
# Loading these takes longer than most runs of fleam.exe, and few runs call them.
build fleam.main console bin/fleam.exe shell32 advapi32 rstrtmgr /delayload:shell32.dll /delayload:advapi32.dll /delayload:rstrtmgr.dll
build fleamwindow.main windows bin/fleam-window.exe \
  d3d12 dxgi dwrite dcomp dwmapi imm32 ole32 oleaut32 dxguid uuid user32 gdi32 shell32 advapi32 rstrtmgr /delayload:rstrtmgr.dll
