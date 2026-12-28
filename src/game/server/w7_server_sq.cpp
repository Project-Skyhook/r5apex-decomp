// Server-side Squirrel entity native binding wrappers.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

struct CCollisionPropFlags
{
    u32 pad_bits : 14;
    u32 m_bFlag14 : 1;
    u32 rest_bits : 17;
};

struct CCollisionEntS
{
    u8 pad_00[0x58];
    s16 m_nEdict;             // +0x58
    u8 pad_5a[0x2ce];
    u8 m_CollisionProp[0x28]; // +0x328
    u32 m_nSolidFlags;        // +0x350
    u8 pad_354[0x2cc];
    u32 m_hEnt620;            // +0x620
    u8 pad_624[0x79e];
    u8 m_bFlagDC2;            // +0xdc2
};

struct CEdictChangeInfoS
{
    u8 pad_00[0x40];
    s16 m_Flags[1];           // +0x40
};

struct CGlobalVarsServerS
{
    u8 pad_00[0x10];
    f32 m_flCurTime;          // +0x10
    u8 pad_14[0x64];
    CEdictChangeInfoS* m_pChangeInfo; // +0x78
};

struct CEntInfoS
{
    void* m_pEntity;          // +0x00
    s32 m_nSerial;            // +0x08
    u8 pad_0c[0x24];
}; // size 0x30

struct IStringTableS
{
    void** vtable;
    const char* GetStr418(u16 idx) { return reinterpret_cast<const char*(*)(IStringTableS*, u16)>(vtable[0x418 / 8])(this, idx); }
    const char* GetStr420(u16 idx) { return reinterpret_cast<const char*(*)(IStringTableS*, u16)>(vtable[0x420 / 8])(this, idx); }
    s32 GetInt470(u16 idx) { return reinterpret_cast<s32(*)(IStringTableS*, u16)>(vtable[0x470 / 8])(this, idx); }
};

extern "C" CGlobalVarsServerS* g_pGlobalsServer;
extern "C" CEntInfoS g_ServerEntInfo[];
extern "C" IStringTableS* g_pServerNetStrings;
extern "C" void* g_pServerFieldOffsets;
extern "C" u32 g_nServerOff_A;
extern "C" u32 g_nServerOff_B;

extern "C" void SQ_PushString_141061A50(VM* vm, const char* s, s32 len);
extern "C" void Entity_UpdateDC2_140cc91b0(void* ent);

static FORCEINLINE s32 FinishS(VM* vm, s32 nret)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return nret;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE void NetworkStateChanged_S(CCollisionEntS* ent)
{
    if (ent->m_nEdict != -1)
    {
        _InterlockedOr16(&g_pGlobalsServer->m_pChangeInfo->m_Flags[ent->m_nEdict], 0x200);
    }
}

// @decomp va=0x140e72ab0 symbol=SQ_Ent_GetStr420_140e72ab0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Ent_GetStr420_140e72ab0(VM* vm)
{
    CCollisionEntS* ent;
    if (!SQ_GetReceiver_1410586E0(vm, reinterpret_cast<void**>(&ent)))
        return -1;
    const char* s = g_pServerNetStrings->GetStr420(static_cast<u16>(ent->m_nEdict));
    SQ_PushString_141061A50(vm, s, -1);
    return FinishS(vm, 1);
}

// @decomp va=0x140e72b50 symbol=SQ_Ent_GetStr418_140e72b50 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Ent_GetStr418_140e72b50(VM* vm)
{
    CCollisionEntS* ent;
    if (!SQ_GetReceiver_1410586E0(vm, reinterpret_cast<void**>(&ent)))
        return -1;
    const char* s = g_pServerNetStrings->GetStr418(static_cast<u16>(ent->m_nEdict));
    SQ_PushString_141061A50(vm, s, -1);
    return FinishS(vm, 1);
}

// @decomp va=0x140e79f30 symbol=SQ_Ent_GetFloatOffA_140e79f30 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Ent_GetFloatOffA_140e79f30(VM* vm)
{
    return GetFloat(vm, [](void* p) {
        u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(p) + 0x5f08);
        return *reinterpret_cast<f32*>(sub + g_nServerOff_A);
    });
}

// @decomp va=0x140e79ff0 symbol=SQ_Ent_GetFloatOffB_140e79ff0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Ent_GetFloatOffB_140e79ff0(VM* vm)
{
    return GetFloat(vm, [](void* p) {
        u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(p) + 0x5f08);
        return *reinterpret_cast<f32*>(sub + g_nServerOff_B);
    });
}
