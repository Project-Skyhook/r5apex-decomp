// Server-side Squirrel VM dispatch thunks, world query stubs, and spawnpoint sort wrappers.

#include "tier0/platform.h"

struct SQSharedState_SD
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SD
{
    u8 pad_00[0x60];
    SQSharedState_SD* m_pShared; // +0x60
};

struct SpawnSortPred_SD
{
    u8 m_Dummy;
};

extern "C" u8 g_SQDispatchDesc_165C563F8[];
extern "C" u8 g_SQDispatchDesc_165D2D0C8[];
extern "C" u8 g_SQDispatchDesc_165D2D138[];
extern "C" void** g_pSpawnPoints_165C562B0;
extern "C" void** g_pSpawnPoints_165C563F8;
extern "C" void** g_pSpawnPoints_165D2D0A0;
extern "C" void** g_pSpawnPoints_165D2D0C8;
extern "C" void** g_pSpawnPoints_165D2D138;
extern "C" void** g_pSpawnPoints_165DAD688;
extern "C" s32 g_nSpawnPointCount_165C562C8;
extern "C" s32 g_nSpawnPointCount_165C56410;
extern "C" s32 g_nSpawnPointCount_165D2D0B8;
extern "C" s32 g_nSpawnPointCount_165D2D0E0;
extern "C" s32 g_nSpawnPointCount_165D2D150;
extern "C" s32 g_nSpawnPointCount_165DAD6A0;
extern "C" u8 g_bSpawnRatingsReady_14D4ECC63;
extern "C" u8 g_bSpawnRatingsDirty_14D4ECC62;
extern "C" void* g_pActiveSpawnContext_14D4ECCC8;

extern "C" u8 sq_getentity_1410586E0(SQVM_SD* vm, void** outEnt);
extern "C" void SQScript_ReportError_141055B50(void* handler, SQVM_SD* vm);
extern "C" void sq_pushbool_141061CD0(SQVM_SD* vm, bool val);
extern "C" s32 SQEnt_VMDispatch_140B4B580(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B4B900(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B4BD00(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B4C130(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B4C440(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B52F20(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B541E0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B543A0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B5EF90(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B5FA00(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B5FAD0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B623C0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B62430(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B62550(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140B62650(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140BE1F70(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140BE85E0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140BE87F0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140BF70E0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140C0FDD0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140C0FEC0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140C44960(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140CCBC90(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140CDA680(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140D02FC0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140D03230(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140D064A0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140D2A120(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140D2A270(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140DC69D0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140DC7270(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140DD66E0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140DD6940(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140DD7A50(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140DD7E60(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140DD99E0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140DDA090(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140DDAB20(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140DDADE0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140DF9060(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140E17740(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140E27DE0(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140E27F30(void* ent, SQVM_SD* vm);
extern "C" s32 SQEnt_VMDispatch_140E27FB0(void* ent, SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C0B950(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C183E0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C18C00(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C46100(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C486D0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C491A0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C49900(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C49D10(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C4A150(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C4A470(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C4BF10(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C4CA40(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C5B430(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C5BA70(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C5C880(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C5CA40(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C5CCA0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C5CFF0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C5D3E0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C685D0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C687A0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140C68D50(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CB26B0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CB2A60(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CB2DB0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CB3230(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CB3650(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CB3A40(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CB3DD0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CB45D0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CB4F70(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CB5690(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CB8130(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140CBEBC0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E23300(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E23680(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E401F0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E463E0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E46620(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E467C0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E46D50(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E46F20(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E47100(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E478E0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E47BF0(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E47E30(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140E48B00(SQVM_SD* vm);
extern "C" s32 SQWorld_VMDispatch_140FDB910(SQVM_SD* vm);
extern "C" bool SQWorld_BoolQuery_140C68180();
extern "C" bool SQWorld_BoolQuery_140C68200();
extern "C" bool SQWorld_BoolQuery_140C68280();
extern "C" s32 SQWorld_DescDispatch_140E19E10(SQVM_SD* vm, void* desc);
extern "C" void SpawnPoints_SortRange_140E7D350(void** first, void** last, s64 count, SpawnSortPred_SD pred);
extern "C" void SpawnPoints_ReportError_1408DDB70(const char* msg);

static FORCEINLINE s32 SQCheckError_SD(SQVM_SD* vm, s32 retCount)
{
    SQSharedState_SD* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQScript_ReportError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQCheckErrorRet_SD(SQVM_SD* vm, s32 ret)
{
    SQSharedState_SD* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return ret;
    SQScript_ReportError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}


template<class Callback>
static FORCEINLINE s32 SQEnt_VMDispatchBinding(SQVM_SD* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 ret = callback(ent, vm);
    return SQCheckErrorRet_SD(vm, ret);
}

template<class Callback>
static FORCEINLINE s32 SQWorld_VMDispatchBinding(SQVM_SD* vm, Callback callback)
{
    s32 ret = callback(vm);
    return SQCheckErrorRet_SD(vm, ret);
}

template<class Callback>
static FORCEINLINE s32 SQWorld_BoolQueryBinding(SQVM_SD* vm, Callback callback)
{
    bool res = callback();
    sq_pushbool_141061CD0(vm, res);
    return SQCheckError_SD(vm, 1);
}

// @decomp va=0x140d11060 symbol=SQ_ServerDispatch_ent_vm_0x140d11060 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11060 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11060(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B4C130);
}

// @decomp va=0x140d110b0 symbol=SQ_ServerDispatch_ent_vm_0x140d110b0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d110b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d110b0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B4BD00);
}

// @decomp va=0x140d11100 symbol=SQ_ServerDispatch_ent_vm_0x140d11100 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11100 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11100(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B4C440);
}

// @decomp va=0x140d11150 symbol=SQ_ServerDispatch_ent_vm_0x140d11150 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11150 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11150(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B4B900);
}

// @decomp va=0x140d11310 symbol=SQ_ServerDispatch_ent_vm_0x140d11310 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11310 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11310(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B4B580);
}

// @decomp va=0x140d11360 symbol=SQ_ServerDispatch_ent_vm_0x140d11360 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11360 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11360(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140CCBC90);
}

// @decomp va=0x140d113b0 symbol=SQ_ServerDispatch_ent_vm_0x140d113b0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d113b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d113b0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B52F20);
}

// @decomp va=0x140d11400 symbol=SQ_ServerDispatch_ent_vm_0x140d11400 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11400 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11400(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140D2A120);
}

// @decomp va=0x140d11450 symbol=SQ_ServerDispatch_ent_vm_0x140d11450 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11450 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11450(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B541E0);
}

// @decomp va=0x140d114a0 symbol=SQ_ServerDispatch_ent_vm_0x140d114a0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d114a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d114a0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140CDA680);
}

// @decomp va=0x140d11590 symbol=SQ_ServerDispatch_ent_vm_0x140d11590 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11590 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11590(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B543A0);
}

// @decomp va=0x140d115e0 symbol=SQ_ServerDispatch_ent_vm_0x140d115e0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d115e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d115e0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140D2A270);
}

// @decomp va=0x140d117d0 symbol=SQ_ServerDispatch_ent_vm_0x140d117d0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d117d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d117d0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140D02FC0);
}

// @decomp va=0x140d11820 symbol=SQ_ServerDispatch_ent_vm_0x140d11820 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11820 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11820(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140D03230);
}

// @decomp va=0x140d11970 symbol=SQ_ServerDispatch_ent_vm_0x140d11970 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11970 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11970(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140D064A0);
}

// @decomp va=0x140d119c0 symbol=SQ_ServerDispatch_ent_vm_0x140d119c0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d119c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d119c0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B5FA00);
}

// @decomp va=0x140d11a10 symbol=SQ_ServerDispatch_ent_vm_0x140d11a10 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11a10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11a10(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B5FAD0);
}

// @decomp va=0x140d11a60 symbol=SQ_ServerDispatch_ent_vm_0x140d11a60 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11a60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11a60(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B5EF90);
}

// @decomp va=0x140d11c30 symbol=SQ_ServerDispatch_ent_vm_0x140d11c30 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11c30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11c30(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B623C0);
}

// @decomp va=0x140d11c80 symbol=SQ_ServerDispatch_ent_vm_0x140d11c80 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11c80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11c80(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B62430);
}

// @decomp va=0x140d11cd0 symbol=SQ_ServerDispatch_ent_vm_0x140d11cd0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11cd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11cd0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B62550);
}

// @decomp va=0x140d11d20 symbol=SQ_ServerDispatch_ent_vm_0x140d11d20 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140d11d20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140d11d20(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140B62650);
}

// @decomp va=0x140e5c270 symbol=SQ_ServerDispatch_ent_vm_0x140e5c270 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5c270 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5c270(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140BE85E0);
}

// @decomp va=0x140e5c2c0 symbol=SQ_ServerDispatch_ent_vm_0x140e5c2c0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5c2c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5c2c0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140DC69D0);
}

// @decomp va=0x140e5c310 symbol=SQ_ServerDispatch_ent_vm_0x140e5c310 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5c310 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5c310(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140BE87F0);
}

// @decomp va=0x140e5c360 symbol=SQ_ServerDispatch_ent_vm_0x140e5c360 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5c360 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5c360(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140DC7270);
}

// @decomp va=0x140e5c3b0 symbol=SQ_ServerDispatch_ent_vm_0x140e5c3b0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5c3b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5c3b0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140DDA090);
}

// @decomp va=0x140e5c6e0 symbol=SQ_ServerDispatch_ent_vm_0x140e5c6e0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5c6e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5c6e0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140DD66E0);
}

// @decomp va=0x140e5c730 symbol=SQ_ServerDispatch_ent_vm_0x140e5c730 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5c730 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5c730(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140DD6940);
}

// @decomp va=0x140e5c780 symbol=SQ_ServerDispatch_ent_vm_0x140e5c780 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5c780 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5c780(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140BE1F70);
}

// @decomp va=0x140e5c930 symbol=SQ_ServerDispatch_ent_vm_0x140e5c930 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5c930 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5c930(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140BF70E0);
}

// @decomp va=0x140e5c9e0 symbol=SQ_ServerDispatch_ent_vm_0x140e5c9e0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5c9e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5c9e0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140DD7E60);
}

// @decomp va=0x140e5ca30 symbol=SQ_ServerDispatch_ent_vm_0x140e5ca30 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5ca30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5ca30(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140DD7A50);
}

// @decomp va=0x140e5ca80 symbol=SQ_ServerDispatch_ent_vm_0x140e5ca80 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5ca80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5ca80(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140DD99E0);
}

// @decomp va=0x140e5cad0 symbol=SQ_ServerDispatch_ent_vm_0x140e5cad0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5cad0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5cad0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140DDADE0);
}

// @decomp va=0x140e5cb20 symbol=SQ_ServerDispatch_ent_vm_0x140e5cb20 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5cb20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5cb20(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140DDAB20);
}

// @decomp va=0x140e5ce60 symbol=SQ_ServerDispatch_ent_vm_0x140e5ce60 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5ce60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5ce60(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140DF9060);
}

// @decomp va=0x140e5ceb0 symbol=SQ_ServerDispatch_ent_vm_0x140e5ceb0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5ceb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5ceb0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140C0FDD0);
}

// @decomp va=0x140e5cf00 symbol=SQ_ServerDispatch_ent_vm_0x140e5cf00 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5cf00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5cf00(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140C0FEC0);
}

// @decomp va=0x140e5d410 symbol=SQ_ServerDispatch_ent_vm_0x140e5d410 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5d410 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5d410(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140E17740);
}

// @decomp va=0x140e5daf0 symbol=SQ_ServerDispatch_ent_vm_0x140e5daf0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5daf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5daf0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140E27DE0);
}

// @decomp va=0x140e5db40 symbol=SQ_ServerDispatch_ent_vm_0x140e5db40 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5db40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5db40(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140E27F30);
}

// @decomp va=0x140e5db90 symbol=SQ_ServerDispatch_ent_vm_0x140e5db90 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5db90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5db90(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140E27FB0);
}

// @decomp va=0x140e5dbe0 symbol=SQ_ServerDispatch_ent_vm_0x140e5dbe0 status=cleaned name=SQ_ServerDispatch_ent_vm_0x140e5dbe0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_ent_vm_0x140e5dbe0(SQVM_SD* vm)
{
    return SQEnt_VMDispatchBinding(vm, SQEnt_VMDispatch_140C44960);
}

// @decomp va=0x140c7c970 symbol=SQ_ServerDispatch_world_vm_0x140c7c970 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7c970 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7c970(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C0B950);
}

// @decomp va=0x140c7c9b0 symbol=SQ_ServerDispatch_world_vm_0x140c7c9b0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7c9b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7c9b0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C183E0);
}

// @decomp va=0x140c7c9f0 symbol=SQ_ServerDispatch_world_vm_0x140c7c9f0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7c9f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7c9f0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C18C00);
}

// @decomp va=0x140c7d800 symbol=SQ_ServerDispatch_world_vm_0x140c7d800 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7d800 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7d800(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C49D10);
}

// @decomp va=0x140c7d8c0 symbol=SQ_ServerDispatch_world_vm_0x140c7d8c0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7d8c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7d8c0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C4A470);
}

// @decomp va=0x140c7d900 symbol=SQ_ServerDispatch_world_vm_0x140c7d900 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7d900 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7d900(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C4A150);
}

// @decomp va=0x140c7da60 symbol=SQ_ServerDispatch_world_vm_0x140c7da60 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7da60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7da60(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C491A0);
}

// @decomp va=0x140c7dc70 symbol=SQ_ServerDispatch_world_vm_0x140c7dc70 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7dc70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7dc70(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C486D0);
}

// @decomp va=0x140c7dcb0 symbol=SQ_ServerDispatch_world_vm_0x140c7dcb0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7dcb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7dcb0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C49900);
}

// @decomp va=0x140c7dcf0 symbol=SQ_ServerDispatch_world_vm_0x140c7dcf0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7dcf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7dcf0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C4BF10);
}

// @decomp va=0x140c7dd30 symbol=SQ_ServerDispatch_world_vm_0x140c7dd30 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7dd30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7dd30(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C4CA40);
}

// @decomp va=0x140c7dd70 symbol=SQ_ServerDispatch_world_vm_0x140c7dd70 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7dd70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7dd70(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140FDB910);
}

// @decomp va=0x140c7ddb0 symbol=SQ_ServerDispatch_world_vm_0x140c7ddb0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7ddb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7ddb0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C46100);
}

// @decomp va=0x140c7ff80 symbol=SQ_ServerDispatch_world_vm_0x140c7ff80 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c7ff80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c7ff80(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C5B430);
}

// @decomp va=0x140c801c0 symbol=SQ_ServerDispatch_world_vm_0x140c801c0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c801c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c801c0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C5CCA0);
}

// @decomp va=0x140c80200 symbol=SQ_ServerDispatch_world_vm_0x140c80200 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c80200 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c80200(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C5CFF0);
}

// @decomp va=0x140c80240 symbol=SQ_ServerDispatch_world_vm_0x140c80240 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c80240 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c80240(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C5C880);
}

// @decomp va=0x140c80280 symbol=SQ_ServerDispatch_world_vm_0x140c80280 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c80280 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c80280(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C5CA40);
}

// @decomp va=0x140c80400 symbol=SQ_ServerDispatch_world_vm_0x140c80400 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c80400 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c80400(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C5D3E0);
}

// @decomp va=0x140c80fe0 symbol=SQ_ServerDispatch_world_vm_0x140c80fe0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c80fe0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c80fe0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C5BA70);
}

// @decomp va=0x140c81940 symbol=SQ_ServerDispatch_world_vm_0x140c81940 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c81940 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c81940(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C685D0);
}

// @decomp va=0x140c81980 symbol=SQ_ServerDispatch_world_vm_0x140c81980 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c81980 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c81980(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C687A0);
}

// @decomp va=0x140c819c0 symbol=SQ_ServerDispatch_world_vm_0x140c819c0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140c819c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140c819c0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140C68D50);
}

// @decomp va=0x140d10730 symbol=SQ_ServerDispatch_world_vm_0x140d10730 status=cleaned name=SQ_ServerDispatch_world_vm_0x140d10730 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140d10730(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CB5690);
}

// @decomp va=0x140d10770 symbol=SQ_ServerDispatch_world_vm_0x140d10770 status=cleaned name=SQ_ServerDispatch_world_vm_0x140d10770 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140d10770(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CB26B0);
}

// @decomp va=0x140d107b0 symbol=SQ_ServerDispatch_world_vm_0x140d107b0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140d107b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140d107b0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CB2A60);
}

// @decomp va=0x140d107f0 symbol=SQ_ServerDispatch_world_vm_0x140d107f0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140d107f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140d107f0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CB2DB0);
}

// @decomp va=0x140d10830 symbol=SQ_ServerDispatch_world_vm_0x140d10830 status=cleaned name=SQ_ServerDispatch_world_vm_0x140d10830 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140d10830(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CB3230);
}

// @decomp va=0x140d10870 symbol=SQ_ServerDispatch_world_vm_0x140d10870 status=cleaned name=SQ_ServerDispatch_world_vm_0x140d10870 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140d10870(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CB3650);
}

// @decomp va=0x140d108b0 symbol=SQ_ServerDispatch_world_vm_0x140d108b0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140d108b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140d108b0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CB3A40);
}

// @decomp va=0x140d108f0 symbol=SQ_ServerDispatch_world_vm_0x140d108f0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140d108f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140d108f0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CB3DD0);
}

// @decomp va=0x140d10930 symbol=SQ_ServerDispatch_world_vm_0x140d10930 status=cleaned name=SQ_ServerDispatch_world_vm_0x140d10930 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140d10930(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CB45D0);
}

// @decomp va=0x140d10970 symbol=SQ_ServerDispatch_world_vm_0x140d10970 status=cleaned name=SQ_ServerDispatch_world_vm_0x140d10970 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140d10970(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CB4F70);
}

// @decomp va=0x140d10ba0 symbol=SQ_ServerDispatch_world_vm_0x140d10ba0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140d10ba0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140d10ba0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CB8130);
}

// @decomp va=0x140e5d5c0 symbol=SQ_ServerDispatch_world_vm_0x140e5d5c0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5d5c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5d5c0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E23300);
}

// @decomp va=0x140e5d790 symbol=SQ_ServerDispatch_world_vm_0x140e5d790 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5d790 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5d790(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E23680);
}

// @decomp va=0x140e5dca0 symbol=SQ_ServerDispatch_world_vm_0x140e5dca0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5dca0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5dca0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E401F0);
}

// @decomp va=0x140e5e180 symbol=SQ_ServerDispatch_world_vm_0x140e5e180 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5e180 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5e180(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E463E0);
}

// @decomp va=0x140e5e1c0 symbol=SQ_ServerDispatch_world_vm_0x140e5e1c0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5e1c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5e1c0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E46D50);
}

// @decomp va=0x140e5e200 symbol=SQ_ServerDispatch_world_vm_0x140e5e200 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5e200 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5e200(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E46F20);
}

// @decomp va=0x140e5e240 symbol=SQ_ServerDispatch_world_vm_0x140e5e240 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5e240 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5e240(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E47100);
}

// @decomp va=0x140e5e280 symbol=SQ_ServerDispatch_world_vm_0x140e5e280 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5e280 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5e280(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E46620);
}

// @decomp va=0x140e5e2c0 symbol=SQ_ServerDispatch_world_vm_0x140e5e2c0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5e2c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5e2c0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E467C0);
}

// @decomp va=0x140e5e6f0 symbol=SQ_ServerDispatch_world_vm_0x140e5e6f0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5e6f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5e6f0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E478E0);
}

// @decomp va=0x140e5faf0 symbol=SQ_ServerDispatch_world_vm_0x140e5faf0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5faf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5faf0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140CBEBC0);
}

// @decomp va=0x140e5fd20 symbol=SQ_ServerDispatch_world_vm_0x140e5fd20 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5fd20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5fd20(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E47BF0);
}

// @decomp va=0x140e5fd60 symbol=SQ_ServerDispatch_world_vm_0x140e5fd60 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5fd60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5fd60(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E47E30);
}

// @decomp va=0x140e5fec0 symbol=SQ_ServerDispatch_world_vm_0x140e5fec0 status=cleaned name=SQ_ServerDispatch_world_vm_0x140e5fec0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_vm_0x140e5fec0(SQVM_SD* vm)
{
    return SQWorld_VMDispatchBinding(vm, SQWorld_VMDispatch_140E48B00);
}

// @decomp va=0x140c83cc0 symbol=SQ_ServerDispatch_world_bool0_0x140c83cc0 status=cleaned name=SQ_ServerDispatch_world_bool0_0x140c83cc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_bool0_0x140c83cc0(SQVM_SD* vm)
{
    return SQWorld_BoolQueryBinding(vm, SQWorld_BoolQuery_140C68280);
}

// @decomp va=0x140c83d10 symbol=SQ_ServerDispatch_world_bool0_0x140c83d10 status=cleaned name=SQ_ServerDispatch_world_bool0_0x140c83d10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_bool0_0x140c83d10(SQVM_SD* vm)
{
    return SQWorld_BoolQueryBinding(vm, SQWorld_BoolQuery_140C68200);
}

// @decomp va=0x140c83d60 symbol=SQ_ServerDispatch_world_bool0_0x140c83d60 status=cleaned name=SQ_ServerDispatch_world_bool0_0x140c83d60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_bool0_0x140c83d60(SQVM_SD* vm)
{
    return SQWorld_BoolQueryBinding(vm, SQWorld_BoolQuery_140C68180);
}

// @decomp va=0x140e5e8f0 symbol=SQ_ServerDispatch_world_desc_0x140e5e8f0 status=cleaned name=SQ_ServerDispatch_world_desc_0x140e5e8f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_desc_0x140e5e8f0(SQVM_SD* vm)
{
    s32 ret = SQWorld_DescDispatch_140E19E10(vm, g_SQDispatchDesc_165D2D138);
    return SQCheckErrorRet_SD(vm, ret);
}

// @decomp va=0x140e5e930 symbol=SQ_ServerDispatch_world_desc_0x140e5e930 status=cleaned name=SQ_ServerDispatch_world_desc_0x140e5e930 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_desc_0x140e5e930(SQVM_SD* vm)
{
    s32 ret = SQWorld_DescDispatch_140E19E10(vm, g_SQDispatchDesc_165C563F8);
    return SQCheckErrorRet_SD(vm, ret);
}

// @decomp va=0x140e5e970 symbol=SQ_ServerDispatch_world_desc_0x140e5e970 status=cleaned name=SQ_ServerDispatch_world_desc_0x140e5e970 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_world_desc_0x140e5e970(SQVM_SD* vm)
{
    s32 ret = SQWorld_DescDispatch_140E19E10(vm, g_SQDispatchDesc_165D2D0C8);
    return SQCheckErrorRet_SD(vm, ret);
}

// @decomp va=0x140e63b10 symbol=SQ_ServerDispatch_spawn_sort_0x140e63b10 status=cleaned name=SQ_ServerDispatch_spawn_sort_0x140e63b10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_spawn_sort_0x140e63b10(SQVM_SD* vm)
{
    SpawnSortPred_SD pred;
    s64 count = g_nSpawnPointCount_165D2D0E0;
    void** base = g_pSpawnPoints_165D2D0C8;
    SpawnPoints_SortRange_140E7D350(base, base + count, count, pred);
    if (!g_bSpawnRatingsReady_14D4ECC63)
    {
        SpawnPoints_ReportError_1408DDB70("Sorting spawn points without SpawnPoints_InitRatings");
    }
    else
    {
        g_bSpawnRatingsReady_14D4ECC63 = 0;
        g_bSpawnRatingsDirty_14D4ECC62 = 0;
        g_pActiveSpawnContext_14D4ECCC8 = NULL;
    }
    return SQCheckError_SD(vm, 0);
}

// @decomp va=0x140e63ba0 symbol=SQ_ServerDispatch_spawn_sort_0x140e63ba0 status=cleaned name=SQ_ServerDispatch_spawn_sort_0x140e63ba0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_spawn_sort_0x140e63ba0(SQVM_SD* vm)
{
    SpawnSortPred_SD pred;
    s64 count = g_nSpawnPointCount_165C56410;
    void** base = g_pSpawnPoints_165C563F8;
    SpawnPoints_SortRange_140E7D350(base, base + count, count, pred);
    if (!g_bSpawnRatingsReady_14D4ECC63)
    {
        SpawnPoints_ReportError_1408DDB70("Sorting spawn points without SpawnPoints_InitRatings");
    }
    else
    {
        g_bSpawnRatingsReady_14D4ECC63 = 0;
        g_bSpawnRatingsDirty_14D4ECC62 = 0;
        g_pActiveSpawnContext_14D4ECCC8 = NULL;
    }
    return SQCheckError_SD(vm, 0);
}

// @decomp va=0x140e63c30 symbol=SQ_ServerDispatch_spawn_sort_0x140e63c30 status=cleaned name=SQ_ServerDispatch_spawn_sort_0x140e63c30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_spawn_sort_0x140e63c30(SQVM_SD* vm)
{
    SpawnSortPred_SD pred;
    s64 count = g_nSpawnPointCount_165D2D150;
    void** base = g_pSpawnPoints_165D2D138;
    SpawnPoints_SortRange_140E7D350(base, base + count, count, pred);
    if (!g_bSpawnRatingsReady_14D4ECC63)
    {
        SpawnPoints_ReportError_1408DDB70("Sorting spawn points without SpawnPoints_InitRatings");
    }
    else
    {
        g_bSpawnRatingsReady_14D4ECC63 = 0;
        g_bSpawnRatingsDirty_14D4ECC62 = 0;
        g_pActiveSpawnContext_14D4ECCC8 = NULL;
    }
    return SQCheckError_SD(vm, 0);
}

// @decomp va=0x140e63cc0 symbol=SQ_ServerDispatch_spawn_sort_0x140e63cc0 status=cleaned name=SQ_ServerDispatch_spawn_sort_0x140e63cc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_spawn_sort_0x140e63cc0(SQVM_SD* vm)
{
    SpawnSortPred_SD pred;
    s64 count = g_nSpawnPointCount_165D2D0B8;
    void** base = g_pSpawnPoints_165D2D0A0;
    SpawnPoints_SortRange_140E7D350(base, base + count, count, pred);
    if (!g_bSpawnRatingsReady_14D4ECC63)
    {
        SpawnPoints_ReportError_1408DDB70("Sorting spawn points without SpawnPoints_InitRatings");
    }
    else
    {
        g_bSpawnRatingsReady_14D4ECC63 = 0;
        g_bSpawnRatingsDirty_14D4ECC62 = 0;
        g_pActiveSpawnContext_14D4ECCC8 = NULL;
    }
    return SQCheckError_SD(vm, 0);
}

// @decomp va=0x140e63d50 symbol=SQ_ServerDispatch_spawn_sort_0x140e63d50 status=cleaned name=SQ_ServerDispatch_spawn_sort_0x140e63d50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_spawn_sort_0x140e63d50(SQVM_SD* vm)
{
    SpawnSortPred_SD pred;
    s64 count = g_nSpawnPointCount_165DAD6A0;
    void** base = g_pSpawnPoints_165DAD688;
    SpawnPoints_SortRange_140E7D350(base, base + count, count, pred);
    if (!g_bSpawnRatingsReady_14D4ECC63)
    {
        SpawnPoints_ReportError_1408DDB70("Sorting spawn points without SpawnPoints_InitRatings");
    }
    else
    {
        g_bSpawnRatingsReady_14D4ECC63 = 0;
        g_bSpawnRatingsDirty_14D4ECC62 = 0;
        g_pActiveSpawnContext_14D4ECCC8 = NULL;
    }
    return SQCheckError_SD(vm, 0);
}

// @decomp va=0x140e63de0 symbol=SQ_ServerDispatch_spawn_sort_0x140e63de0 status=cleaned name=SQ_ServerDispatch_spawn_sort_0x140e63de0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerDispatch_spawn_sort_0x140e63de0(SQVM_SD* vm)
{
    SpawnSortPred_SD pred;
    s64 count = g_nSpawnPointCount_165C562C8;
    void** base = g_pSpawnPoints_165C562B0;
    SpawnPoints_SortRange_140E7D350(base, base + count, count, pred);
    if (!g_bSpawnRatingsReady_14D4ECC63)
    {
        SpawnPoints_ReportError_1408DDB70("Sorting spawn points without SpawnPoints_InitRatings");
    }
    else
    {
        g_bSpawnRatingsReady_14D4ECC63 = 0;
        g_bSpawnRatingsDirty_14D4ECC62 = 0;
        g_pActiveSpawnContext_14D4ECCC8 = NULL;
    }
    return SQCheckError_SD(vm, 0);
}
