// Radar Font - EuroScope plug-in
// The radar letters in the whole EuroScope, with nothing to install in Windows.
//  - The font is inside this DLL and is loaded only for this EuroScope. It has its own name ("Radar Font ES"), so it never mixes with an installed one.
//  - EuroScope, TopSky and Ground Radar ask Windows for a font called "EuroScope". That one request is answered with this font. Every other font stays as it was.
//  - No file and no registry value is changed. Unload the plug-in and EuroScope goes back to the installed font.
#include "win32.h"
#include "EuroScopePlugIn.h"
#include "font.h"
using namespace EuroScopePlugIn;

struct LogFontA { long h, w, esc, ori, weight; unsigned char it, ul, so, cs, op, cp, q, pf; char face[32]; };
typedef HFONT (WINAPI *MakeIndirect)(const LogFontA *);
typedef HFONT (WINAPI *Make)(int, int, int, int, int, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, const char *);
extern "C" {
__declspec(dllimport) BOOL WINAPI GetModuleHandleExA(DWORD, const char *, HINSTANCE *);
__declspec(dllimport) void *WINAPI GetModuleHandleA(const char *);
__declspec(dllimport) void *WINAPI GetProcAddress(void *, const char *);
__declspec(dllimport) BOOL WINAPI VirtualProtect(void *, DWORD, DWORD, DWORD *);
}

static const char *const NAME = "Radar Font ES";
static HANDLE g_loaded = 0;                                    // the font, while the plug-in is on
static MakeIndirect g_indirect = 0; static Make g_make = 0;     // the real Windows functions

static char Up(char c) { return c >= 'a' && c <= 'z' ? (char)(c - 32) : c; }
static bool Same(const char *a, const char *b) { while (*a && *b) if (Up(*a++) != Up(*b++)) return false; return *a == *b; }

static HFONT WINAPI OurIndirect(const LogFontA *l) {
    if (l && g_loaded && Same(l->face, "EuroScope")) { LogFontA k = *l; int i = 0; for (; NAME[i]; i++) k.face[i] = NAME[i]; k.face[i] = 0; if (HFONT f = g_indirect(&k)) return f; }
    return g_indirect(l);
}
static HFONT WINAPI OurMake(int h, int w, int esc, int ori, int weight, DWORD it, DWORD ul, DWORD so, DWORD cs, DWORD op, DWORD cp, DWORD q, DWORD pf, const char *face) {
    if (face && g_loaded && Same(face, "EuroScope")) if (HFONT f = g_make(h, w, esc, ori, weight, it, ul, so, cs, op, cp, q, pf, NAME)) return f;
    return g_make(h, w, esc, ori, weight, it, ul, so, cs, op, cp, q, pf, face);
}

// The programs that ask for the font. Each one keeps its own list of Windows functions (import table): in that list, and only there, the two that make fonts are changed.
static const char *const WHO[] = { 0, "CacheXDll.dll", "TopSky.dll", "GRplugin.dll" };   // 0 = EuroScope.exe
struct Slot { void **at; void *mod, *old, *mine; }; static Slot g_slot[8];

static void Put(void **at, void *v) { DWORD a = 0, b = 0; if (VirtualProtect(at, 4, 4, &a)) { *at = v; VirtualProtect(at, 4, a, &b); } }
static void Hook(Slot &s, void *mod, const char *fn, void *mine, void *real) {
    if (s.at && s.mod == mod) return; s.at = 0;                 // already done, unless the program was loaded again
    unsigned char *m = (unsigned char *)mod; if (!m || m[0] != 'M' || m[1] != 'Z') return; unsigned char *nt = m + *(DWORD *)(m + 0x3c);
    if (nt[0] != 'P' || nt[1] != 'E' || *(unsigned short *)(nt + 24) != 0x10b) return; const DWORD rva = *(DWORD *)(nt + 24 + 104); if (!rva) return;
    for (DWORD *d = (DWORD *)(m + rva); d[3]; d += 5) {          // { names, date, chain, dll, addresses }
        if (!d[0] || !Same((const char *)(m + d[3]), "GDI32.dll")) continue; DWORD *n = (DWORD *)(m + d[0]); void **a = (void **)(m + d[4]);
        for (; *n; n++, a++) if (!(*n & 0x80000000UL) && Same((const char *)(m + *n + 2), fn)) { if (*a != real) return; s.old = *a; s.mine = mine; s.mod = mod; Put(a, mine); s.at = a; return; }   // another plug-in is already there: leave it
    }
}
static void HookAll() { for (int i = 0; i < 4; i++) if (void *m = GetModuleHandleA(WHO[i])) { Hook(g_slot[i * 2], m, "CreateFontIndirectA", (void *)OurIndirect, (void *)g_indirect); Hook(g_slot[i * 2 + 1], m, "CreateFontA", (void *)OurMake, (void *)g_make); } }
static void UnhookAll() {
    for (Slot &s : g_slot) if (s.at) {
        HINSTANCE m = 0; const bool here = GetModuleHandleExA(6, (const char *)s.at, &m) && (void *)m == s.mod;
        if (here && *s.at == s.mine) Put(s.at, s.old);
        else if (here) GetModuleHandleExA(5, (const char *)&UnhookAll, &m);     // another plug-in was placed on top of this one and still calls it: keep this DLL in memory
        s.at = 0;
    }
}

class RadarFont : public CPlugIn {
public:
    RadarFont() : CPlugIn(COMPATIBILITY_CODE, "Radar Font", "1.0", "Pedro Pinto", "(c) 2026-2027 Pedro Pinto") {
        void *gdi = GetModuleHandleA("GDI32.dll"); DWORD n = 0; g_indirect = (MakeIndirect)GetProcAddress(gdi, "CreateFontIndirectA"); g_make = (Make)GetProcAddress(gdi, "CreateFontA");
        if (g_indirect && g_make) g_loaded = AddFontMemResourceEx((void *)g_font, (DWORD)sizeof(g_font), 0, &n);
        if (g_loaded) HookAll(); DisplayUserMessage("Message", "Radar Font", g_loaded ? "Loaded." : "The font could not be loaded.", true, false, false, false, false);
    }
    virtual ~RadarFont() { UnhookAll(); if (g_loaded) RemoveFontMemResourceEx(g_loaded); g_loaded = 0; }
    virtual void OnTimer(int) { if (g_loaded) HookAll(); }       // TopSky and Ground Radar may be loaded after this one
};
static RadarFont *g_me = 0;
void __declspec(dllexport) EuroScopePlugInInit(CPlugIn **p) { *p = g_me = new RadarFont(); }
void __declspec(dllexport) EuroScopePlugInExit(void) { delete g_me; g_me = 0; }
