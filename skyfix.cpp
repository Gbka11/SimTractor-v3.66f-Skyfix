// skyfix.cpp v1.0.1 - makes the skybox follow the camera exactly in SimTractor 3.5 (V3.66f), ASI mod.
// Author: Sponge (Gbka). License: MIT (see LICENSE).
//
// Problem: the skybox ("SkyAround", a 3D Entity driven by the "Sky Around" building block in the Meteo script)
// lags behind the camera by a frame, which is visible when the camera moves fast (and with the free camera).
// Fix: after the game scripts have run and before the frame is rendered, the skybox object is moved to the
// position of the active camera.
//
// Engine calls (same as freecam.asi; CK2.dll / Virtools 3.5 vtable offsets):
//   CKContext::GetPlayerRenderContext (CK2 export); render context vtable +0x190 = get active camera [H];
//   3D entity vtable +0x120 GetPosition, +0x11C SetPosition [P/H]; object table: ctx+0x1AC (+0x28 count, +0x2C array), name at obj+0x08, class id via vtable +0x14 (33 = 3D Entity).
// Works with or without freecam.asi (it reads whichever camera is active).
//
// Build (x86 Native Tools prompt):  cl /nologo /LD /O2 /MT /EHa skyfix.cpp /Fe:skyfix.asi user32.lib
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#pragma comment(lib, "user32.lib")

typedef int   (__fastcall *M_I_V)(void*, void*);
typedef void* (__fastcall *M_P_V)(void*, void*);
typedef unsigned (__fastcall *V_U_V)(void*, void*);
typedef void  (__fastcall *F_GetPos)(void*, void*, float*, void*);
typedef void  (__fastcall *F_SetPos)(void*, void*, const float*, void*, int);
#define VF(o, off) ((*(void***)(o))[(off) / 4])
#define RD(T, p, off) (*(T*)((BYTE*)(p) + (off)))

static M_I_V IsInLoad; static M_P_V GetPlayerRC;
static void* g_ctx;
static char g_log[MAX_PATH], g_ini[MAX_PATH], g_name[64] = "SkyAround";
static int g_ready, g_failed, g_enabled = 1, g_logN = 0, g_logMax = 0;
static void* g_sky[8]; static int g_skyIdx[8], g_nSky, g_scan, g_lastReported = -1;

static void Log(const char* fmt, ...)
{
    FILE* f = fopen(g_log, "a"); if (!f) return;
    SYSTEMTIME st; GetLocalTime(&st);
    fprintf(f, "[%02u:%02u:%02u.%03u] ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    va_list ap; va_start(ap, fmt); vfprintf(f, fmt, ap); va_end(ap);
    fputc('\n', f); fclose(f);
}
static int IniI(const char* s, const char* k, int d) { char b[64]; GetPrivateProfileStringA(s, k, "", b, sizeof(b), g_ini); return b[0] ? atoi(b) : d; }
static int Exc(EXCEPTION_POINTERS*) { return EXCEPTION_EXECUTE_HANDLER; }
static int ObjTable(void*** arr, int* cnt)
{
    void* om = RD(void*, g_ctx, 0x1AC); if (!om) return 0;
    *cnt = RD(int, om, 0x28); *arr = RD(void**, om, 0x2C);
    return *arr && *cnt > 0;
}
static int ClassOf(void* p) { return (int)((V_U_V)VF(p, 0x14))(p, 0); }
static const char* NameOf(void* p) { const char* n = RD(char*, p, 0x08); return n ? n : ""; }
static void* RC() { return GetPlayerRC(g_ctx, 0); }

static void Scan()
{
    g_nSky = 0; void** a; int c; if (!ObjTable(&a, &c)) return;
    for (int i = 1; i < c && g_nSky < 8; i++) {
        void* p = a[i]; if (!p) continue;
        const char* n = NameOf(p); if (strncmp(n, g_name, strlen(g_name)) != 0) continue;
        if (ClassOf(p) != 33) continue;
        g_sky[g_nSky] = p; g_skyIdx[g_nSky] = i; g_nSky++;
    }
    if (g_nSky != g_lastReported) { g_lastReported = g_nSky; Log("scan: found %d object(s) named '%s*' (3D Entity)", g_nSky, g_name); }
}
static void Tick()
{
    if (IsInLoad(g_ctx, 0)) { g_scan = 0; g_nSky = 0; return; }
    if (!g_nSky) { if (g_scan <= 0) { Scan(); g_scan = 120; } else g_scan--; }   // look for the skybox (retry every ~2 s while it is not there)
    if (!g_nSky) return;
    void** a; int c; if (!ObjTable(&a, &c)) return;
    void* rc = RC(); if (!rc) return;
    void* cam = ((M_P_V)VF(rc, 0x190))(rc, 0); if (!cam) return;
    float cp[3]; ((F_GetPos)VF(cam, 0x120))(cam, 0, cp, NULL);
    for (int k = 0; k < g_nSky; k++) {
        if (g_skyIdx[k] >= c || a[g_skyIdx[k]] != g_sky[k]) { g_nSky = 0; g_scan = 0; return; }   // object gone (scene change) -> rescan
        void* s = g_sky[k]; float sp[3]; ((F_GetPos)VF(s, 0x120))(s, 0, sp, NULL);
        float dx = sp[0]-cp[0], dy = sp[1]-cp[1], dz = sp[2]-cp[2]; float d = sqrtf(dx*dx + dy*dy + dz*dz);
        if (g_logN < g_logMax && d > 0.01f) { g_logN++; Log("sky[%d] (%.3f,%.3f,%.3f) camera (%.3f,%.3f,%.3f) offset %.3f", k, sp[0], sp[1], sp[2], cp[0], cp[1], cp[2], d); }
        if (d > 0.0001f) ((F_SetPos)VF(s, 0x11C))(s, 0, cp, NULL, 0);
    }
}
extern "C" __declspec(dllexport) void __cdecl ModOnInit(void* ctx)
{
    g_ctx = ctx;
    g_enabled = IniI("General", "Enabled", 1); g_logMax = IniI("General", "LogSamples", 0);
    GetPrivateProfileStringA("General", "ObjectName", "SkyAround", g_name, sizeof(g_name), g_ini);
    HMODULE m = GetModuleHandleA("CK2.dll"); if (!m) { Log("CK2.dll not found"); g_failed = 1; return; }
    IsInLoad = (M_I_V)GetProcAddress(m, "?IsInLoad@CKContext@@QAEHXZ");
    GetPlayerRC = (M_P_V)GetProcAddress(m, "?GetPlayerRenderContext@CKContext@@QAEPAVCKRenderContext@@XZ");
    if (!IsInLoad || !GetPlayerRC) { Log("required CK2 exports not found"); g_failed = 1; return; }
    g_ready = 1; Log("init OK: enabled=%d object='%s'", g_enabled, g_name);
}
extern "C" __declspec(dllexport) void __cdecl ModOnPostProcess(void* ctx)
{
    if (!g_ready || g_failed || !g_enabled) return;
    g_ctx = ctx; static int errs = 0;
    __try { Tick(); } __except (Exc(GetExceptionInformation())) {
        Log("EXCEPTION"); g_nSky = 0; g_scan = 600; if (++errs >= 3) { g_failed = 1; Log("module disabled after 3 exceptions"); }
    }
}
BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(h);
        char d[MAX_PATH]; GetModuleFileNameA(h, d, MAX_PATH);
        char* s = strrchr(d, '\\'); if (s) s[1] = 0;
        _snprintf(g_log, sizeof(g_log), "%sskyfix.log", d);
        _snprintf(g_ini, sizeof(g_ini), "%sskyfix.ini", d);
        Log("---- skyfix.asi v1.0.1 ----");
    }
    return TRUE;
}
