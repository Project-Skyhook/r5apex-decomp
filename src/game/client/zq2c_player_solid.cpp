#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace PlayerPhysics
{
struct Solid
{
    byte data[0x618];
    union
    {
        byte properties[64];
        struct
        {
            byte pad0[0x20];
            const char* name;
            void* player;
            byte flags[8];
            bool collisions;
            byte pad[7];
        };
    };
};
struct Parser
{
    struct Methods
    {
        void* first;
        const char* (*GetCurrentBlockName)(Parser*);
        bool (*Finished)(Parser*);
        void (*ParseSolid)(Parser*, Solid*, void*);
        void* pad[4];
        void (*SkipBlock)(Parser*);
    }* methods;
};
struct Collision
{
    struct Methods
    {
        void* pad[15];
        Parser* (*CreateParser)(Collision*, const char*);
        void* reserved;
        void (*DestroyParser)(Collision*, Parser*);
    }* methods;
};
extern "C" const __m128 g_Defaults_14131B0C0[4];
extern "C" Collision* g_Collision_14171F270;
extern "C" byte g_Handler_14238CDC8[];
extern "C" void AssignSolid_140852DA0(Solid*, const Solid*);
extern "C" const char* GetName_1407DBD40(void*);

extern "C" void* SetMemory_14119FFD0(void*, int, size_t);
static FORCEINLINE void Initialize(Solid* params)
{
    SetMemory_14119FFD0(params, 0, sizeof(Solid));
    auto* data = reinterpret_cast<float*>(reinterpret_cast<byte*>(params) + 0x618);
    _mm_storeu_ps(data, g_Defaults_14131B0C0[0]);
    _mm_storeu_ps(data + 4, g_Defaults_14131B0C0[1]);
    _mm_storeu_ps(data + 8, g_Defaults_14131B0C0[2]);
    _mm_storeu_ps(data + 12, g_Defaults_14131B0C0[3]);
}

static FORCEINLINE int Compare(const char* left, const char* right)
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
static FORCEINLINE Collision* InitializeInput(Solid* solid)
{
    SetMemory_14119FFD0(solid, 0, sizeof(Solid));
    auto* data = reinterpret_cast<byte*>(solid) + 0x618;
    __m128 row0 = g_Defaults_14131B0C0[0];
    __m128 row1 = g_Defaults_14131B0C0[1];
    Collision* reader = g_Collision_14171F270;
    memcpy(data + 0, &row0, 16);
    __m128 row2 = g_Defaults_14131B0C0[2];
    _mm_storeu_ps(reinterpret_cast<float*>(data + 16), row1);
    __m128 row3 = g_Defaults_14131B0C0[3];
    _mm_storeu_ps(reinterpret_cast<float*>(data + 32), row2);
    memcpy(data + 48, &row3, 16);
    return reader;
}
// @decomp va=0x140852b80 symbol=ParsePlayerSolid_140852B80 status=cleaned name=ParsePlayerSolid subsys=client_entities
extern "C" DECOMP_NOINLINE bool ParsePlayerSolid_140852B80(Solid* solid, void* player, const char* keyValues)
{
    bool found = false;
    Collision* reader = InitializeInput(solid);
    Parser* parser = reader->methods->CreateParser(reader, keyValues);
    while (!parser->methods->Finished(parser))
    {
        solid = reinterpret_cast<decltype(solid)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(solid))));
        const char* block = parser->methods->GetCurrentBlockName(parser);
        const char* key = "solid";
        _ReadWriteBarrier();
        int cmp = Compare(block, key);
        auto* methods = parser->methods;
        if (cmp)
            methods->SkipBlock(parser);
        else
        {
            Solid parsed;
            Initialize(&parsed);
            methods->ParseSolid(parser, &parsed, g_Handler_14238CDC8);
            found = true;
            AssignSolid_140852DA0(solid, &parsed);
            break;
        }
    }
    g_Collision_14171F270->methods->DestroyParser(g_Collision_14171F270, parser);
    solid->collisions = true;
    solid->player = player;
    solid->name = GetName_1407DBD40(player);
    return found;
}
}
