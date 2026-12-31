#pragma once

#include "tier0/index_bits.h"
#include "tier0/platform.h"
#include <cstring>
#include <cstdint>
#include <cstddef>

namespace FlagParser {
struct FlagEntry {
    uint64 links;
    const char* key;
};
struct FlagTree {
    uint64 tag;
    FlagEntry* storage;
    uint16 capacity;
    byte pad12[0x14];
    uint16 highestIndex;
};
static_assert(offsetof(FlagTree, highestIndex) == 0x26, "Flag tree index offset");
extern "C" uint16 RBTree_FindItem_140480FF0(FlagTree*, const char* const*);
extern "C" const uint16* RBTree_Links_140481d30(FlagTree*, uint16);
extern "C" void Error_140464C60(const char*, ...);

static FORCEINLINE unsigned FindNamedFlag(const char* token, const char* const* names) {
    int ordinal = 0;
    for (const char* const* name = names;
         reinterpret_cast<intptr_t>(name) < reinterpret_cast<intptr_t>(names + 8);
         ++name) {
        if (std::strcmp(*name, token) == 0)
            return 1u << ordinal;
        ++ordinal;
    }
    return 0;
}

template<bool RequireText>
static FORCEINLINE __int64 FindTreeFlag(const char* token, FlagTree& tree, const char* const* keys, const int& keyCount) {
    uint16 index = RBTree_FindItem_140480FF0(&tree, &token);
    if (index >= tree.capacity || index > tree.highestIndex ||
        *RBTree_Links_140481d30(&tree, index) == index)
        return 0;
    const char* key = tree.storage[index].key;
    if (!key || (RequireText && !*key))
        return 0;
    const int count = keyCount;
    int i = 0;
    if (count > 0) {
        const char* const* current = keys;
        do {
            if (*current == key)
                return 1u << i;
            ++i;
            ++current;
        } while (i < count);
    }
    return 0;
}

template<bool RequireText>
static FORCEINLINE unsigned Parse(uint16 type, const char* text, const char* context, const char* field,
                                 FlagTree& tree, const char* const* names, const char* const* keys, const int& keyCount) {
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
                flag = IndexOps::ThroughCarry(FindNamedFlag(token, names));
                break;
            case 0x90:
                flag = FindTreeFlag<RequireText>(token, tree, keys, keyCount);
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
}
