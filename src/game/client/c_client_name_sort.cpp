// @decomp-ltcg
#include "tier1/stricmp.h"

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

// @decomp va=0x1409037f0 symbol=SortClientNames_1409037F0 status=cleaned name=SortClientNames subsys=client_entities
extern "C" DECOMP_NOINLINE void SortClientNames_1409037F0(const char** a, const char** b, const char** c)
{
    if (Compare_140466D30(*b, *a) < 0)
    {
        const char* temp = *b;
        *b = *a;
        *a = temp;
    }
    if (Compare_140466D30(*c, *b) < 0)
    {
        const char* temp = *c;
        *c = *b;
        *b = temp;
        if (Compare_140466D30(*b, *a) < 0)
        {
            temp = *b;
            *b = *a;
            *a = temp;
        }
    }
}

// @decomp va=0x1408e4940 symbol=ParseClientBoolean_1408E4940 status=cleaned name=ParseClientBoolean subsys=client_entities
extern "C" DECOMP_NOINLINE bool ParseClientBoolean_1408E4940(const char* text, bool* out)
{
    if (*text == '1' && !text[1])
    {
        *out = true;
        return true;
    }
    if (*text == '0' && !text[1])
    {
        *out = false;
        return true;
    }
    if (!Compare_140466D30(text, "true"))
    {
        *out = true;
        return true;
    }
    if (!Compare_140466D30(text, "false"))
    {
        *out = false;
        return true;
    }
    return false;
}

namespace
{
struct NameRecord { const char* name; u64 data[2]; };

FORCEINLINE void Swap(NameRecord* left, NameRecord* right)
{
    NameRecord temp = *left;
    *left = *right;
    *right = temp;
}
}

// @decomp va=0x140714480 symbol=SortNameRecords_140714480 status=cleaned name=SortNameRecords subsys=client_entities
extern "C" DECOMP_NOINLINE void SortNameRecords_140714480(NameRecord* a, NameRecord* b, NameRecord* c)
{
    if (Compare_140466D30(b->name, a->name) < 0)
        Swap(b, a);
    if (Compare_140466D30(c->name, b->name) < 0)
    {
        Swap(c, b);
        if (Compare_140466D30(b->name, a->name) < 0)
            Swap(b, a);
    }
}

// @decomp va=0x140903010 symbol=PopClientNameHeap_140903010 status=cleaned name=PopClientNameHeap subsys=client_entities
extern "C" DECOMP_NOINLINE void PopClientNameHeap_140903010(const char** first, s64 hole, s64 count, const char*& value)
{
    const s64 top = hole;
    s64 child = hole;
    const s64 last = (count - 1) >> 1;
    while (child < last)
    {
        child = child * 2 + 2;
        if (Compare_140466D30(first[child], first[child - 1]) < 0)
            --child;
        first[hole] = first[child];
        hole = child;
    }
    if (child == last && count % 2 == 0)
    {
        first[hole] = first[count - 1];
        hole = count - 1;
    }
    for (s64 parent = (hole - 1) >> 1; top < hole && Compare_140466D30(first[parent], value) < 0; parent = (hole - 1) >> 1)
    {
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = value;
}

// @decomp va=0x140712b80 symbol=PopNameRecordHeap_140712B80 status=cleaned name=PopNameRecordHeap subsys=client_entities
extern "C" DECOMP_NOINLINE void PopNameRecordHeap_140712B80(NameRecord* first, s64 hole, s64 count, NameRecord& value)
{
    const s64 top = hole;
    s64 child = hole;
    const s64 last = (count - 1) >> 1;
    while (child < last)
    {
        child = child * 2 + 2;
        if (Compare_140466D30(first[child].name, first[child - 1].name) < 0)
            --child;
        first[hole] = first[child];
        hole = child;
    }
    if (child == last && count % 2 == 0)
    {
        first[hole] = first[count - 1];
        hole = count - 1;
    }
    for (s64 parent = (hole - 1) >> 1; top < hole && Compare_140466D30(first[parent].name, value.name) < 0; parent = (hole - 1) >> 1)
    {
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = value;
}

namespace
{
struct Set;
struct SetMethods
{
    void* pad;
    void (*Enable)(Set*, int, int);
    void (*Disable)(Set*, int, int);
};
struct Set { SetMethods* methods; };
struct Physics;
struct PhysicsMethods
{
    void* pad[10];
    Set* (*Create)(Physics*, int, int);
    Set* (*Find)(Physics*, int);
};
struct Physics { PhysicsMethods* methods; };
struct Rules { int enabled; Set* set; };
struct Parser;
struct ParserMethods
{
    void* pad;
    const char* (*Block)(Parser*);
    bool (*Finished)(Parser*);
    void* pad2[5];
    void (*Skip)(Parser*);
    void (*ReadRules)(Parser*, Rules*, void*);
};
struct Parser { ParserMethods* methods; };
struct Collision;
struct CollisionMethods
{
    void* pad[15];
    Parser* (*Parse)(Collision*, const u16*);
    void* pad2;
    void (*Destroy)(Collision*, Parser*);
};
struct Collision { CollisionMethods* methods; };
struct Bone { byte pad[0x24]; int parent; };
struct Skeleton { int count; Bone bones[]; };
extern "C" Physics* g_Physics_14D4D96E8;
extern "C" Collision* g_Collision_14171F270;
}

// @decomp va=0x14090b030 symbol=BuildCollisionRules_14090B030 status=cleaned name=BuildCollisionRules subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildCollisionRules_14090B030(Skeleton* skeleton, const u16* data, int id)
{
    if (!data || g_Physics_14D4D96E8->methods->Find(g_Physics_14D4D96E8, id))
        return;
    Set* set = g_Physics_14D4D96E8->methods->Create(g_Physics_14D4D96E8, id, *data & 0x7fff);
    if (!set)
        return;
    bool loaded = false;
    Parser* parser = g_Collision_14171F270->methods->Parse(g_Collision_14171F270, data);
    while (!parser->methods->Finished(parser))
    {
        const char* block = parser->methods->Block(parser);
        ParserMethods* methods = parser->methods;
        if (!Compare_140466D30(block, "collisionrules"))
        {
            Rules rules;
            rules.set = set;
            rules.enabled = 1;
            methods->ReadRules(parser, &rules, nullptr);
            loaded = true;
        }
        else
            methods->Skip(parser);
    }
    g_Collision_14171F270->methods->Destroy(g_Collision_14171F270, parser);
    if (!loaded)
    {
        for (int i = 0; i < skeleton->count; ++i)
            for (int j = i + 1; j < skeleton->count; ++j)
                set->methods->Enable(set, i, j);
        for (int i = 0; i < skeleton->count; ++i)
            if (skeleton->bones[i].parent >= 0)
                set->methods->Disable(set, i, skeleton->bones[i].parent);
    }
}
