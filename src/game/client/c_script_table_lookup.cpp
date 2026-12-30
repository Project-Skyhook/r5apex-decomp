#include <intrin.h>
// Client script lookups into thread-safe entity descriptor tables.
#include "tier0/platform.h"

namespace ScriptTableLookup
{
struct CTableEntry
{
    u16 m_nKey;        // +0x00
    u8 m_pad02[0x48];
    u16 m_nValue;      // +0x4a
};

struct CUtlTable
{
    u8 m_pad00[0x08];
    CTableEntry* m_pEntries;  // +0x08
    u16 m_nCount;             // +0x10
    u8 m_pad12[0x14];
    u16 m_nMaxIndex;          // +0x26
};

struct VM
{
    u8 m_pad00[0x60];
    u8* m_pState;             // +0x60
};

extern "C" void (*EnterTableLock_141296960)(void*);
extern "C" void (*LeaveTableLock_141296968)(void*);

extern "C" u8 g_TableLock_160735440[];
extern "C" CUtlTable g_TableA_1607353D0;
extern "C" CUtlTable g_TableB_160735400;

extern "C" bool ReadShortArg_1408CACE0(VM* vm, s32 argIndex, u16* out);
extern "C" u16 FindEntry_1402A6480(CUtlTable* table, u16* key);
extern "C" CTableEntry* GetEntry_1402A6900(CUtlTable* table, u16 index);
extern "C" void PushInt_141061C70(VM* vm, s32 value);
extern "C" void RaiseError_141055B50(void* ctx, VM* vm);

static FORCEINLINE s32 FinishCall(VM* vm, s32 result)
{
    u8* state = vm->m_pState;
    if (*reinterpret_cast<s32*>(state + 0x4438))
    {
        RaiseError_141055B50(*reinterpret_cast<void**>(state + 0x4428), vm);
        return -1;
    }
    return result;
}

template<CUtlTable& Table>
static FORCEINLINE s32 LookupValue(VM* vm)
{
    u16 key = 0;
    s32 result;
    if (!ReadShortArg_1408CACE0(vm, 2, &key))
    {
        result = -1;
    }
    else
    {
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(vm), 0, &address);
        vm = reinterpret_cast<VM*>(address);
        EnterTableLock_141296960(g_TableLock_160735440);
        u16 idx = FindEntry_1402A6480(&Table, &key);
        s32 value = 0;
        if (idx < Table.m_nCount && idx <= Table.m_nMaxIndex && GetEntry_1402A6900(&Table, idx)->m_nKey != idx)
        {
            const s64 offset = idx * sizeof(CTableEntry);
            auto* entries = reinterpret_cast<CTableEntry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(Table.m_pEntries))));
            const s64 entryOffset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset));
            const auto* entry = reinterpret_cast<CTableEntry*>(reinterpret_cast<u8*>(entries) + entryOffset);
            value = entry->m_nValue;
        }
        PushInt_141061C70(vm, value);
        LeaveTableLock_141296968(g_TableLock_160735440);
        result = 1;
    }
    return FinishCall(vm, result);
}
} // namespace ScriptTableLookup

using namespace ScriptTableLookup;

// @decomp va=0x1408f43b0 symbol=SQ_LookupTableA_1408F43B0 status=cleaned name=SQ_LookupTableA subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_LookupTableA_1408F43B0(VM* vm)
{
    return LookupValue<g_TableA_1607353D0>(vm);
}


// @decomp va=0x1408f4490 symbol=SQ_LookupTableB_1408F4490 status=cleaned name=SQ_LookupTableB subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_LookupTableB_1408F4490(VM* vm)
{
    return LookupValue<g_TableB_160735400>(vm);
}
