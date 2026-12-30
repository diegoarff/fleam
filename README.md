![fleam: see what fills your disk, and free it](docs/banner.jpg)

fleam is a free disk analyzer and cleaner for Windows and Linux, with no installer. Use `fleam-window` as a desktop app, or `fleam` from the command line.

fleam deletes for good only what a tool can rebuild, and only after you confirm the list. Everything else goes to the trash or the Recycle Bin.

[![Map of a home folder beside the list of what can go](docs/window.png)](docs/fleam.mp4)

[Watch the film](docs/fleam.mp4) (75 seconds, with sound), or [try the map in your browser](https://diegoarff.github.io/fleam/).

## What you can do

- See your disk as a map with photo and video previews. Press `V` to stack folders in layers, and `L` to color by age.
- Clear build folders like `node_modules` and `target` in projects idle for 14 days, plus package caches, or pick how much space you need.
- Review old files, duplicates, games and Windows programs you no longer open, downloaded AI models, git worktrees, and what is new this week.
- Search by name, kind, size, and age, such as `videos >1gb >1y`.
- Put trashed files back with Ctrl+Z.
- [Update](docs/manual.md#updates) from the app or with `fleam update`, and read what changed first.
- Protect folders that fleam must never delete, and [set](docs/manual.md#settings) how both programs behave.
- Remove Windows programs through their own uninstaller, and games through Steam.
- Look into WSL from the Windows app, clean it up there, and see how much of its disk Windows could have back.
- Look into a Linux [server](docs/manual.md#look-into-a-server) over SSH and clean it up from your desktop.

## Download

Download your file from the [latest release](https://github.com/diegoarff/fleam/releases/latest) and run it. The x64 programs need AVX2, and there is no macOS version.

| System | Desktop app | Command |
| --- | --- | --- |
| Windows 10 and 11 | `fleam-window.exe` | `fleam.exe` |
| Linux, x64 | `fleam-window-linux-x64` | `fleam-linux-x64` |
| Linux, ARM64 | not yet | `fleam-linux-arm64` |

- Windows programs are unsigned, so Windows may ask before starting them.
- On Linux, run `chmod +x` first. `fleam-window` needs a Vulkan driver and glibc 2.38 or newer, as in Ubuntu 24.04. `fleam` runs on any distribution, though nobody has run the ARM64 program on real hardware yet.

## Speed

fleam saves every scan, so repeat questions about the same disk take a fraction of a second.

| | Linux home, 7.3 million entries | Windows C:, 2 million entries |
| --- | ---: | ---: |
| fleam, asked again | 0.13 s | 0.13 s |
| fleam, first scan | 4.8 s | 7.7 s |
| fleam, first scan as administrator | | 1.6 s |
| WizTree, as administrator | | 4.2 s |
| gdu | 5.7 s | 14 s |
| dust | 14 s | 37 s |

One 8-core PC ran these tests, Linux under WSL 2, with file tables in memory. Only the administrator scans read theirs from the SSD. The [manual](docs/manual.md#speed) has more tools and the method.

## Command line

```console
$ fleam ~                    # what fills it, what can go, the largest files
$ fleam files ~ --older 90   # large files unchanged for 90 days
$ fleam copies ~             # duplicate files
$ fleam grew ~               # what grew since an earlier scan
$ fleam clean ~              # plan what would go and what it frees
$ fleam clean ~ --yes        # delete what the last plan lists
$ fleam trash --move FILE    # move files and folders to the trash; --restore puts them back
```

Every command takes `--json`. For coding agents, copy the `skill` folder into your agent's skills as `fleam` and read [`skill/SKILL.md`](skill/SKILL.md).

fleam skips any folder that a program uses, that holds git-tracked files, or that changed since the plan. The [manual](docs/manual.md#what-clean-deletes) lists every check.

## Build

Build from source with [Blood](https://blood-lang.org) 0.0.28. See the [manual](docs/manual.md#build) for `fleam-window` dependencies and building for Windows on Linux.

```console
$ blood build fleam.main -o bin/fleam
$ blood build fleamwindow.main -o bin/fleam-window
```

## License

[MIT](LICENSE). `pkg` holds Blood's `ui` package, also [MIT](pkg/LICENSE). Bundled fonts use the SIL Open Font License: [IBM Plex Sans](window/font/OFL.txt), renamed as its license requires, and [OpenMono](window/font/OFL-OpenMono.txt). The Linux desktop app contains [wgpu-native](https://github.com/gfx-rs/wgpu-native), under MIT or Apache 2.0.

Music in the film: "The Narrative Changes" by [Revolution Void](https://freemusicarchive.org/music/Revolution_Void/), [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/). Shortened, with sound effects added.
