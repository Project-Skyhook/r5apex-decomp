// Server-side Squirrel direct entity field property getters and setters.

#include "tier0/platform.h"
#include "vscript/native_calls.h"
#include "mathlib/vector.h"

struct CEntInfo_SEP
{
    void* m_pEntity;            // +0x00
    u32 m_nSerialNumber;        // +0x08
    u32 pad_0c;
    void* m_pPrev;              // +0x10
    void* m_pNext;              // +0x18
    u8 pad_20[0x10];
};

struct SQObject_SEP
{
    u32 m_nType;                // +0x00
    u32 pad_04;
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        void* m_pPtr;
    };                          // +0x08
};

struct SQSharedState_SEP
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SEP
{
    u8 pad_00[0x58];
    SQObject_SEP* m_pStackBase;  // +0x58
    SQSharedState_SEP* m_pShared; // +0x60
};

extern "C" CEntInfo_SEP g_EntInfoArray_SEP[];
extern "C" void sq_pushentity_SEP(SQVM_SEP* vm, void* ent);
extern "C" void sq_pushstring_SEP(SQVM_SEP* vm, const char* s, s32 len);
extern "C" void sq_pushvector_141061D30(SQVM_SEP* vm, const Vector* v);
extern "C" void sq_pushvector_140C47320(SQVM_SEP* vm, const Vector* v);
extern "C" void SQEnt_OnFloatPropChanged_140DDA000(void* ent);
extern "C" void AdvanceViewConeParity_140DD4B30(void* ent);

static FORCEINLINE s32 SQCheckError_SEP(SQVM_SEP* vm, s32 retCount)
{
    SQSharedState_SEP* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQGetInt_SEP(SQObject_SEP* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQGetFloat_SEP(SQObject_SEP* arg)
{
    return (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}

static FORCEINLINE void* ResolveEntityHandle_SEP(const u32* pHandle)
{
    u32 h = *pHandle;
    if (h != 0xffffffffu)
    {
        CEntInfo_SEP* info = &g_EntInfoArray_SEP[h & 0xffffu];
        if (info->m_nSerialNumber == (h >> 16))
            return info->m_pEntity;
    }
    return NULL;
}


// @decomp va=0x140d177d0 symbol=SQ_ServerProp_bool_get_0x140d177d0 status=cleaned name=SQ_ServerProp_bool_get_0x140d177d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140d177d0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0xfc);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d1d060 symbol=SQ_ServerProp_bool_get_0x140d1d060 status=cleaned name=SQ_ServerProp_bool_get_0x140d1d060 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140d1d060(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x4ac);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d22a40 symbol=SQ_ServerProp_bool_get_0x140d22a40 status=cleaned name=SQ_ServerProp_bool_get_0x140d22a40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140d22a40(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0xdc0);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d240f0 symbol=SQ_ServerProp_bool_get_0x140d240f0 status=cleaned name=SQ_ServerProp_bool_get_0x140d240f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140d240f0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0xcf4);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d26110 symbol=SQ_ServerProp_bool_get_0x140d26110 status=cleaned name=SQ_ServerProp_bool_get_0x140d26110 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140d26110(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0xb14);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6cd70 symbol=SQ_ServerProp_bool_get_0x140e6cd70 status=cleaned name=SQ_ServerProp_bool_get_0x140e6cd70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e6cd70(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x78f5);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6ce30 symbol=SQ_ServerProp_bool_get_0x140e6ce30 status=cleaned name=SQ_ServerProp_bool_get_0x140e6ce30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e6ce30(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x78f4);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6d010 symbol=SQ_ServerProp_bool_get_0x140e6d010 status=cleaned name=SQ_ServerProp_bool_get_0x140e6d010 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e6d010(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x6968);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6d120 symbol=SQ_ServerProp_bool_get_0x140e6d120 status=cleaned name=SQ_ServerProp_bool_get_0x140e6d120 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e6d120(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x695f);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6d180 symbol=SQ_ServerProp_bool_get_0x140e6d180 status=cleaned name=SQ_ServerProp_bool_get_0x140e6d180 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e6d180(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x695c);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6d1e0 symbol=SQ_ServerProp_bool_get_0x140e6d1e0 status=cleaned name=SQ_ServerProp_bool_get_0x140e6d1e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e6d1e0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x6955);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6e440 symbol=SQ_ServerProp_bool_get_0x140e6e440 status=cleaned name=SQ_ServerProp_bool_get_0x140e6e440 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e6e440(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x5e74);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6e770 symbol=SQ_ServerProp_bool_get_0x140e6e770 status=cleaned name=SQ_ServerProp_bool_get_0x140e6e770 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e6e770(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x635c);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6f210 symbol=SQ_ServerProp_bool_get_0x140e6f210 status=cleaned name=SQ_ServerProp_bool_get_0x140e6f210 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e6f210(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x5cc5);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6f300 symbol=SQ_ServerProp_bool_get_0x140e6f300 status=cleaned name=SQ_ServerProp_bool_get_0x140e6f300 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e6f300(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x5cc4);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6f480 symbol=SQ_ServerProp_bool_get_0x140e6f480 status=cleaned name=SQ_ServerProp_bool_get_0x140e6f480 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e6f480(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x5cb8);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e72990 symbol=SQ_ServerProp_bool_get_0x140e72990 status=cleaned name=SQ_ServerProp_bool_get_0x140e72990 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e72990(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x6ecc);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e73860 symbol=SQ_ServerProp_bool_get_0x140e73860 status=cleaned name=SQ_ServerProp_bool_get_0x140e73860 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e73860(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x5e3c);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e74b80 symbol=SQ_ServerProp_bool_get_0x140e74b80 status=cleaned name=SQ_ServerProp_bool_get_0x140e74b80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e74b80(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x6588);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e76a40 symbol=SQ_ServerProp_bool_get_0x140e76a40 status=cleaned name=SQ_ServerProp_bool_get_0x140e76a40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e76a40(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x7b88);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e77150 symbol=SQ_ServerProp_bool_get_0x140e77150 status=cleaned name=SQ_ServerProp_bool_get_0x140e77150 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e77150(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x67c5);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e77270 symbol=SQ_ServerProp_bool_get_0x140e77270 status=cleaned name=SQ_ServerProp_bool_get_0x140e77270 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e77270(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x6106);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e77460 symbol=SQ_ServerProp_bool_get_0x140e77460 status=cleaned name=SQ_ServerProp_bool_get_0x140e77460 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e77460(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x6945);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e77530 symbol=SQ_ServerProp_bool_get_0x140e77530 status=cleaned name=SQ_ServerProp_bool_get_0x140e77530 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e77530(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x6d24);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e77590 symbol=SQ_ServerProp_bool_get_0x140e77590 status=cleaned name=SQ_ServerProp_bool_get_0x140e77590 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e77590(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x6699);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e7a840 symbol=SQ_ServerProp_bool_get_0x140e7a840 status=cleaned name=SQ_ServerProp_bool_get_0x140e7a840 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e7a840(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x6910);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e7c020 symbol=SQ_ServerProp_bool_get_0x140e7c020 status=cleaned name=SQ_ServerProp_bool_get_0x140e7c020 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_get_0x140e7c020(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 b = *(u8*)(ent + 0x65a4);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d13de0 symbol=SQ_ServerProp_bool_set_0x140d13de0 status=cleaned name=SQ_ServerProp_bool_set_0x140d13de0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140d13de0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0xc1) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140d13e40 symbol=SQ_ServerProp_bool_set_0x140d13e40 status=cleaned name=SQ_ServerProp_bool_set_0x140d13e40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140d13e40(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0xc0) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140d13f00 symbol=SQ_ServerProp_bool_set_0x140d13f00 status=cleaned name=SQ_ServerProp_bool_set_0x140d13f00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140d13f00(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0x63a) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140d17680 symbol=SQ_ServerProp_bool_set_0x140d17680 status=cleaned name=SQ_ServerProp_bool_set_0x140d17680 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140d17680(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0x639) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140d20090 symbol=SQ_ServerProp_bool_set_0x140d20090 status=cleaned name=SQ_ServerProp_bool_set_0x140d20090 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140d20090(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0x1719) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140d22080 symbol=SQ_ServerProp_bool_set_0x140d22080 status=cleaned name=SQ_ServerProp_bool_set_0x140d22080 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140d22080(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0xcf7) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140d22aa0 symbol=SQ_ServerProp_bool_set_0x140d22aa0 status=cleaned name=SQ_ServerProp_bool_set_0x140d22aa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140d22aa0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0xeb8) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140d26170 symbol=SQ_ServerProp_bool_set_0x140d26170 status=cleaned name=SQ_ServerProp_bool_set_0x140d26170 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140d26170(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0xb14) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140e6cd10 symbol=SQ_ServerProp_bool_set_0x140e6cd10 status=cleaned name=SQ_ServerProp_bool_set_0x140e6cd10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140e6cd10(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0x78f5) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140e6cdd0 symbol=SQ_ServerProp_bool_set_0x140e6cdd0 status=cleaned name=SQ_ServerProp_bool_set_0x140e6cdd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140e6cdd0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0x78f4) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140e73320 symbol=SQ_ServerProp_bool_set_0x140e73320 status=cleaned name=SQ_ServerProp_bool_set_0x140e73320 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140e73320(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0x62a9) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140e73380 symbol=SQ_ServerProp_bool_set_0x140e73380 status=cleaned name=SQ_ServerProp_bool_set_0x140e73380 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bool_set_0x140e73380(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(bool*)(ent + 0x62a8) = (vm->m_pStackBase[1].m_nInt != 0);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140c8a780 symbol=SQ_ServerProp_str_get_0x140c8a780 status=cleaned name=SQ_ServerProp_str_get_0x140c8a780 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_str_get_0x140c8a780(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushstring_SEP(vm, (const char*)(ent + 0xbfc), -1);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140c8af00 symbol=SQ_ServerProp_str_get_0x140c8af00 status=cleaned name=SQ_ServerProp_str_get_0x140c8af00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_str_get_0x140c8af00(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushstring_SEP(vm, (const char*)(ent + 0xc20), -1);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d1c630 symbol=SQ_ServerProp_str_get_0x140d1c630 status=cleaned name=SQ_ServerProp_str_get_0x140d1c630 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_str_get_0x140d1c630(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushstring_SEP(vm, (const char*)(ent + 0x288), -1);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d1c8e0 symbol=SQ_ServerProp_str_get_0x140d1c8e0 status=cleaned name=SQ_ServerProp_str_get_0x140d1c8e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_str_get_0x140d1c8e0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushstring_SEP(vm, (const char*)(ent + 0x248), -1);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6e510 symbol=SQ_ServerProp_str_get_0x140e6e510 status=cleaned name=SQ_ServerProp_str_get_0x140e6e510 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_str_get_0x140e6e510(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushstring_SEP(vm, (const char*)(ent + 0x5ec5), -1);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6e650 symbol=SQ_ServerProp_str_get_0x140e6e650 status=cleaned name=SQ_ServerProp_str_get_0x140e6e650 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_str_get_0x140e6e650(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushstring_SEP(vm, (const char*)(ent + 0x5eb5), -1);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6e6e0 symbol=SQ_ServerProp_str_get_0x140e6e6e0 status=cleaned name=SQ_ServerProp_str_get_0x140e6e6e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_str_get_0x140e6e6e0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushstring_SEP(vm, (const char*)(ent + 0x5e75), -1);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e72c90 symbol=SQ_ServerProp_str_get_0x140e72c90 status=cleaned name=SQ_ServerProp_str_get_0x140e72c90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_str_get_0x140e72c90(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushstring_SEP(vm, (const char*)(ent + 0x5960), -1);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d1bc50 symbol=SQ_ServerProp_vec_get_0x140d1bc50 status=cleaned name=SQ_ServerProp_vec_get_0x140d1bc50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_vec_get_0x140d1bc50(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushvector_141061D30(vm, (const Vector*)(ent + 0x3cc));
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d1bd10 symbol=SQ_ServerProp_vec_get_0x140d1bd10 status=cleaned name=SQ_ServerProp_vec_get_0x140d1bd10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_vec_get_0x140d1bd10(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushvector_141061D30(vm, (const Vector*)(ent + 0x468));
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d1c4c0 symbol=SQ_ServerProp_vec_get_0x140d1c4c0 status=cleaned name=SQ_ServerProp_vec_get_0x140d1c4c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_vec_get_0x140d1c4c0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushvector_141061D30(vm, (const Vector*)(ent + 0x554));
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e5c7d0 symbol=SQ_ServerProp_vec_get_0x140e5c7d0 status=cleaned name=SQ_ServerProp_vec_get_0x140e5c7d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_vec_get_0x140e5c7d0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushvector_140C47320(vm, (const Vector*)(ent + 0x5f08));
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6de80 symbol=SQ_ServerProp_vec_get_0x140e6de80 status=cleaned name=SQ_ServerProp_vec_get_0x140e6de80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_vec_get_0x140e6de80(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushvector_141061D30(vm, (const Vector*)(ent + 0x6620));
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6dee0 symbol=SQ_ServerProp_vec_get_0x140e6dee0 status=cleaned name=SQ_ServerProp_vec_get_0x140e6dee0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_vec_get_0x140e6dee0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushvector_141061D30(vm, (const Vector*)(ent + 0x6614));
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6df40 symbol=SQ_ServerProp_vec_get_0x140e6df40 status=cleaned name=SQ_ServerProp_vec_get_0x140e6df40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_vec_get_0x140e6df40(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushvector_141061D30(vm, (const Vector*)(ent + 0x6608));
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6dfa0 symbol=SQ_ServerProp_vec_get_0x140e6dfa0 status=cleaned name=SQ_ServerProp_vec_get_0x140e6dfa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_vec_get_0x140e6dfa0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushvector_141061D30(vm, (const Vector*)(ent + 0x65fc));
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e7a570 symbol=SQ_ServerProp_vec_get_0x140e7a570 status=cleaned name=SQ_ServerProp_vec_get_0x140e7a570 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_vec_get_0x140e7a570(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    sq_pushvector_141061D30(vm, (const Vector*)(ent + 0x6548));
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d138a0 symbol=SQ_ServerProp_flagbit_get_0x140d138a0 status=cleaned name=SQ_ServerProp_flagbit_get_0x140d138a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flagbit_get_0x140d138a0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0xd8) >> 11) & 1u);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d1aef0 symbol=SQ_ServerProp_flagbit_get_0x140d1aef0 status=cleaned name=SQ_ServerProp_flagbit_get_0x140d1aef0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flagbit_get_0x140d1aef0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x230) >> 21) & 1u);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d1cf10 symbol=SQ_ServerProp_flagbit_get_0x140d1cf10 status=cleaned name=SQ_ServerProp_flagbit_get_0x140d1cf10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flagbit_get_0x140d1cf10(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x234) >> 15) & 1u);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e74120 symbol=SQ_ServerProp_flagbit_get_0x140e74120 status=cleaned name=SQ_ServerProp_flagbit_get_0x140e74120 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flagbit_get_0x140e74120(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x6128) >> 15) & 1u);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e74290 symbol=SQ_ServerProp_flagbit_get_0x140e74290 status=cleaned name=SQ_ServerProp_flagbit_get_0x140e74290 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flagbit_get_0x140e74290(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x6128) >> 14) & 1u);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e78ec0 symbol=SQ_ServerProp_flagbit_get_0x140e78ec0 status=cleaned name=SQ_ServerProp_flagbit_get_0x140e78ec0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flagbit_get_0x140e78ec0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x5e0) >> 25) & 1u);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e78f30 symbol=SQ_ServerProp_flagbit_get_0x140e78f30 status=cleaned name=SQ_ServerProp_flagbit_get_0x140e78f30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flagbit_get_0x140e78f30(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x234) >> 14) & 1u);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e6bd00 symbol=SQ_ServerProp_flt_set_notify_0x140e6bd00 status=cleaned name=SQ_ServerProp_flt_set_notify_0x140e6bd00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flt_set_notify_0x140e6bd00(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    f32 val = SQGetFloat_SEP(&vm->m_pStackBase[1]);
    u8* p = ent;
    *(f32*)(p + 0x7228) = val;
    SQEnt_OnFloatPropChanged_140DDA000(p);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140e78430 symbol=SQ_ServerProp_flt_set_notify_0x140e78430 status=cleaned name=SQ_ServerProp_flt_set_notify_0x140e78430 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flt_set_notify_0x140e78430(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    f32 val = SQGetFloat_SEP(&vm->m_pStackBase[1]);
    u8* p = ent;
    *(f32*)(p + 0x6d70) = val;
    AdvanceViewConeParity_140DD4B30(p);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140e784b0 symbol=SQ_ServerProp_flt_set_notify_0x140e784b0 status=cleaned name=SQ_ServerProp_flt_set_notify_0x140e784b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flt_set_notify_0x140e784b0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    f32 val = SQGetFloat_SEP(&vm->m_pStackBase[1]);
    u8* p = ent;
    *(f32*)(p + 0x6d64) = val;
    AdvanceViewConeParity_140DD4B30(p);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140e78530 symbol=SQ_ServerProp_flt_set_notify_0x140e78530 status=cleaned name=SQ_ServerProp_flt_set_notify_0x140e78530 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flt_set_notify_0x140e78530(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    f32 val = SQGetFloat_SEP(&vm->m_pStackBase[1]);
    u8* p = ent;
    *(f32*)(p + 0x6d74) = val;
    AdvanceViewConeParity_140DD4B30(p);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140e785b0 symbol=SQ_ServerProp_flt_set_notify_0x140e785b0 status=cleaned name=SQ_ServerProp_flt_set_notify_0x140e785b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_flt_set_notify_0x140e785b0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    f32 val = SQGetFloat_SEP(&vm->m_pStackBase[1]);
    u8* p = ent;
    *(f32*)(p + 0x6d68) = val;
    AdvanceViewConeParity_140DD4B30(p);
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140c8b840 symbol=SQ_ServerProp_int_set_0x140c8b840 status=cleaned name=SQ_ServerProp_int_set_0x140c8b840 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_int_set_0x140c8b840(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    s32 val = SQGetInt_SEP(&vm->m_pStackBase[1]);
    *(s32*)(ent + 0xdc8) = val;
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140c8c7c0 symbol=SQ_ServerProp_int_set_0x140c8c7c0 status=cleaned name=SQ_ServerProp_int_set_0x140c8c7c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_int_set_0x140c8c7c0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    s32 val = SQGetInt_SEP(&vm->m_pStackBase[1]);
    *(s32*)(ent + 0x102c) = val;
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140d1fa40 symbol=SQ_ServerProp_int_set_0x140d1fa40 status=cleaned name=SQ_ServerProp_int_set_0x140d1fa40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_int_set_0x140d1fa40(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    s32 val = SQGetInt_SEP(&vm->m_pStackBase[1]);
    *(s32*)(ent + 0x1680) = val;
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140e75b60 symbol=SQ_ServerProp_int_set_0x140e75b60 status=cleaned name=SQ_ServerProp_int_set_0x140e75b60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_int_set_0x140e75b60(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    s32 val = SQGetInt_SEP(&vm->m_pStackBase[1]);
    *(s32*)(ent + 0x6dc4) = val;
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140e75dd0 symbol=SQ_ServerProp_int_set_0x140e75dd0 status=cleaned name=SQ_ServerProp_int_set_0x140e75dd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_int_set_0x140e75dd0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    s32 val = SQGetInt_SEP(&vm->m_pStackBase[1]);
    *(s32*)(ent + 0x6d9c) = val;
    return SQCheckError_SEP(vm, 0);
}

// @decomp va=0x140c8d480 symbol=SQ_ServerProp_bit0_get_0x140c8d480 status=cleaned name=SQ_ServerProp_bit0_get_0x140c8d480 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bit0_get_0x140c8d480(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u8*)(ent + 0x11f4)) & 1u);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d128c0 symbol=SQ_ServerProp_bit0_get_0x140d128c0 status=cleaned name=SQ_ServerProp_bit0_get_0x140d128c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bit0_get_0x140d128c0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u8*)(ent + 0xdb)) & 1u);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140d21e30 symbol=SQ_ServerProp_bit0_get_0x140d21e30 status=cleaned name=SQ_ServerProp_bit0_get_0x140d21e30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bit0_get_0x140d21e30(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u8*)(ent + 0x237)) & 1u);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e658d0 symbol=SQ_ServerProp_bit0_get_0x140e658d0 status=cleaned name=SQ_ServerProp_bit0_get_0x140e658d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bit0_get_0x140e658d0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u8*)(ent + 0x1210)) & 1u);
    return SQCheckError_SEP(vm, 1);
}

// @decomp va=0x140e789a0 symbol=SQ_ServerProp_bit0_get_0x140e789a0 status=cleaned name=SQ_ServerProp_bit0_get_0x140e789a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerProp_bit0_get_0x140e789a0(SQVM_SEP* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u8*)(ent + 0xda)) & 1u);
    return SQCheckError_SEP(vm, 1);
}
