#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Entity
{
    byte pad[0x68];
    const char* name;
};
struct Model;
struct Rules;
struct Parser;
struct Parameters
{
    byte pad[0x60c];
    int index;
    byte pad610[8];
    byte properties[0x20];
    const char* name;
    Entity* entity;
    byte pad648[8];
    bool enabled;
    byte pad651[7];
};
struct Reader
{
    struct Methods
    {
        void* reserved[15];
        Parser* (*Open)(Reader*, Model*);
        void* reserved80;
        void (*Close)(Reader*, Parser*);
    }* methods;
};
struct Parser
{
    struct Methods
    {
        void* reserved;
        const char* (*ReadName)(Parser*);
        bool (*End)(Parser*);
        void (*Read)(Parser*, Parameters*, Rules*);
        void* pad20[4];
        void (*Skip)(Parser*);
    }* methods;
};

extern "C" Reader* g_PhysicsReader_14171F270;
extern "C" Rules g_PhysicsRules_14238CDC8;
extern "C" const __m128 g_DefaultPhysics_14131B0C0[4];
extern "C" const char g_EmptyName_141324120[];
extern "C" void* SetMemory_14119FFD0(void*, int, size_t);
extern "C" void CopyPhysicsParameters_140852DA0(Parameters*, const Parameters*);

static FORCEINLINE void Init(Parameters* params)
{
    SetMemory_14119FFD0(params, 0, sizeof(Parameters));
    auto* data = reinterpret_cast<float*>(reinterpret_cast<byte*>(params) + 0x618);
    _mm_storeu_ps(data, g_DefaultPhysics_14131B0C0[0]);
    _mm_storeu_ps(data + 4, g_DefaultPhysics_14131B0C0[1]);
    _mm_storeu_ps(data + 8, g_DefaultPhysics_14131B0C0[2]);
    _mm_storeu_ps(data + 12, g_DefaultPhysics_14131B0C0[3]);
}

static FORCEINLINE int CompareName(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}

// @decomp va=0x140bd5e70 symbol=LoadParameters_140BD5E70 status=cleaned name=LoadParameters subsys=particles
extern "C" DECOMP_NOINLINE bool LoadParameters_140BD5E70(Parameters* params, Entity* entity, Model* model, int index)
{
    bool loaded = false;
    SetMemory_14119FFD0(params, 0, sizeof(Parameters));
    auto* data = reinterpret_cast<byte*>(params) + 0x618;
    __m128 row0 = g_DefaultPhysics_14131B0C0[0];
    __m128 row1 = g_DefaultPhysics_14131B0C0[1];
    Reader* reader = g_PhysicsReader_14171F270;
    memcpy(data + 0, &row0, 16);
    __m128 row2 = g_DefaultPhysics_14131B0C0[2];
    _mm_storeu_ps(reinterpret_cast<float*>(data + 16), row1);
    __m128 row3 = g_DefaultPhysics_14131B0C0[3];
    _mm_storeu_ps(reinterpret_cast<float*>(data + 32), row2);
    memcpy(data + 48, &row3, 16);
    Parser* parser = reader->methods->Open(reader, model);
    while (!parser->methods->End(parser))
    {
        const char* name = parser->methods->ReadName(parser);
        const int compared = CompareName(name, "solid");
        auto* methods = parser->methods;
        if (!compared)
        {
            Parameters local;
            Init(&local);
            methods->Read(parser, &local, &g_PhysicsRules_14238CDC8);
            if (index < 0 || local.index == index)
            {
                loaded = true;
                CopyPhysicsParameters_140852DA0(params, &local);
                break;
            }
        }
        else
            methods->Skip(parser);
    }
    g_PhysicsReader_14171F270->methods->Close(g_PhysicsReader_14171F270, parser);
    params->enabled = true;
    params->entity = entity;
    params->name = entity->name ? entity->name : g_EmptyName_141324120;
    return loaded;
}
