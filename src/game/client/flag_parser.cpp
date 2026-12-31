#include "tier0/index_bits.h"
#include "tier0/platform.h"
#include <cstring>
#include <cstdint>
#include <cstddef>

namespace {
struct FlagEntry {
    uint64 links;
    const void* key;
};
struct FlagTree {
    uint64 tag;
    FlagEntry* storage;
    uint16 capacity;
    byte pad12[0x14];
    uint16 highestIndex;
};
static_assert(offsetof(FlagTree, highestIndex) == 0x26, "Flag tree index offset");
extern "C" FlagTree g_FlagTree_1647CCF48;
extern "C" const char* g_FlagNames_14131A3A0[8];
extern "C" const void* g_FlagKeys_1685A00A0[];
extern "C" int g_FlagKeyCount_16859D65C;
extern "C" uint16 RBTree_FindItem_140480FF0(FlagTree*, const char* const*);
extern "C" const uint16* RBTree_Links_140481d30(FlagTree*, uint16);
extern "C" void Error_140464C60(const char*, ...);

static FORCEINLINE unsigned FindNamedFlag(const char* token) {
    int ordinal = 0;
    for (const char* const* name = g_FlagNames_14131A3A0;
         reinterpret_cast<intptr_t>(name) < reinterpret_cast<intptr_t>(g_FlagNames_14131A3A0 + 8);
         ++name) {
        if (std::strcmp(*name, token) == 0)
            return 1u << ordinal;
        ++ordinal;
    }
    return 0;
}

static FORCEINLINE __int64 FindTreeFlag(const char* token) {
    uint16 index = RBTree_FindItem_140480FF0(&g_FlagTree_1647CCF48, &token);
    if (index >= g_FlagTree_1647CCF48.capacity || index > g_FlagTree_1647CCF48.highestIndex ||
        *RBTree_Links_140481d30(&g_FlagTree_1647CCF48, index) == index)
        return 0;
    const void* key = g_FlagTree_1647CCF48.storage[index].key;
    if (!key)
        return 0;
    const int count = g_FlagKeyCount_16859D65C;
    int i = 0;
    if (count > 0) {
        const void* const* current = g_FlagKeys_1685A00A0;
        do {
            if (*current == key)
                return 1u << i;
            ++i;
            ++current;
        } while (i < count);
    }
    return 0;
}
}

// @decomp va=0x1408dfbf0 symbol=GetFlagsFromString_Internal status=matched name=sub_1408dfbf0 subsys=client_entities
extern "C" unsigned GetFlagsFromString_Internal(uint16 type, const char* text, const char* context, const char* field) {
    char buffer[512];
    std::strncpy(buffer, text, sizeof(buffer));
    buffer[sizeof(buffer) - 1] = 0;
    const char* separators = " |";
    char* token = std::strtok(buffer, separators);
    unsigned flags = 0;
    if (token) {
        const uint16 kind = type;
        do {
            unsigned flag;
            switch (kind) {
            case 0x92:
                flag = IndexOps::ThroughCarry(FindNamedFlag(token));
                break;
            case 0x90:
                flag = FindTreeFlag(token);
                break;
            default:
                flag = 0;
                break;
            }
            if (!flag) {
                Error_140464C60("%s - Invalid flag name '%s' parsed from \"%s\" for '%s:%s'.\n",
                                "GetFlagsFromString_Internal", token, text, context, field);
            }
            flags |= flag;
            token = std::strtok(nullptr, separators);
        } while (token);
    }
    return flags;
}
