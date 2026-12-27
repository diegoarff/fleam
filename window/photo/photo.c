// The small picture that Windows has of a file: of photos, videos, documents, and whatever else a program shows it.
#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
#include <shlobj.h>
#include <shobjidl.h>

// Copies the picture of the file at `path`, at most `size` pixels wide and high, into `out` as RGBA rows.
// Answers its width and height in the halves of a number, or 0 when there is none.
uint64_t fleam_photo(const uint8_t *path, uint64_t len, int32_t size, uint8_t *out, uint64_t room) {
    wchar_t name[4096];
    int n = MultiByteToWideChar(CP_UTF8, 0, (const char *)path, (int)len, name, 4095);
    if (n <= 0) return 0;
    name[n] = 0;
    for (int i = 0; i < n; i++) if (name[i] == L'/') name[i] = L'\\';
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    uint64_t made = 0;
    IShellItemImageFactory *from = NULL;
    HBITMAP map = NULL;
    BITMAP info;
    SIZE box = {size, size};
    // Windows would download a file that is in the cloud to draw it.
    SIIGBF how = SIIGBF_THUMBNAILONLY;
    DWORD is = GetFileAttributesW(name);
    if (is != INVALID_FILE_ATTRIBUTES && is & (FILE_ATTRIBUTE_OFFLINE | FILE_ATTRIBUTE_RECALL_ON_OPEN | FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS)) how |= SIIGBF_INCACHEONLY;
    if (SUCCEEDED(SHCreateItemFromParsingName(name, NULL, &IID_IShellItemImageFactory, (void **)&from)) &&
        SUCCEEDED(IShellItemImageFactory_GetImage(from, box, how, &map)) &&
        GetObjectW(map, sizeof info, &info) && info.bmWidth > 0 && info.bmHeight > 0 &&
        (uint64_t)info.bmWidth * (uint64_t)info.bmHeight * 4 <= room) {
        BITMAPINFO want = {.bmiHeader = {sizeof(BITMAPINFOHEADER), info.bmWidth, -info.bmHeight, 1, 32, BI_RGB}};
        HDC dc = GetDC(NULL);
        if (GetDIBits(dc, map, 0, (UINT)info.bmHeight, out, &want, DIB_RGB_COLORS)) {
            made = (uint64_t)info.bmWidth << 32 | (uint64_t)info.bmHeight;
            for (uint64_t i = 0; i < (uint64_t)info.bmWidth * (uint64_t)info.bmHeight * 4; i += 4) {
                uint8_t blue = out[i];
                out[i] = out[i + 2];
                out[i + 2] = blue;
                out[i + 3] = 255;
            }
        }
        ReleaseDC(NULL, dc);
    }
    if (map) DeleteObject(map);
    if (from) IShellItemImageFactory_Release(from);
    if (SUCCEEDED(com)) CoUninitialize();
    return made;
}
#else
uint64_t fleam_photo(const uint8_t *path, uint64_t len, int32_t size, uint8_t *out, uint64_t room) {
    (void)path, (void)len, (void)size, (void)out, (void)room;
    return 0;
}
#endif
