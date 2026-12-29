#include "tier1/utl_buffer_purge.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Text { const char* data; s64 capacity, grow, size; };
struct Vector3 { float x, y, z; };
struct Marker
{
    Text text;
    Vector3 position;
    float scale;
    float color[4];
    bool active;
};
struct Item { Text name; Marker marker; };
struct Node { u16 left, right, parent, flags; Item item; };
struct Tree
{
    bool (*less)(const Item*, const Item*);
    Node* nodes;
    byte pad[16];
    u16 root, count;
};
extern "C" Tree base_142336AB0, second_142337370, third_142336AE0;
extern "C" int Mode_1409A3900();
extern "C" void Assign_14047FA30(Text*, const char*, u64);
extern "C" u16 Find_1409B0290(Tree*, const Text*);
extern "C" void Play_1409A40A0(Marker*, bool);
static FORCEINLINE void Clear(Text& text)
{
    using namespace BufferCleanup;
    if (text.grow >= 0 && text.data)
    {
        auto data = text.data;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->Free(const_cast<char*>(data));
    }
}
static FORCEINLINE void Init(Text& out, const char* name)
{
    out.data = nullptr;
    out.capacity = 0;
    out.grow = 0;
    out.size = 0;
    Assign_14047FA30(&out, name, name ? strlen(name) + 1 : 0);
}
}

// @decomp va=0x1409A68F0 symbol=Hud_PlayMarker_1409A68F0 status=cleaned name=HudScript::PlayMarker subsys=hud_and_rui
extern "C" void Hud_PlayMarker_1409A68F0(const char* name, const Vector3* position, bool flag)
{
    u64 nameAddress;
    _addcarry_u64(0, 0, u64(name), &nameAddress);
    name = reinterpret_cast<const char*>(nameAddress);
    Tree* tree;
    switch (Mode_1409A3900())
    {
    case 2: tree = &second_142337370; break;
    case 3: tree = &third_142336AE0; break;
    case 1: tree = &base_142336AB0; break;
    default: tree = &base_142336AB0; break;
    }
    Text key;
    Init(key, name);
    tree = reinterpret_cast<Tree*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(tree))));
    u16 index = Find_1409B0290(tree, &key);
    if (index == 0xffff)
    {
        Clear(key);
        return;
    }
    auto source = &tree->nodes[index].item.marker;
    Clear(key);
    if (source)
    {
        alignas(16) Marker temp;
        temp.text.data = nullptr;
        temp.text.capacity = 0;
        temp.text.grow = 0;
        temp.text.size = 0;
        const char* text = !source->text.size ? "" : source->text.data;
        Assign_14047FA30(&temp.text, text, text ? strlen(text) + 1 : 0);
        temp.position = source->position;
        memcpy(&temp.scale, &source->scale, 16);
        temp.active = false;
        temp.position.x = _mm_cvtss_f32(_mm_set_ss(position->x));
        temp.color[3] = source->color[3];
        temp.position.z = position->z;
        temp.position.y = position->y;
        Play_1409A40A0(&temp, flag);
        Clear(temp.text);
    }
}

