// @decomp-ltcg
// Source Engine: CHLClient post-initialization routine.
#include "tier0/platform.h"

namespace
{
struct SkinTable
{
    u8 pad0[0x10];
    u64 count; // +0x10
};

extern "C" void* g_pAssetHook_167ED7BD0;
extern "C" SkinTable* g_pCamoSkins_14D40B2C0;

extern "C" void Client_Stub_1401B3280();
extern "C" void Client_InitEarly_14071CD00();
extern "C" u64 HashAlignedResourceName_14046CD60(const char* path);
extern "C" u64 HashUnalignedResourceName_14046CD70(const char* path);
extern "C" SkinTable* Pak_HashTableLookup_140442170(u64 hash);
extern "C" void Warning_1401EAF50(s32 channel, const char* fmt, const char* p, s32 maxCount);
extern "C" bool Subsys_InitA_1407A0760();
extern "C" void* GetParticleMgr_14072C760();
extern "C" bool CParticleMgr__Init_14072E7E0(void* mgr);
extern "C" void Subsys_InitB_140FB2F10();

static FORCEINLINE SkinTable* LoadCamoSkinsPak(const char* name)
{
    using HashFn = u64 (*)(const char*);
    HashFn fn = (reinterpret_cast<uintptr_t>(name) & 3)
        ? HashUnalignedResourceName_14046CD70
        : HashAlignedResourceName_14046CD60;
    u64 hash = fn(name);
    if (!hash)
        return reinterpret_cast<SkinTable*>(hash);
    return Pak_HashTableLookup_140442170(hash);
}
} // namespace

// @decomp va=0x1405b9f40 symbol=CHLClient_PostInit status=cleaned name=CHLClient::vfunc_3 subsys=physics
extern "C" DECOMP_NOINLINE s32 CHLClient_PostInit()
{
    Client_InitEarly_14071CD00();
    void* prevHook = g_pAssetHook_167ED7BD0;
    g_pAssetHook_167ED7BD0 = reinterpret_cast<void*>(&Client_Stub_1401B3280);
    const char* path = "texture_list/camo_skins.rpak";
    SkinTable* skins = LoadCamoSkinsPak(path);
    g_pCamoSkins_14D40B2C0 = skins;
    if (skins->count > 0x200)
        Warning_1401EAF50(5, "Too many skins in '%s' max is %d\n", path, 0x200);
    g_pAssetHook_167ED7BD0 = prevHook;
    if (!Subsys_InitA_1407A0760())
        return 0;
    if (!CParticleMgr__Init_14072E7E0(GetParticleMgr_14072C760()))
        return 0;
    Subsys_InitB_140FB2F10();
    return 1;
}
