// fontset.exe "<new file.ttf>" "<EuroScope.ttf>" "<EuroScope>": puts a font in Windows and makes sure that it is the one in use.
//   Used by the installers. Any other font with the same name is taken out of use first: a second copy in the Fonts folder (EuroScope_0.ttf) or one installed only for this user.
//   Windows also loads, when it starts, files of the Fonts folder that are in no list: the old ones have to leave the folder. The last old one is kept in ProgramData\Radar Font.
//   The new font always stays with the file name of the old one: if EuroScope.ttf is missing, the shortcut of EuroScope repairs the installation when it is opened and puts the old font
//   back. A file that Windows does not let go is replaced at the next start. The date of change is later than the one of creation, so that a repair leaves the file as it is.
//   Returns 0 = the new font is already in use, 1 = it will be after a restart, 2 = it could not be written. What it found and did is in %TEMP%\radar-font.txt
#include <windows.h>
#include <shlobj.h>
#include <stdio.h>
#include <string>
#include <vector>
typedef std::wstring W; typedef std::vector<unsigned char> B;
static const wchar_t *const KEY = L"Software\\Microsoft\\Windows NT\\CurrentVersion\\Fonts";
static W g_log;
static void say(const W &s) { g_log += s + L"\r\n"; }
static B rd(const W &p) {
    B b; HANDLE h = CreateFileW(p.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, 0, 0); if (h == INVALID_HANDLE_VALUE) return b;
    DWORD n = GetFileSize(h, 0), k = 0; if (n && n < 60000000) { b.resize(n); if (!ReadFile(h, b.data(), n, &k, 0) || k != n) b.clear(); } CloseHandle(h); return b;
}
static unsigned u16(const B &b, size_t i) { return i + 1 < b.size() ? b[i] << 8 | b[i + 1] : 0; }
static unsigned u32(const B &b, size_t i) { return u16(b, i) << 16 | u16(b, i + 2); }
static W name(const B &b, unsigned id) {                                  // a name of the font (1 = family, 5 = version)
    if (b.size() < 12) return L""; const unsigned n = u16(b, 4); W o;
    for (unsigned i = 0; i < n; i++) if (12 + i * 16 + 16 <= b.size() && u32(b, 12 + i * 16) == 0x6E616D65) {
        const size_t t = u32(b, 12 + i * 16 + 8); const unsigned c = u16(b, t + 2); const size_t s = t + u16(b, t + 4);
        for (unsigned j = 0; j < c; j++) { const size_t r = t + 6 + j * 12; if (u16(b, r + 6) != id || u16(b, r) != 3) continue; const unsigned l = u16(b, r + 8); const size_t q = s + u16(b, r + 10); W v; for (unsigned k = 0; k + 1 < l; k += 2) v += (wchar_t)u16(b, q + k); if (o.empty() || u16(b, r + 4) == 1033) o = v; }
    }
    return o;
}
static bool same(const W &a, const W &b) { return lstrcmpiW(a.c_str(), b.c_str()) == 0; }
static int off(const W &p) { int n = 0; while (n < 40 && RemoveFontResourceW(p.c_str())) n++; return n; }     // out of use
static W num(int n) { wchar_t t[16]; wsprintfW(t, L"%d", n); return t; }
struct Reg { HKEY k; W n, d; };
static std::vector<W> files(const W &dir, const W &face) {                // the fonts of a folder that have this name
    std::vector<W> P; WIN32_FIND_DATAW d; HANDLE h = FindFirstFileW((dir + L"*.ttf").c_str(), &d); if (h == INVALID_HANDLE_VALUE) return P;
    do { if (!d.nFileSizeHigh && d.nFileSizeLow < 400000 && same(name(rd(dir + d.cFileName), 1), face)) P.push_back(dir + d.cFileName); } while (FindNextFileW(h, &d)); FindClose(h); return P;
}
static bool ends(const W &a, const W &b) { return a.size() >= b.size() && same(a.substr(a.size() - b.size()), b); }
static void unplan(const W &p) {                                          // forget what was left for the next start about this file (by an earlier installation)
    static const wchar_t *const K = L"SYSTEM\\CurrentControlSet\\Control\\Session Manager", *const V = L"PendingFileRenameOperations"; HKEY h; if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, K, 0, KEY_READ | KEY_SET_VALUE, &h)) return;
    DWORD n = 0, t = 0; if (!RegQueryValueExW(h, V, 0, &t, 0, &n) && t == REG_MULTI_SZ && n > 4) {
        std::vector<wchar_t> b(n / 2 + 2, 0); DWORD m = n; if (!RegQueryValueExW(h, V, 0, &t, (BYTE *)b.data(), &m)) {
            const size_t e = m / 2; W o; int cut = 0; for (size_t i = 0; i < e && b[i];) { const W a = &b[i]; i += a.size() + 1; const W c = i < e ? W(&b[i]) : W(); i += c.size() + 1; if (ends(a, p) || ends(c, p) || ends(a, p + L".new") || ends(a, p + L".old")) { cut++; continue; } o += a; o += L'\0'; o += c; o += L'\0'; }
            if (cut) { o += L'\0'; if (o.size() > 1) RegSetValueExW(h, V, 0, REG_MULTI_SZ, (const BYTE *)o.c_str(), (DWORD)o.size() * 2); else RegDeleteValueW(h, V); say(L"  forgotten: " + num(cut) + L" left for the next start"); }
        }
    }
    RegCloseKey(h);
}
static void stamp(const W &p) {                                           // created yesterday, changed now
    HANDLE h = CreateFileW(p.c_str(), FILE_WRITE_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, 0, 0); if (h == INVALID_HANDLE_VALUE) return; FILETIME w; GetSystemTimeAsFileTime(&w); ULARGE_INTEGER q; q.LowPart = w.dwLowDateTime; q.HighPart = w.dwHighDateTime; q.QuadPart -= 864000000000ULL; FILETIME c = { q.LowPart, q.HighPart }; SetFileTime(h, &c, 0, &w); CloseHandle(h);
}
static bool out(const W &p, bool plan) {                                  // out of the folder, now or (plan) when Windows starts again
    SetFileAttributesW(p.c_str(), FILE_ATTRIBUTE_NORMAL); if (DeleteFileW(p.c_str())) { say(L"  deleted " + p); return true; }
    const W o = p + L".old"; if (MoveFileExW(p.c_str(), o.c_str(), MOVEFILE_REPLACE_EXISTING)) { MoveFileExW(o.c_str(), 0, MOVEFILE_DELAY_UNTIL_REBOOT); say(L"  renamed " + p); return true; }
    say(L"  in use " + p + (plan && MoveFileExW(p.c_str(), 0, MOVEFILE_DELAY_UNTIL_REBOOT) ? L": leaves at the next start" : L"")); return false;
}
static std::vector<Reg> list() {
    std::vector<Reg> v; const HKEY R[2] = { HKEY_LOCAL_MACHINE, HKEY_CURRENT_USER };
    for (HKEY r : R) { HKEY h; if (RegOpenKeyExW(r, KEY, 0, KEY_READ, &h)) continue; for (DWORD i = 0;; i++) { wchar_t a[400], d[800]; DWORD na = 400, nd = sizeof d - 2, t = 0; ZeroMemory(d, sizeof d); const LONG e = RegEnumValueW(h, i, a, &na, 0, &t, (BYTE *)d, &nd); if (e == ERROR_NO_MORE_ITEMS) break; if (!e && t == REG_SZ) v.push_back({ r, a, d }); } RegCloseKey(h); } return v;
}
static B used(const W &face) {                                           // the file of the font that Windows gives for this name
    B b; HDC dc = CreateCompatibleDC(0); HFONT f = CreateFontW(13, 0, 0, 0, 0, 0, 0, 0, EASTEUROPE_CHARSET, 0, 0, 0, 0, face.c_str()); HGDIOBJ o = SelectObject(dc, f); wchar_t t[64] = L""; GetTextFaceW(dc, 64, t);
    if (same(t, face)) { const DWORD n = GetFontData(dc, 0, 0, 0, 0); if (n != GDI_ERROR && n) { b.resize(n); if (GetFontData(dc, 0, 0, b.data(), n) != n) b.clear(); } } SelectObject(dc, o); DeleteObject(f); DeleteDC(dc); return b;
}
static int go(const W &src, const W &file, const W &face) {
    wchar_t t[MAX_PATH]; GetWindowsDirectoryW(t, MAX_PATH); const W dir = W(t) + L"\\Fonts\\"; const B nw = rd(src); if (nw.empty()) { say(L"cannot read " + src); return 2; }
    const std::vector<Reg> R = list(); std::vector<W> P = files(dir, face); if (GetEnvironmentVariableW(L"LOCALAPPDATA", t, MAX_PATH)) for (const W &q : files(W(t) + L"\\Microsoft\\Windows\\Fonts\\", face)) P.push_back(q);
    for (const Reg &r : R) {                                              // every font with this name that is in the lists of Windows
        const W p = r.d.find(L'\\') == W::npos ? dir + r.d : r.d; const bool nm = r.n.size() > face.size() && same(r.n.substr(0, face.size()), face) && r.n[face.size()] == L' '; if (!nm && !same(name(rd(p), 1), face)) continue;
        say((r.k == HKEY_CURRENT_USER ? L"user: " : L"windows: ") + r.n + L" = " + r.d + L"  [" + name(rd(p), 5) + L"]  out of use x" + num(off(p) + (p == r.d ? 0 : off(r.d))));
        HKEY h; if (!RegOpenKeyExW(r.k, KEY, 0, KEY_SET_VALUE, &h)) { RegDeleteValueW(h, r.n.c_str()); RegCloseKey(h); }
    }
    for (const W &p : P) say(L"file: " + p + L"  [" + name(rd(p), 5) + L"]  out of use x" + num(off(p)));
    SendNotifyMessageW(HWND_BROADCAST, WM_FONTCHANGE, 0, 0); Sleep(300);
    if (GetEnvironmentVariableW(L"ProgramData", t, MAX_PATH)) for (const W &p : P) if (rd(p) != nw) { const W k = W(t) + L"\\Radar Font"; CreateDirectoryW(k.c_str(), 0); CopyFileW(p.c_str(), (k + L"\\before.ttf").c_str(), FALSE); }
    const W p = dir + file; unplan(p); for (const W &q : P) if (!same(q, p)) { unplan(q); out(q, true); }
    bool ok = rd(p) == nw, later = false; if (!ok) { if (GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES) out(p, false); ok = CopyFileW(src.c_str(), p.c_str(), TRUE) && rd(p) == nw; }
    if (ok) stamp(p); else {                                              // Windows does not let the old one go: they change places at the next start
        const W n = p + L".new"; DeleteFileW(n.c_str()); ok = CopyFileW(src.c_str(), n.c_str(), FALSE) && rd(n) == nw; stamp(n); ok = ok && MoveFileExW(n.c_str(), p.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_DELAY_UNTIL_REBOOT); later = ok; say(ok ? L"  the new one takes its place at the next start" : L"  could not be replaced"); }
    if (!ok) return 2; HKEY h; if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, KEY, 0, KEY_SET_VALUE, &h)) { say(L"no permission"); return 2; }
    const LONG e = RegSetValueExW(h, (face + L" (TrueType)").c_str(), 0, REG_SZ, (const BYTE *)file.c_str(), (DWORD)(file.size() + 1) * 2); RegCloseKey(h); if (e) { say(L"no permission"); return 2; }
    const int a = AddFontResourceW(p.c_str()); SendNotifyMessageW(HWND_BROADCAST, WM_FONTCHANGE, 0, 0); say(L"new: " + p + L"  [" + name(nw, 5) + L"]  fonts added " + num(a));
    const B u = used(face); const bool in = !later && u == nw; say(in ? L"in use: the new one" : L"in use: [" + name(u, 5) + L"], " + num((int)u.size()) + L" bytes: restart"); return in ? 0 : 1;
}
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    int n = 0; LPWSTR *v = CommandLineToArgvW(GetCommandLineW(), &n); if (n < 4) return 2; say(W(v[3]) + L"  <-  " + v[1]); const int r = go(v[1], v[2], v[3]); say(L"result " + num(r)); say(L"");
    wchar_t t[MAX_PATH]; GetTempPathW(MAX_PATH, t); HANDLE h = CreateFileW((W(t) + L"radar-font.txt").c_str(), FILE_APPEND_DATA, FILE_SHARE_READ, 0, OPEN_ALWAYS, 0, 0);
    if (h != INVALID_HANDLE_VALUE) { DWORD k; if (GetFileSize(h, 0) == 0) WriteFile(h, "\xFF\xFE", 2, &k, 0); WriteFile(h, g_log.c_str(), (DWORD)g_log.size() * 2, &k, 0); CloseHandle(h); } return r;
}
