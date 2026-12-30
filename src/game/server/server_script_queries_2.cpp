// Server-side Squirrel entity state queries, bitfield checks, mutators, and world queries.

#include "tier0/platform.h"
#include "vscript/native_calls.h"
#include "mathlib/vector.h"

struct SQString_SSQ2
{
    u8 pad_00[0x40];
    char m_szVal[1];            // +0x40
};

struct SQObject_SSQ2
{
    union
    {
        struct
        {
            u32 m_nType;        // +0x00
            u32 pad_04;
            union
            {
                s32 m_nInt;
                f32 m_flFloat;
                void* m_pPtr;
                SQString_SSQ2* m_pStr;
            };                  // +0x08
        };
        struct
        {
            u32 m_nVecType;     // +0x00
            Vector m_vecVal;    // +0x04..+0x0f
        };
    };
};

struct SQSharedState_SSQ2
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SSQ2
{
    u8 pad_00[0x58];
    SQObject_SSQ2* m_pStackBase;  // +0x58
    SQSharedState_SSQ2* m_pShared; // +0x60
};

struct CGlobalVars_SSQ2
{
    u8 pad_00[0x10];
    f32 curtime;                // +0x10
    u8 pad_14[0x14];
    f32 m_flTime28;             // +0x28
};

extern "C" CGlobalVars_SSQ2* g_pGlobals_SSQ2;
extern "C" void* g_pWorldEntity_SSQ2;
extern "C" u32 g_nPlayerDataOffset_SSQ2;
extern "C" u32 g_nPlayerStateOffset_SSQ2;
extern "C" const char* g_szStateTable_SSQ2[];

extern "C" void sq_pushentity_SSQ2(SQVM_SSQ2* vm, void* ent);
extern "C" void sq_pushvector_SSQ2(SQVM_SSQ2* vm, const Vector* v);
extern "C" void sq_pushstring_SSQ2(SQVM_SSQ2* vm, const char* s, s32 len);

extern "C" void* CreatePlayerTaskList_140C06AA0();
extern "C" void* FindFirstActiveEntity_140CB4DD0();
extern "C" void* SQWorld_StrVecStrIntEnt_SSQ2(const char* s1, const Vector* v, const char* s2, s32 a);
extern "C" void* SQWorld_StrVec2Ent_SSQ2(const char* s, const Vector* v1, const Vector* v2);
extern "C" bool SQEnt_BoolToBool_SSQ2(void* ent, bool b);
extern "C" void* SQEnt_StrToPtr_SSQ2(void* ent, const char* s);
extern "C" void SQEnt_UpdateVec_SSQ2(void* ent);
extern "C" bool SQEnt_FloatToBool_SSQ2(void* ent, f32 v);
extern "C" bool SQEnt_VecBoolToBool_SSQ2(void* ent, const Vector* v, bool b);
extern "C" const Vector* SQEnt_Int2ToVec_SSQ2(void* ent, s32 a, s32 b);
extern "C" bool SQEnt_Vec3ToBool_SSQ2(void* ent, const Vector* v1, const Vector* v2, const Vector* v3);
extern "C" bool SQEnt_IntZeroFloatToBool_SSQ2(void* ent, s32 a, s32 b, f32 c);
extern "C" void* SQEnt_BoolFloat2ToEnt_SSQ2(void* ent, bool b, f32 f1, f32 f2);
extern "C" f32 SQEnt_GetFloat0_SSQ2(void* ent);
extern "C" u64 SQEnt_LookupBitMask_SSQ2(const char* s);
extern "C" bool SQEnt_Int0ToBool_SSQ2(void* ent, s32 zero);
extern "C" bool SQEnt_CheckReady_SSQ2(void* ent);
extern "C" void* SQEnt_Int0ToEnt_SSQ2(void* ent, s32 zero);
extern "C" bool SQPlayer_CheckDataKey_SSQ2(void* store, void* tbl, const char* key);
extern "C" bool SQEnt_IntToBool_SSQ2(void* ent, s32 a);

static FORCEINLINE s32 SQCheckError_SSQ2(SQVM_SSQ2* vm, s32 retCount)
{
    SQSharedState_SSQ2* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQGetInt_SSQ2(SQObject_SSQ2* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQGetFloat_SSQ2(SQObject_SSQ2* arg)
{
    return (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}

// ============================================================================
// Entity Bitfield & State Comparison Boolean Queries
// ============================================================================

// @decomp va=0x140c8d580 symbol=SQ_EntBitGet_0x140c8d580 status=cleaned name=sub_140c8d580 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBitGet_0x140c8d580(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x11f4) >> 2) & 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d141a0 symbol=SQ_EntBitGet_0x140d141a0 status=cleaned name=sub_140d141a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBitGet_0x140d141a0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0xd8) >> 7) & 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d163c0 symbol=SQ_EntBitGet_0x140d163c0 status=cleaned name=sub_140d163c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBitGet_0x140d163c0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0xc8) >> 1) & 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1ce00 symbol=SQ_EntBitGet_0x140d1ce00 status=cleaned name=sub_140d1ce00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBitGet_0x140d1ce00(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0xd8) >> 8) & 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d24940 symbol=SQ_EntBitGet_0x140d24940 status=cleaned name=sub_140d24940 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBitGet_0x140d24940(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0xdbc) >> 7) & 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e6d900 symbol=SQ_EntBitGet_0x140e6d900 status=cleaned name=sub_140e6d900 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBitGet_0x140e6d900(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x234) >> 8) & 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e6d970 symbol=SQ_EntBitGet_0x140e6d970 status=cleaned name=sub_140e6d970 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBitGet_0x140e6d970(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x234) >> 7) & 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e72d20 symbol=SQ_EntBitGet_0x140e72d20 status=cleaned name=sub_140e72d20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBitGet_0x140e72d20(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x60dc) >> 5) & 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e74400 symbol=SQ_EntBitGet_0x140e74400 status=cleaned name=sub_140e74400 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBitGet_0x140e74400(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x6128) >> 3) & 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e746f0 symbol=SQ_EntBitGet_0x140e746f0 status=cleaned name=sub_140e746f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBitGet_0x140e746f0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x6128) >> 2) & 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// Negated bitfield getters

// @decomp va=0x140d166d0 symbol=SQ_EntNotBitGet_0x140d166d0 status=cleaned name=sub_140d166d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntNotBitGet_0x140d166d0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8 b = ~(u8)(*(u32*)(ent + 0xc8) >> 11) & 1u;
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d181f0 symbol=SQ_EntNotBitGet_0x140d181f0 status=cleaned name=sub_140d181f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntNotBitGet_0x140d181f0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8 b = ~(u8)(*(u32*)(ent + 0x230) >> 0x1a) & 1u;
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1afd0 symbol=SQ_EntNotBitGet_0x140d1afd0 status=cleaned name=sub_140d1afd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntNotBitGet_0x140d1afd0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8 b = ~(u8)(*(u32*)(ent + 0x230) >> 0x19) & 1u;
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1ccf0 symbol=SQ_EntNotBitGet_0x140d1ccf0 status=cleaned name=sub_140d1ccf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntNotBitGet_0x140d1ccf0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8 b = ~(u8)(*(u32*)(ent + 0xc8) >> 5) & 1u;
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSQ2(vm, 1);
}

// State / field equality and inequality checks

// @decomp va=0x140d1ecd0 symbol=SQ_EntStateEq_0x140d1ecd0 status=cleaned name=sub_140d1ecd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq_0x140d1ecd0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x17fc) == 12);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1ed40 symbol=SQ_EntStateEq_0x140d1ed40 status=cleaned name=sub_140d1ed40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq_0x140d1ed40(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x17fc) == 11);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1edb0 symbol=SQ_EntStateEq_0x140d1edb0 status=cleaned name=sub_140d1edb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq_0x140d1edb0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x17fc) == 10);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1ee20 symbol=SQ_EntStateEq_0x140d1ee20 status=cleaned name=sub_140d1ee20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq_0x140d1ee20(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x17fc) == 9);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1ee90 symbol=SQ_EntStateEq_0x140d1ee90 status=cleaned name=sub_140d1ee90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq_0x140d1ee90(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x17fc) == 8);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1ef00 symbol=SQ_EntStateRange_0x140d1ef00 status=cleaned name=sub_140d1ef00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateRange_0x140d1ef00(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (u32)(*(s32*)(ent + 0x17fc) - 6) <= 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1ef70 symbol=SQ_EntStateEq_0x140d1ef70 status=cleaned name=sub_140d1ef70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq_0x140d1ef70(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x17fc) == 5);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1efe0 symbol=SQ_EntStateEq_0x140d1efe0 status=cleaned name=sub_140d1efe0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq_0x140d1efe0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x17fc) == 3);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1f050 symbol=SQ_EntStateEq_0x140d1f050 status=cleaned name=sub_140d1f050 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq_0x140d1f050(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x17fc) == 2);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1f0c0 symbol=SQ_EntStateRange_0x140d1f0c0 status=cleaned name=sub_140d1f0c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateRange_0x140d1f0c0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (u32)(*(s32*)(ent + 0x17fc) - 2) <= 1u);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1f1c0 symbol=SQ_EntStateEq_0x140d1f1c0 status=cleaned name=sub_140d1f1c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq_0x140d1f1c0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x17fc) == 1);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1f230 symbol=SQ_EntStateNe0_0x140d1f230 status=cleaned name=sub_140d1f230 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateNe0_0x140d1f230(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x17fc) != 0);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e6da70 symbol=SQ_EntStateEq_0x140e6da70 status=cleaned name=sub_140e6da70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq_0x140e6da70(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x65f0) == 2);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e6dae0 symbol=SQ_EntStateEq0_0x140e6dae0 status=cleaned name=sub_140e6dae0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq0_0x140e6dae0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x65f0) == 0);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e737f0 symbol=SQ_EntStateNe0_0x140e737f0 status=cleaned name=sub_140e737f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateNe0_0x140e737f0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x6280) != 0);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e76dc0 symbol=SQ_EntStateEq_0x140e76dc0 status=cleaned name=sub_140e76dc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateEq_0x140e76dc0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x7b60) == 2);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e76e30 symbol=SQ_EntStateNe0_0x140e76e30 status=cleaned name=sub_140e76e30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStateNe0_0x140e76e30(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x7b60) != 0);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e773f0 symbol=SQ_EntByteEq_0x140e773f0 status=cleaned name=sub_140e773f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntByteEq_0x140e773f0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(u8*)(ent + 0x308) == 0xc);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e774c0 symbol=SQ_EntIntGt0_0x140e774c0 status=cleaned name=sub_140e774c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIntGt0_0x140e774c0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(s32*)(ent + 0x5ab4) > 0);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e7c810 symbol=SQ_EntByteEq_0x140e7c810 status=cleaned name=sub_140e7c810 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntByteEq_0x140e7c810(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(u8*)(ent + 0x308) == 9);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e66840 symbol=SQ_EntByteEq0_0x140e66840 status=cleaned name=sub_140e66840 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntByteEq0_0x140e66840(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, *(u8*)(ent + 0xb90) == 0);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d176e0 symbol=SQ_EntMaskTest_0x140d176e0 status=cleaned name=sub_140d176e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntMaskTest_0x140d176e0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ScriptNative::PushBool(vm, (*(u32*)(ent + 0x230) & 0x2001u) != 0);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d18720 symbol=SQ_EntIsWorld_0x140d18720 status=cleaned name=sub_140d18720 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIsWorld_0x140d18720(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    ScriptNative::PushBool(vm, ent == g_pWorldEntity_SSQ2);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d14ad0 symbol=SQ_EntCondBool_0x140d14ad0 status=cleaned name=sub_140d14ad0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCondBool_0x140d14ad0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8 v = (*(u32*)(ent + 0x4a8) > 0) ? 0 : *(u8*)(ent + 0x4a4);
    ScriptNative::PushBool(vm, v == 0);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1d200 symbol=SQ_EntCondBool_0x140d1d200 status=cleaned name=sub_140d1d200 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCondBool_0x140d1d200(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 ok = 0;
    if (!(*(u8*)(ent + 0x230) & 1))
        ok = (*(u8*)(ent + 0x499) == 0);
    ScriptNative::PushBool(vm, ok);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e66a90 symbol=SQ_EntCondBool_0x140e66a90 status=cleaned name=sub_140e66a90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCondBool_0x140e66a90(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 ok = 0;
    if (*(u8*)(ent + 0xb90) == 0)
        ok = (*(s32*)(ent + 0xca0) != 0);
    ScriptNative::PushBool(vm, ok);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e6cfa0 symbol=SQ_PlayerDataBool_0x140e6cfa0 status=cleaned name=sub_140e6cfa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_PlayerDataBool_0x140e6cfa0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8* store = *(u8**)(ent + 0x5f08);
    u32 val = store[g_nPlayerDataOffset_SSQ2];
    ScriptNative::PushBool(vm, val);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e72920 symbol=SQ_EntCondByte_0x140e72920 status=cleaned name=sub_140e72920 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCondByte_0x140e72920(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8 v = (*(u8*)(ent + 0x6ecc) == 0) ? 0 : *(u8*)(ent + 0x6ece);
    ScriptNative::PushBool(vm, v);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e76900 symbol=SQ_EntCondByte_0x140e76900 status=cleaned name=sub_140e76900 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCondByte_0x140e76900(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8 v = (*(s32*)(ent + 0x7b60) == 0) ? 0 : *(u8*)(ent + 0x7ba0);
    ScriptNative::PushBool(vm, v);
    return SQCheckError_SSQ2(vm, 1);
}

// ============================================================================
// Entity Direct Field Mutators (ent_c0)
// ============================================================================

// @decomp va=0x140d1d800 symbol=SQ_EntSetByte0_0x140d1d800 status=cleaned name=sub_140d1d800 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetByte0_0x140d1d800(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(u8*)(ent + 0x5948) = 0;
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140d1d860 symbol=SQ_EntSetByte1_0x140d1d860 status=cleaned name=sub_140d1d860 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetByte1_0x140d1d860(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(u8*)(ent + 0x5948) = 1;
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140e6a5d0 symbol=SQ_EntSetByte1_0x140e6a5d0 status=cleaned name=sub_140e6a5d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetByte1_0x140e6a5d0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(u8*)(ent + 0x7bd8) = 1;
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140e76090 symbol=SQ_EntSetByte1_0x140e76090 status=cleaned name=sub_140e76090 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetByte1_0x140e76090(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(u8*)(ent + 0x6d84) = 1;
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140e760f0 symbol=SQ_EntSetByte1_0x140e760f0 status=cleaned name=sub_140e760f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetByte1_0x140e760f0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    *(u8*)(ent + 0x6d85) = 1;
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140e74570 symbol=SQ_EntIncInt_0x140e74570 status=cleaned name=sub_140e74570 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIncInt_0x140e74570(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    (*(s32*)(ent + 0x6108))++;
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140e75f90 symbol=SQ_EntIncInt_0x140e75f90 status=cleaned name=sub_140e75f90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIncInt_0x140e75f90(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    (*(s32*)(ent + 0x6d88))++;
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140e75ed0 symbol=SQ_EntIncInt2_0x140e75ed0 status=cleaned name=sub_140e75ed0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIncInt2_0x140e75ed0(SQVM_SSQ2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    (*(s32*)(ent + 0x6d88))++;
    (*(s32*)(ent + 0x6d8c))++;
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140e75f30 symbol=SQ_EntIncInt2_0x140e75f30 status=cleaned name=sub_140e75f30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIncInt2_0x140e75f30(SQVM_SSQ2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    (*(s32*)(ent + 0x6d88))++;
    (*(s32*)(ent + 0x6d90))++;
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140d1e660 symbol=SQ_EntNoop_0x140d1e660 status=cleaned name=sub_140d1e660 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntNoop_0x140d1e660(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140d18180 symbol=SQ_EntSetFlagBit_0x140d18180 status=cleaned name=sub_140d18180 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetFlagBit_0x140d18180(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 flags = *(u32*)(ent + 0x230);
    *(u32*)(ent + 0x230) = vm->m_pStackBase[1].m_nInt ? (flags | (1u << 0x1b)) : (flags & ~(1u << 0x1b));
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140d18260 symbol=SQ_EntSetFlagBit_0x140d18260 status=cleaned name=sub_140d18260 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetFlagBit_0x140d18260(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 flags = *(u32*)(ent + 0x230);
    *(u32*)(ent + 0x230) = vm->m_pStackBase[1].m_nInt ? (flags & ~(1u << 0x1a)) : (flags | (1u << 0x1a));
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140d1af60 symbol=SQ_EntSetFlagBit_0x140d1af60 status=cleaned name=sub_140d1af60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetFlagBit_0x140d1af60(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 flags = *(u32*)(ent + 0x230);
    *(u32*)(ent + 0x230) = vm->m_pStackBase[1].m_nInt ? (flags | (1u << 0x15)) : (flags & ~(1u << 0x15));
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140d1b040 symbol=SQ_EntSetFlagBit_0x140d1b040 status=cleaned name=sub_140d1b040 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetFlagBit_0x140d1b040(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u32 flags = *(u32*)(ent + 0x230);
    *(u32*)(ent + 0x230) = vm->m_pStackBase[1].m_nInt ? (flags & ~(1u << 0x19)) : (flags | (1u << 0x19));
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140c8d3f0 symbol=SQ_EntSetExpireTime_0x140c8d3f0 status=cleaned name=sub_140c8d3f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetExpireTime_0x140c8d3f0(SQVM_SSQ2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    f32 val = SQGetFloat_SSQ2(&vm->m_pStackBase[1]);
    u8* ent = (u8*)rawEnt;
    if (val >= 0.0f)
        *(f32*)(ent + 0x1214) = val + g_pGlobals_SSQ2->curtime;
    else
        *(f32*)(ent + 0x1214) = -1.0f;
    return SQCheckError_SSQ2(vm, 0);
}

// @decomp va=0x140e75cf0 symbol=SQ_EntSet5Ints_0x140e75cf0 status=cleaned name=sub_140e75cf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSet5Ints_0x140e75cf0(SQVM_SSQ2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    SQObject_SSQ2* base = vm->m_pStackBase;
    s32 e = SQGetInt_SSQ2(&base[5]);
    s32 d = SQGetInt_SSQ2(&base[4]);
    s32 c = SQGetInt_SSQ2(&base[3]);
    s32 b = SQGetInt_SSQ2(&base[2]);
    s32 a = SQGetInt_SSQ2(&base[1]);
    u8* ent = (u8*)rawEnt;
    *(s32*)(ent + 0x6da0) = a;
    *(s32*)(ent + 0x6da4) = b;
    *(s32*)(ent + 0x6da8) = c;
    *(s32*)(ent + 0x6dac) = d;
    *(s32*)(ent + 0x6db0) = e;
    return SQCheckError_SSQ2(vm, 0);
}

// ============================================================================
// Entity & World Native Query Wrappers (pbool_c1, pent_c1, pvec_c1)
// ============================================================================

// @decomp va=0x140d169e0 symbol=SQ_EntBoolToBool_0x140d169e0 status=cleaned name=sub_140d169e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBoolToBool_0x140d169e0(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    bool r = SQEnt_BoolToBool_SSQ2(ent, vm->m_pStackBase[1].m_nInt != 0);
    ScriptNative::PushBool(vm, r);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d18440 symbol=SQ_EntStrHasPtr_0x140d18440 status=cleaned name=sub_140d18440 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStrHasPtr_0x140d18440(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    void* p = SQEnt_StrToPtr_SSQ2(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    ScriptNative::PushBool(vm, p != NULL);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d1e930 symbol=SQ_EntFloatToBool_0x140d1e930 status=cleaned name=sub_140d1e930 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntFloatToBool_0x140d1e930(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    f32 v = SQGetFloat_SSQ2(&vm->m_pStackBase[1]);
    bool r = SQEnt_FloatToBool_SSQ2(ent, v);
    ScriptNative::PushBool(vm, r);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d22150 symbol=SQ_EntVecBoolToBool_0x140d22150 status=cleaned name=sub_140d22150 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntVecBoolToBool_0x140d22150(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSQ2* base = vm->m_pStackBase;
    bool r = SQEnt_VecBoolToBool_SSQ2(ent, &base[1].m_vecVal, base[2].m_nInt != 0);
    ScriptNative::PushBool(vm, r);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e66bb0 symbol=SQ_EntVec3ToBool_0x140e66bb0 status=cleaned name=sub_140e66bb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntVec3ToBool_0x140e66bb0(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSQ2* base = vm->m_pStackBase;
    bool r = SQEnt_Vec3ToBool_SSQ2(ent, &base[1].m_vecVal, &base[2].m_vecVal, &base[3].m_vecVal);
    ScriptNative::PushBool(vm, r);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e67300 symbol=SQ_EntInt0FloatToBool_0x140e67300 status=cleaned name=sub_140e67300 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntInt0FloatToBool_0x140e67300(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    s32 a = SQGetInt_SSQ2(&vm->m_pStackBase[1]);
    bool r = SQEnt_IntZeroFloatToBool_SSQ2(ent, a, 0, 0.0f);
    ScriptNative::PushBool(vm, r);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e70fa0 symbol=SQ_EntInt0ToBool_0x140e70fa0 status=cleaned name=sub_140e70fa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntInt0ToBool_0x140e70fa0(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    bool r = SQEnt_Int0ToBool_SSQ2(ent, 0);
    ScriptNative::PushBool(vm, r);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e754b0 symbol=SQ_PlayerCheckDataKey_0x140e754b0 status=cleaned name=sub_140e754b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_PlayerCheckDataKey_0x140e754b0(SQVM_SSQ2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    void** tbl = *(void***)(ent + 0x5f10);
    auto* args = vm->m_pStackBase;
    void* store = *(void**)(ent + 0x5f08);
    bool r = SQPlayer_CheckDataKey_SSQ2(store, *tbl, args[1].m_pStr->m_szVal);
    ScriptNative::PushBool(vm, r);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e7a930 symbol=SQ_EntIntToBool_0x140e7a930 status=cleaned name=sub_140e7a930 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIntToBool_0x140e7a930(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    s32 a = SQGetInt_SSQ2(&vm->m_pStackBase[1]);
    bool r = SQEnt_IntToBool_SSQ2(ent, a);
    ScriptNative::PushBool(vm, r);
    return SQCheckError_SSQ2(vm, 1);
}

// PushEntity / PushVector wrappers

// @decomp va=0x140c8b8b0 symbol=SQ_WorldGetEnt0_0x140c8b8b0 status=cleaned name=sub_140c8b8b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldGetEnt0_0x140c8b8b0(SQVM_SSQ2* vm)
{
    sq_pushentity_SSQ2(vm, CreatePlayerTaskList_140C06AA0());
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d260c0 symbol=SQ_WorldGetEnt0_0x140d260c0 status=cleaned name=sub_140d260c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldGetEnt0_0x140d260c0(SQVM_SSQ2* vm)
{
    sq_pushentity_SSQ2(vm, FindFirstActiveEntity_140CB4DD0());
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e6ce90 symbol=SQ_EntBoolFloat2ToEnt_0x140e6ce90 status=cleaned name=sub_140e6ce90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBoolFloat2ToEnt_0x140e6ce90(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSQ2* base = vm->m_pStackBase;
    f32 f2 = SQGetFloat_SSQ2(&base[3]);
    f32 f1 = SQGetFloat_SSQ2(&base[2]);
    void* out = SQEnt_BoolFloat2ToEnt_SSQ2(ent, base[1].m_nInt != 0, f1, f2);
    sq_pushentity_SSQ2(vm, out);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140e73510 symbol=SQ_EntInt0ToEnt_0x140e73510 status=cleaned name=sub_140e73510 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntInt0ToEnt_0x140e73510(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    void* out = SQEnt_Int0ToEnt_SSQ2(ent, 0);
    sq_pushentity_SSQ2(vm, out);
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d24610 symbol=SQ_EntIntConstPushVec_0x140d24610 status=cleaned name=sub_140d24610 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIntConstPushVec_0x140d24610(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    s32 a = SQGetInt_SSQ2(&vm->m_pStackBase[1]);
    sq_pushvector_SSQ2(vm, SQEnt_Int2ToVec_SSQ2(ent, a, 2));
    return SQCheckError_SSQ2(vm, 1);
}

// @decomp va=0x140d24720 symbol=SQ_EntIntConstPushVec_0x140d24720 status=cleaned name=sub_140d24720 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIntConstPushVec_0x140d24720(SQVM_SSQ2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    s32 a = SQGetInt_SSQ2(&vm->m_pStackBase[1]);
    sq_pushvector_SSQ2(vm, SQEnt_Int2ToVec_SSQ2(ent, a, 0));
    return SQCheckError_SSQ2(vm, 1);
}
