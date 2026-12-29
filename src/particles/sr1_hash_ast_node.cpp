// Recursive AST node hash routine.
#include "tier0/platform.h"

struct HashNode
{
    s32 kind;       // 0x00
    u32 pad04;      // 0x04
    union
    {
        struct
        {
            u32 value;  // 0x08
            s32 child;  // 0x0C
        };
        const u8* blob; // 0x08
    };
}; // 16 bytes

// @decomp va=0x140b2d320 symbol=HashAstNode status=cleaned name=sub_140b2d320 subsys=particles
extern "C" DECOMP_NOINLINE u32 HashAstNode(const HashNode* node)
{
    switch (node->kind)
    {
    case 0:
        return (static_cast<u32>(-1640531527) * (node->value + 1u)) / 0xF499u;
    case 1:
        return (HashAstNode(&node[node->child]) << 1) ^ node->value;
    case 2:
        return *reinterpret_cast<const u32*>(node->blob + 144);
    case 3:
        return (2u * HashAstNode(&node[static_cast<s32>(node->value)])) ^ 0x131u;
    case 4:
        return (2u * HashAstNode(&node[static_cast<s32>(node->value)])) ^ 0x2DDu;
    case 5:
    {
        const u8* blob = node->blob;
        u32 hash = HashAstNode(&node[*reinterpret_cast<const s16*>(blob + 4)]);
        blob = node->blob;
        u8 count = blob[0];
        for (int i = 0; i < count; ++i)
        {
            const s16* arr = reinterpret_cast<const s16*>(blob + 6);
            u32 childHash = HashAstNode(&node[arr[i]]);
            hash = (hash << 1) ^ (hash >> 17) ^ childHash;
            blob = node->blob;
            count = blob[0];
        }
        u32 b1 = blob[1] << 3;
        return (b1 ^ 0x55CE9Du) ^ (blob[2] ? 0x80u : 0u) ^ (hash << 1) ^ count;
    }
    case 6:
        return 2u * (HashAstNode(&node[node->child]) ^ 0x5D53Cu);
    case 7:
    {
        return (static_cast<u32>((HashAstNode(&node[node->child]) ^ 0x18B801u) << 1) ^ HashAstNode(&node[static_cast<s32>(node->value)])) << 1;
    }
    case 8:
        return *reinterpret_cast<const u32*>(node->blob + 4);
    default:
        return 0;
    }
}
