// @decomp-flags /fp:precise
// Squirrel script bindings, save/restore data ops, KeyValues, string tables, containers, math/graph, and CRC32.

#include "tier0/platform.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <string.h>

namespace AgS2FBatch1
{

struct EventSaveData
{
    u8 pad00[0x1c];
    s32 m_nFlags;       // +0x1c
    u8* m_pFirstNode;   // +0x20
};


struct SaveOpTarget
{
    u8* m_pData;        // +0x00
    u8 pad08[0x08];
    u8* m_pFieldDesc;   // +0x10
};


// @decomp va=0x140d0d950 symbol=CEventsSaveDataOps_Restore_140D0D950 status=cleaned name=CEventsSaveDataOps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEventsSaveDataOps_Restore_140D0D950(u8* self, SaveOpTarget* target, u8* pRestore)
{
    u16 count = *reinterpret_cast<u16*>(target->m_pFieldDesc + 0x14);
    u8* cur = target->m_pData;
    for (u16 i = 0; i < count; ++i)
    {
        s32 elem = (*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(pRestore) + 0x70))(pRestore);
        (*reinterpret_cast<void (**)(u8*, u8*, s32)>(*reinterpret_cast<u8**>(cur) + 0x10))(cur, pRestore, elem);
        cur += 0x28;
    }
}

// @decomp va=0x140d0d9b0 symbol=CEventsSaveDataOps_IsEmpty_140D0D9B0 status=cleaned name=CEventsSaveDataOps::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CEventsSaveDataOps_IsEmpty_140D0D9B0(u8* self, SaveOpTarget* target)
{
    u16 count = *reinterpret_cast<u16*>(target->m_pFieldDesc + 0x14);
    EventSaveData* p = reinterpret_cast<EventSaveData*>(target->m_pData);
    for (s32 i = 0; i < static_cast<s32>(count); ++i, ++p)
    {
        s32 n = 0;
        u8* node = p->m_pFirstNode;
        while (node)
        {
            node = *reinterpret_cast<u8**>(node + 0x48);
            ++n;
        }
        if (n != 0 || p->m_nFlags != 0)
            return false;
    }
    return true;
}
} // namespace AgS2FBatch1

namespace AgS2FBatch3
{

struct NetVarS32_5C7C
{
    s32 val;
    void Set(s32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x1ec;
            (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(ent)))(ent, &val);
            val = v;
        }
    }
};


struct NetVarBool_4AC
{
    u8 val;
    void Set(u8 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x4ac;
            (*reinterpret_cast<void (**)(u8*, u8*)>(*reinterpret_cast<u8**>(ent) + 0x820))(ent, &val);
            val = v;
        }
    }
};

extern "C"
{
    bool SqGetEntity_1410586E0(void* vm, u8** outEnt);
    void SqRaiseError_141055B50(u8* errCtx, void* vm);
    s32 Stricmp_140466D30(const char* a, const char* b);
    const char* GetKvName_140474AE0(u8* kv, s32 a2, const char* fallback);
}


// @decomp va=0x140e725b0 symbol=Sq_IncPlayerCounter5C7C_140E725B0 status=cleaned name=sub_140e725b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_IncPlayerCounter5C7C_140E725B0(u8* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    NetVarS32_5C7C* p = reinterpret_cast<NetVarS32_5C7C*>(ent + 0x5c7c);
    p->Set(p->val + 1);
    u8* vmCtx = *reinterpret_cast<u8**>(vm + 0x60);
    if (*reinterpret_cast<s32*>(vmCtx + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(vmCtx + 0x4428), vm);
    return -1;
}

// @decomp va=0x140d1d0c0 symbol=Sq_SetEntityBool4AC_140D1D0C0 status=cleaned name=sub_140d1d0c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_SetEntityBool4AC_140D1D0C0(u8* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    u8* arg = *reinterpret_cast<u8**>(vm + 0x58);
    bool bVal = (*reinterpret_cast<s32*>(arg + 0x18) != 0);
    reinterpret_cast<NetVarBool_4AC*>(ent + 0x4ac)->Set(bVal);
    u8* vmCtx = *reinterpret_cast<u8**>(vm + 0x60);
    if (*reinterpret_cast<s32*>(vmCtx + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(vmCtx + 0x4428), vm);
    return -1;
}

// @decomp va=0x140d59270 symbol=KeyValues_FindByName_140D59270 status=cleaned name=sub_140d59270 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* KeyValues_FindByName_140D59270(u8* kv, const char* target)
{
    if (!kv || !target || !target[0])
        return nullptr;
    for (u8* sub = *reinterpret_cast<u8**>(kv + 0x38); sub; sub = *reinterpret_cast<u8**>(sub + 0x30))
    {
        const char* name = GetKvName_140474AE0(sub, 0, "");
        if (name && name[0] && Stricmp_140466D30(name, target) == 0)
            return sub;
    }
    return nullptr;
}
} // namespace AgS2FBatch3

namespace AgS2FBatch4
{

struct MinHeap
{
    u8** items;         // +0x00
    s32 alloc;          // +0x08
    s32 count;          // +0x0c
};

extern "C"
{
    void MinHeapSiftDown_140F4D7C0(MinHeap* heap, s32 idx, u8* item);
}


// @decomp va=0x140ca7510 symbol=MinHeap_PopMin_140CA7510 status=cleaned name=sub_140ca7510 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* MinHeap_PopMin_140CA7510(MinHeap* heap)
{
    u8* top = heap->items[0];
    s32 lastIdx = heap->count - 1;
    heap->count = lastIdx;
    u8* last = heap->items[lastIdx];
    s32 hole = 0;
    for (s32 child = 1; child < heap->count; )
    {
        if (child + 1 < heap->count &&
            *reinterpret_cast<float*>(heap->items[child] + 0x10) > *reinterpret_cast<float*>(heap->items[child + 1] + 0x10))
        {
            ++child;
        }
        heap->items[hole] = heap->items[child];
        hole = child;
        child = child * 2 + 1;
    }
    MinHeapSiftDown_140F4D7C0(heap, hole, last);
    return top;
}
} // namespace AgS2FBatch4

namespace AgS2FBatch6
{

struct SaveBlockEntry40
{
    char name[0x24];        // +0x00
    s32 offset;             // +0x24
};

extern "C"
{
    void LogError_1408DDB70(const char* fmt, ...);
}


// @decomp va=0x140c5bd80 symbol=Graph_RemapVal_140C5BD80 status=cleaned name=Graph subsys=server_and_world
extern "C" DECOMP_NOINLINE float Graph_RemapVal_140C5BD80(float val, float a, float b, float c, float d)
{
    if (a == b)
        return (val - b >= 0.0f) ? d : c;
    float out = ((val - a) / (b - a)) * (d - c) + c;
    u32 bits;
    memcpy(&bits, &out, sizeof(bits));
    if ((bits & 0x7f800000u) == 0x7f800000u)
    {
        LogError_1408DDB70("Graph result is infinite val = %f  a = %f  b = %f  c = %f  d = %f\n", val, a, b, c, d);
    }
    return out;
}

// @decomp va=0x140c11eb0 symbol=CSaveRestoreBlockSet_RestoreField_140C11EB0 status=cleaned name=CSaveRestoreBlockSet::vfunc_11 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSaveRestoreBlockSet_RestoreField_140C11EB0(u8* self, u8* handler, s32 baseOff, u8* pRestore, u8 flag)
{
    const char* name = (*reinterpret_cast<const char* (**)(u8*)>(*reinterpret_cast<u8**>(handler)))(handler);
    s32 count = *reinterpret_cast<s32*>(self + 0x68);
    for (s32 i = 0; i < count; ++i)
    {
        SaveBlockEntry40* entries = *reinterpret_cast<SaveBlockEntry40**>(self + 0x50);
        if (strcmp(entries[i].name, name) == 0)
        {
            s32 off = entries[i].offset;
            if (off != -1)
            {
                (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(pRestore) + 8))(pRestore, off + baseOff);
                (*reinterpret_cast<void (**)(u8*, u8*, u8)>(*reinterpret_cast<u8**>(handler) + 0x38))(handler, pRestore, flag);
            }
            return;
        }
    }
}
} // namespace AgS2FBatch6

namespace AgS2FSmall1
{
extern "C"
{
    u8 g_VTable_1414F89B0[];
    void CRC32_ProcessBuffer_14046DEE0(u32* crc, const void* buf, s64 len);
    void UtlStrSet_14047FA30(u8* dst, const char* src, s64 len);
}


// @decomp va=0x140e48860 symbol=CRC32_String_140E48860 status=cleaned name=sub_140e48860 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 CRC32_String_140E48860(const char* str)
{
    u32 crc = 0xffffffffu;
    CRC32_ProcessBuffer_14046DEE0(&crc, str, static_cast<s32>(strlen(str)));
    return ~crc;
}

// @decomp va=0x140c95700 symbol=UtlBufStr_Ctor_140C95700 status=cleaned name=sub_140c95700 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* UtlBufStr_Ctor_140C95700(u8* self, const char* str)
{
    *reinterpret_cast<void**>(self) = g_VTable_1414F89B0;
    u8* buf = self + 8;
    *reinterpret_cast<u64*>(buf) = 0;
    *reinterpret_cast<u64*>(buf + 8) = 0;
    *reinterpret_cast<u64*>(buf + 16) = 0;
    *reinterpret_cast<u64*>(buf + 24) = 0;
    s64 len = str ? static_cast<s64>(strlen(str)) + 1 : 0;
    UtlStrSet_14047FA30(buf, str, len);
    return self;
}
} // namespace AgS2FSmall1

namespace AgS2FSmall2
{
extern "C"
{
    u32 g_nStrTableCount_165C4D1C4;
    const char** g_ppStrTable_165C4D1B8;
}


// @decomp va=0x140c726b0 symbol=StrTable_Find_140C726B0 status=cleaned name=sub_140c726b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 StrTable_Find_140C726B0(const char* name)
{
    u64 n = g_nStrTableCount_165C4D1C4;
    for (u64 i = 0; i < n; ++i)
    {
        const char* cur = g_ppStrTable_165C4D1B8[i];
        if (!cur)
            break;
        if (strcmp(cur, name) == 0)
        {
            if (static_cast<s32>(i) < 0)
                return 0x7fffu;
            return static_cast<u16>(i);
        }
    }
    return 0x7fffu;
}
} // namespace AgS2FSmall2

namespace AgS2FSmall3
{
extern "C"
{
    const char* g_PrefNames_14131B670[5];
}


// @decomp va=0x140d74ea0 symbol=CPrefDataOps_Parse_140D74EA0 status=cleaned name=CPrefDataOps::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CPrefDataOps_Parse_140D74EA0(u8* self, s32** ppOut, const char* str)
{
    s32* out = *ppOut;
    for (s32 i = 0; i < 5; ++i)
    {
        if (strcmp(str, g_PrefNames_14131B670[i]) == 0)
        {
            *out = i - 1;
            return true;
        }
    }
    return false;
}
} // namespace AgS2FSmall3

namespace AgS2FSmall5
{

struct SqVM
{
    u8 pad00[0x58];
    u8* m_pStackInfo;       // +0x58
    u8* m_pSharedState;     // +0x60
};


struct NetVarS32_5C7C
{
    s32 val;
    void Set(s32 v)
    {
        if (val != v)
        {
            u8* owner = reinterpret_cast<u8*>(this) - 0x1ec;
            (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(owner)))(owner, &val);
            val = v;
        }
    }
};


struct NetVarU32_234
{
    u32 val;
    void Set(u32 v)
    {
        if (val != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - 0x234;
            (*reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8))(ent, &val);
            val = v;
        }
    }
};

using AgS2FBatch3::SqGetEntity_1410586E0;
using AgS2FBatch3::SqRaiseError_141055B50;


// @decomp va=0x140e72520 symbol=Sq_DecPlayerCounter5C7C_140E72520 status=cleaned name=sub_140e72520 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_DecPlayerCounter5C7C_140E72520(SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    NetVarS32_5C7C* pCounter = reinterpret_cast<NetVarS32_5C7C*>(ent + 0x5c7c);
    s32 cur = pCounter->val;
    if (cur > 0)
        pCounter->Set(cur - 1);
    u8* ss = vm->m_pSharedState;
    if (*reinterpret_cast<s32*>(ss + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(ss + 0x4428), vm);
    return -1;
}

// @decomp va=0x140e745d0 symbol=Sq_SetEntityFlag20_140E745D0 status=cleaned name=sub_140e745d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_SetEntityFlag20_140E745D0(SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    NetVarU32_234* pFlags = reinterpret_cast<NetVarU32_234*>(ent + 0x234);
    pFlags->Set(pFlags->val | 0x20u);
    u8* ss = vm->m_pSharedState;
    if (*reinterpret_cast<s32*>(ss + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(ss + 0x4428), vm);
    return -1;
}

// @decomp va=0x140e74660 symbol=Sq_ClearEntityFlag20_140E74660 status=cleaned name=sub_140e74660 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_ClearEntityFlag20_140E74660(SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    NetVarU32_234* pFlags = reinterpret_cast<NetVarU32_234*>(ent + 0x234);
    pFlags->Set(pFlags->val & ~0x20u);
    u8* ss = vm->m_pSharedState;
    if (*reinterpret_cast<s32*>(ss + 0x4438) == 0)
        return 0;
    SqRaiseError_141055B50(*reinterpret_cast<u8**>(ss + 0x4428), vm);
    return -1;
}
} // namespace AgS2FSmall5

namespace AgS2FSmall6
{

struct Variant16
{
    u64 type;               // +0x00
    union
    {
        u64 u64Val;
        struct
        {
            s32 s32Val;
            s32 padVal;
        };
        u64* pRefObj;
    };
};


struct SqVM
{
    u8 pad00[0x58];
    u8* m_pStackInfo;       // +0x58
    u8* m_pSharedState;     // +0x60
    u8 pad68[0x10];
    s32 m_nTop;             // +0x78
    u8 pad7C[0x0C];
    Variant16* m_pStack;    // +0x88
};


struct NetVarF32_5C48
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* owner = reinterpret_cast<u8*>(this) - 0x1b8;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(owner)))(owner, &val);
            val = v;
        }
    }
};


struct NetVarF32_5CA0
{
    float val;
    void Set(float v)
    {
        if (val != v)
        {
            u8* owner = reinterpret_cast<u8*>(this) - 0x210;
            (*reinterpret_cast<void (**)(u8*, float*)>(*reinterpret_cast<u8**>(owner)))(owner, &val);
            val = v;
        }
    }
};


static inline void PushSqInt(SqVM* vm, s32 val)
{
    Variant16 v;
    v.type = 0x5000002ULL;
    v.u64Val = 0;
    v.s32Val = val;
    s32 top = vm->m_nTop;
    vm->m_nTop = top + 1;
    Variant16* dst = vm->m_pStack + static_cast<s64>(top);
    if (dst->type & 0x8000000ULL)
    {
        u64* ref = dst->pRefObj;
        *dst = v;
        if (!--(*reinterpret_cast<s32*>(reinterpret_cast<u8*>(ref) + 8)))
            (*reinterpret_cast<void (**)(u64*)>(*ref + 8))(ref);
    }
    else
    {
        *dst = v;
    }
}

using AgS2FBatch3::SqGetEntity_1410586E0;
using AgS2FBatch3::SqRaiseError_141055B50;

static __forceinline s32 SqReturn0(SqVM* vm)
{
    s32 ret = 0;
    u8* ss = vm->m_pSharedState;
    if (*reinterpret_cast<s32*>(ss + 0x4438) != 0)
    {
        SqRaiseError_141055B50(*reinterpret_cast<u8**>(ss + 0x4428), vm);
        ret = -1;
    }
    return ret;
}

// @decomp va=0x140e715f0 symbol=Sq_ZeroPlayerFloat5C48_140E715F0 status=cleaned name=sub_140e715f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_ZeroPlayerFloat5C48_140E715F0(SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    reinterpret_cast<NetVarF32_5C48*>(ent + 0x5c48)->Set(0.0f);
    return SqReturn0(vm);
}

// @decomp va=0x140e7ab90 symbol=Sq_ZeroPlayerFloat5CA0_140E7AB90 status=cleaned name=sub_140e7ab90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_ZeroPlayerFloat5CA0_140E7AB90(SqVM* vm)
{
    u8* ent;
    if (!SqGetEntity_1410586E0(vm, &ent))
        return -1;
    reinterpret_cast<NetVarF32_5CA0*>(ent + 0x5ca0)->Set(0.0f);
    return SqReturn0(vm);
}
} // namespace AgS2FSmall6
