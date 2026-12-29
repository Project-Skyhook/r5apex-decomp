// Server CEnvLaser helper: laser key value.
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>


namespace
{
struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0x68 - 0x5a];
    const char* model;
    byte reserved[0xb18 - 0x70];
    byte friendly[3];
    byte pad2[0xb84 - 0xb1b];
    float width;
    byte pad3[12];
    float noise;
    float unused;
    float scroll;
};
extern "C" byte g_StringPool_1657893A8[];
extern "C" const char* Intern_14047BDA0(void*, const char*);

struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x10]; float time; byte gap[0x64]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
static FORCEINLINE void Changed(Entity* self)
{
    if (self->index != -1)
        _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
}

template<class T>
static FORCEINLINE void Assign(Entity* self, T& field, const T& value)
{
    if (field != value)
    {
        Changed(self);
        field = value;
    }
}
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" int ToInt_1411ADD80(const char*);

static DECOMP_NOINLINE void StringToInt4_14047D7F0(int* values, int, const char* input)
{
    char text[128];
    CopyText_1411BD6D0(text, input, sizeof(text));
    text[127] = 0;
    char* cursor = text;
    char* start = text;
    ptrdiff_t i;
    for (i = 0; i < 4; ++i)
    {
        values[i] = ToInt_1411ADD80(start);
        while (*cursor && *cursor != ' ')
            ++cursor;
        if (!*cursor)
            break;
        start = ++cursor;
    }
    for (++i; i < 4; ++i)
        values[i] = 0;
}
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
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


extern "C" double ToDouble_1411B2F0C(const char*);
extern "C" bool BaseKeyValue_140B5B2E0(Entity*, const char*, const char*);
}


// @decomp va=0x140d43870 symbol=LaserKeyValue_140D43870 status=cleaned name=CEnvLaser::KeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool LaserKeyValue_140D43870(Entity* self, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "width"))
    {
        float width = float(ToDouble_1411B2F0C(value));
        Assign(self, self->width, width > 102.3f ? 102.3f : width);
    }
    else if (!Compare_140466D30(key, "NoiseAmplitude"))
        Assign(self, self->noise, float(ToInt_1411ADD80(value)));
    else if (!Compare_140466D30(key, "TextureScroll"))
        Assign(self, self->scroll, float(ToInt_1411ADD80(value)));
    else if (!Compare_140466D30(key, "texture"))
    {
        const char* name = value && *value ? Intern_14047BDA0(g_StringPool_1657893A8, value) : nullptr;
        self->model = name && *name ? name : nullptr;
    }
    else if (!Compare_140466D30(key, "rendercolorFriendly"))
    {
        int rgba[4];
        StringToInt4_14047D7F0(rgba, 4, value);
        Assign(self, self->friendly[0], reinterpret_cast<const byte&>(rgba[0]));
        Assign(self, self->friendly[1], reinterpret_cast<const byte&>(rgba[1]));
        Assign(self, self->friendly[2], reinterpret_cast<const byte&>(rgba[2]));
        return true;
    }
    else
        return BaseKeyValue_140B5B2E0(self, key, value);
    return true;
}
