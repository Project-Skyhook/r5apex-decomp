#include <stdint.h>
#include <stddef.h>
#include "tier0/platform.h"

namespace ClientScriptNames {

struct C_BaseEntity {
    u8   pad0[0x38];
    int  m_nEntIndex;     // +0x38
    u8   pad3C[0x358];
    u32  m_flags394;      // +0x394
    u8   pad398[0x298];
    char m_szScriptName[260]; // +0x630

    __forceinline bool IsFlag40Set() const {
        return ((m_flags394 >> 6) & 1) != 0;
    }
};

struct EntList {
    u8            pad0[0x200028];
    u8            m_cs[0x28];           // +0x200028 (142133F78)
    C_BaseEntity* m_ents[0x10000];      // +0x200050 (142133FA0)
    s64           m_count;              // +0x280050 (1421B3FA0)
};

static_assert(offsetof(C_BaseEntity, m_szScriptName) == 0x630, "Script name offset");
static_assert(offsetof(EntList, m_ents) == 0x200050, "Client entity list offset");

extern "C" {
    void Warning_1408DDB70(const char* fmt, ...);

    __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

    extern EntList       g_Global_141F33F50;
}

static __forceinline bool StrEq260(const char* a, const char* b) {
    s64 n = 0x104;
    while (n > 0) {
        u8 c = *a;
        --n;
        if (c != (u8)*b)
            return false;
        if (c == 0)
            break;
        ++a;
        ++b;
    }
    return true;
}

static __forceinline bool Matches(const char* a, const char* b) {
    // Track both strings with one cursor. Unsigned subtraction allows either address order.
    const uintptr_t delta = reinterpret_cast<uintptr_t>(a) - reinterpret_cast<uintptr_t>(b);
    s64 n = 0x104;
    auto current = reinterpret_cast<uintptr_t>(b);
    while (n > 0) {
        u8 c = static_cast<u8>(*reinterpret_cast<const char*>(current + delta));
        --n;
        if (c != (u8)*reinterpret_cast<const char*>(current))
            return false;
        if (c == 0)
            break;
        ++current;
    }
    return true;
}

template<bool checkDuplicates>
static __forceinline C_BaseEntity* FindNextByScriptName(EntList* list, const char* name, int* pIdx) {
    EnterCriticalSection(list->m_cs);
    s64 count = list->m_count;
    int idx = *pIdx;
    while ((s64)idx < count) {
        C_BaseEntity* ent = list->m_ents[idx];
        if (checkDuplicates ? Matches(name, ent->m_szScriptName) : StrEq260(name, ent->m_szScriptName)) {
            LeaveCriticalSection(list->m_cs);
            *pIdx = idx;
            return ent;
        }
        ++idx;
    }
    LeaveCriticalSection(list->m_cs);
    *pIdx = idx;
    return 0;
}

} // namespace ClientScriptNames

using namespace ClientScriptNames;

// Return the first eligible entity and warn if its script name is ambiguous.
// @decomp va=0x1407733c0 symbol=GetEntByScriptName_1407733C0 status=cleaned name=GetEntByScriptName subsys=client_entities
extern "C" DECOMP_NOINLINE C_BaseEntity* GetEntByScriptName_1407733C0(const char* scriptName)
{
    if (!scriptName || !*scriptName) {
        Warning_1408DDB70("GetEntByScriptName: Empty or null string given.\n");
        return 0;
    }

    int idx = 0;
    C_BaseEntity* first = FindNextByScriptName<false>(&g_Global_141F33F50, scriptName, &idx);
    while (first && first->IsFlag40Set()) {
        ++idx;
        first = FindNextByScriptName<false>(&g_Global_141F33F50, scriptName, &idx);
    }

    if (first) {
        ++idx;
        C_BaseEntity* second = FindNextByScriptName<true>(&g_Global_141F33F50, scriptName, &idx);
        while (second) {
            if (!second->IsFlag40Set()) {
                Warning_1408DDB70(
                    "GetEntByScriptName(): Multiple entities with the same script_name '%s' found (first found entity index = %d, second found entity index = %d\n",
                    scriptName, first->m_nEntIndex, second->m_nEntIndex);
                break;
            }
            ++idx;
            second = FindNextByScriptName<true>(&g_Global_141F33F50, scriptName, &idx);
        }
    } else {
        Warning_1408DDB70("GetEntByScriptName(): No entity with the script_name '%s' found\n", scriptName);
    }

    return first;
}
