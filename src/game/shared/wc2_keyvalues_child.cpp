// Source Engine game/shared: AppendKeyValuesChild implementation.
#include "tier0/platform.h"

namespace
{
struct KeyNode;
struct KeyRegistry
{
    struct Methods
    {
        void* reserved;
        KeyNode* (*Allocate)(KeyRegistry*, size_t);
        byte pad_10[0x40];
        s32 (*GetSymbol)(KeyRegistry*, s32*, const char*, bool);
    }* methods;
};

struct KeyNode
{
    u32 symbol : 24;
    u32 nameLow : 8;
    void* string;
    void* wideString;
    void* value;
    byte reserved[8];
    union
    {
        u32 flags;
        struct { byte type; byte options; u16 nameHigh; };
    };
    KeyNode* peer;
    KeyNode* child;
    KeyNode* chain;
    void* data;

    static FORCEINLINE KeyNode* GetPeer(KeyNode* node)
    {
        return node ? node->peer : nullptr;
    }
};
static_assert(sizeof(KeyNode) == 0x50, "KeyValues node size");
}

extern "C" KeyRegistry g_KeyValues_141F105C0;

// @decomp va=0x140a6d300 symbol=AppendKeyValuesChild_140A6D300 status=cleaned name=AppendKeyValuesChild subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AppendKeyValuesChild_140A6D300(KeyNode* parent, const char* name)
{
    KeyRegistry& registry = g_KeyValues_141F105C0;
    KeyNode* child = registry.methods->Allocate(&registry, sizeof(KeyNode));
    if (child)
    {
        child->symbol = 0;
        child->nameLow = 0;
        child->flags = 0;
        child->child = nullptr;
        child->peer = nullptr;
        child->chain = nullptr;
        child->string = nullptr;
        child->wideString = nullptr;
        child->value = nullptr;

        s32 id = -1;
        const s32 exact = registry.methods->GetSymbol(&registry, &id, name, true);
        child->symbol = id;
        child->nameLow = exact;
        child->nameHigh = exact >> 8;

        KeyNode* tail = parent->child;
        if (!tail)
        {
            parent->child = child;
            return;
        }
        while (KeyNode* next = KeyNode::GetPeer(tail))
            tail = next;
        tail->peer = child;
    }
}
