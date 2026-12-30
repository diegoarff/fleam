// The shortcut in the Start menu of Windows. Paths are UTF-8.
#ifdef _WIN32
#include <stdint.h>
#include <windows.h>
#include <shlobj.h>

// Puts `text` into `out`, and answers its length there, or 0 when it does not fit.
static uint64_t put(const wchar_t *text, uint8_t *out, uint64_t room) {
    int n = WideCharToMultiByte(CP_UTF8, 0, text, -1, (char *)out, (int)room, NULL, NULL);
    return n > 0 ? (uint64_t)n - 1 : 0;
}

// Puts the folder of the user's Start menu into `out`, and answers the length of its path, or 0 without one.
uint64_t fleam_menu(uint8_t *out, uint64_t room) {
    wchar_t *path = NULL;
    uint64_t n = SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_Programs, KF_FLAG_CREATE, NULL, &path)) ? put(path, out, room) : 0;
    CoTaskMemFree(path);
    return n;
}

// Makes the shortcut `link` to the program `to`; or without `to`, puts the path that it leads to into `out`. Answers a length, or 0 when that failed.
uint64_t fleam_link(const uint8_t *link, uint64_t link_len, const uint8_t *to, uint64_t to_len, uint8_t *out, uint64_t room) {
    wchar_t names[2][4096] = {0}, there[4096] = {0};
    if (!MultiByteToWideChar(CP_UTF8, 0, (const char *)link, (int)link_len, names[0], 4095)) return 0;
    if (to_len && !MultiByteToWideChar(CP_UTF8, 0, (const char *)to, (int)to_len, names[1], 4095)) return 0;
    for (int i = 0; i < 2; i++) for (wchar_t *c = names[i]; *c; c++) if (*c == L'/') *c = L'\\';
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    uint64_t n = 0;
    IShellLinkW *l = NULL;
    IPersistFile *file = NULL;
    if (SUCCEEDED(CoCreateInstance(&CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, &IID_IShellLinkW, (void **)&l)) &&
        SUCCEEDED(IShellLinkW_QueryInterface(l, &IID_IPersistFile, (void **)&file))) {
        if (to_len) n = SUCCEEDED(IShellLinkW_SetPath(l, names[1])) && SUCCEEDED(IPersistFile_Save(file, names[0], TRUE));
        else if (SUCCEEDED(IPersistFile_Load(file, names[0], STGM_READ)) && IShellLinkW_GetPath(l, there, 4096, NULL, SLGP_RAWPATH) == S_OK) n = put(there, out, room);
    }
    if (file) IPersistFile_Release(file);
    if (l) IShellLinkW_Release(l);
    if (SUCCEEDED(com)) CoUninitialize();
    return n;
}
#endif
