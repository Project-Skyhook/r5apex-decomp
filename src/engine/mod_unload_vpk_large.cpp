// Source Engine: Unloads the VPK archive associated with the current level.
#include "tier0/platform.h"

struct FileSystem
{
    struct VTable
    {
        void *slots[83];
        void (*Unmount)(FileSystem *, void *);
        void *reserved[9];
        void (*Remove)(FileSystem *, const char *);
    } *vtable;
};

extern FileSystem *g_FileSystem_14D40B390;
extern void *g_LevelVPK_1671061C8;
extern char g_LevelPath_1671060C0[264];
extern float g_LevelMatrix_160697BB0[16];
extern void *volatile g_LevelState_14B37C978;
extern void (*g_Reset_14C1DF340)();
extern "C" void SetLevel_1403420B0(int);

// @decomp va=0x1403415a0 symbol=Mod_UnloadCurrentLevelVPK_1403415A0 status=cleaned name=Mod_UnloadCurrentLevelVPK subsys=engine_core
extern "C" DECOMP_NOINLINE void Mod_UnloadCurrentLevelVPK_1403415A0()
{
    if (!g_LevelVPK_1671061C8)
        return;

    g_FileSystem_14D40B390->vtable->Unmount(g_FileSystem_14D40B390, g_LevelVPK_1671061C8);
    SetLevel_1403420B0(0);
    g_LevelMatrix_160697BB0[0] = 1.0f;
    g_LevelMatrix_160697BB0[1] = 0.0f;
    g_LevelMatrix_160697BB0[2] = 0.0f;
    g_LevelMatrix_160697BB0[3] = 0.0f;
    g_LevelMatrix_160697BB0[4] = 0.0f;
    g_LevelMatrix_160697BB0[5] = 1.0f;
    g_LevelMatrix_160697BB0[6] = 0.0f;
    g_LevelMatrix_160697BB0[7] = 0.0f;
    g_LevelMatrix_160697BB0[8] = 0.0f;
    g_LevelMatrix_160697BB0[9] = 0.0f;
    g_LevelMatrix_160697BB0[10] = 1.0f;
    g_LevelMatrix_160697BB0[11] = 0.0f;
    g_LevelMatrix_160697BB0[12] = 0.0f;
    g_LevelMatrix_160697BB0[13] = 0.0f;
    g_LevelMatrix_160697BB0[14] = 0.0f;
    g_LevelMatrix_160697BB0[15] = 1.0f;
    g_LevelState_14B37C978 = nullptr;
    g_Reset_14C1DF340();
    g_FileSystem_14D40B390->vtable->Remove(g_FileSystem_14D40B390, g_LevelPath_1671060C0);
    SetLevel_1403420B0(0);
    g_LevelPath_1671060C0[0] = 0;
    g_LevelVPK_1671061C8 = nullptr;
}
