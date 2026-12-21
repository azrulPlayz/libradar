// GTA3RadarIV v0.0.1 - kerangka: cek hook radar jalan di libR1.so (GTA III AML v1.8)
// Belum menggambar apa-apa. Tujuan: pastikan mod ter-load dan DrawMap/DrawBlips ke-hook.
#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/flogger.h>

MYMOD(net.haz.gta3radariv, GTA3 Radar IV, 0.0.1, Haz)
NEEDGAME(com.rockstargames.gta3)

static void* hGame = nullptr;
static int g_frames = 0;
FLogger flog("radar.txt"); // /sdcard/Documents/AMLModLogs/net.haz.gta3radariv/radar.txt

// void CRadar::DrawMap()  (static, tanpa argumen)
static void (*DrawMap_orig)() = nullptr;
static void DrawMap_hook()
{
    DrawMap_orig();
    if (++g_frames == 1)   flog.Info("DrawMap terpanggil (frame pertama)");
    if (g_frames == 600)   flog.Info("DrawMap terpanggil 600x, hook stabil");
}

// void CRadar::DrawBlips()
static void (*DrawBlips_orig)() = nullptr;
static int g_blipFrames = 0;
static void DrawBlips_hook()
{
    DrawBlips_orig();
    if (++g_blipFrames == 1) flog.Info("DrawBlips terpanggil (frame pertama)");
}

ON_MOD_LOAD()
{
    logger->SetTag("GTA3RadarIV");
    uintptr_t lib = aml->GetLib("libR1.so");
    hGame = aml->GetLibHandle("libR1.so");
    if (!lib || !hGame) { logger->Error("libR1.so tidak ketemu"); return; }

    void* pDrawMap   = (void*)aml->GetSym(hGame, "_ZN6CRadar7DrawMapEv");
    void* pDrawBlips = (void*)aml->GetSym(hGame, "_ZN6CRadar9DrawBlipsEv");
    flog.Info("libR1 base=%p DrawMap=%p DrawBlips=%p", (void*)lib, pDrawMap, pDrawBlips);

    if (pDrawMap)   aml->Hook(pDrawMap,   (void*)DrawMap_hook,   (void**)&DrawMap_orig);
    if (pDrawBlips) aml->Hook(pDrawBlips, (void*)DrawBlips_hook, (void**)&DrawBlips_orig);
    logger->Info("GTA3RadarIV v0.0.1 loaded");
}
