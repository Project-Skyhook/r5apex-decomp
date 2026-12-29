// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>

// --- Merged from zqwc_vector_node.cpp ---
namespace src_m0 {
// Weapons and combat: allocates and initializes a vector tree node, growing pool storage when empty.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

extern "C" void* ResizeStorage_140461330(void*, size_t);
extern "C" const void* g_Vector2DTable_141491C58[];

struct VectorBuffer
{
    const void** table;
    void* memory;
    s64 capacity;
    s64 growth;
    s32 size;

    FORCEINLINE void Initialize()
    {
        memory = nullptr;
        capacity = 0;
        growth = 0;
        size = 0;
        table = g_Vector2DTable_141491C58;
    }
};

struct Node
{
    u16 left, right, parent, color;
    u64 data[4];
    VectorBuffer buffers[4];

};
struct Tree
{
    u64 reserved;
    Node* memory;
    s64 capacity;
    s64 growSize;
    u16 root, size, firstFree, lastAllocated;
    Node* nodes;

    FORCEINLINE void Grow()
    {
        s64 grow = growSize;
        if (grow < 0)
            return;
        s64 requested = capacity + 1;
        s64 count = capacity;
        if (grow)
        {
            s64 current = requested - 1;
            count = current - current % grow + grow;
        }
        else
        {
            if (!count)
                count = 1;
            while (count < requested)
                count *= 2;
        }
        if (u16(count) < requested)
        {
            if (u16(count) == 0 && requested <= 0xffff)
                --count;
            else
            {
                if (u16(requested) != requested)
                    return;
                while (u16(count) < requested)
                    count = (count + requested) / 2;
            }
        }
        Node* old = memory;
        size_t bytes = count * sizeof(Node);
        capacity = count;
        if (old)
            memory = static_cast<Node*>(ResizeStorage_140461330(old, bytes));
        else
        {
            Allocator* allocator = g_MemAlloc_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                g_MemAlloc_14D40B538 = allocator;
            }
            s64 address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(allocator)));
            auto* dispatch = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(address)));
            memory = static_cast<Node*>(dispatch->methods->Allocate(allocator, bytes));
        }
    }

    struct Iterator
    {
        u16 index;
        FORCEINLINE Iterator(u16 value) : index(value) {}
    };
    FORCEINLINE bool IsValid(const Iterator& it) const
    {
        return it.index < u16(capacity);
    }
    FORCEINLINE Iterator After(const Iterator& it) const
    {
        u16 index = it.index;
        ++index;
        return IsValid(index) ? Iterator(index) : Iterator(0xffff);
    }
    FORCEINLINE Iterator First() const
    {
        return IsValid(0) ? Iterator(0) : Iterator(0xffff);
    }
    FORCEINLINE Iterator NextIndex() const
    {
        return IsValid(lastAllocated) ? After(lastAllocated) : First();
    }
};
}

// @decomp va=0x1409c4fa0 symbol=AllocateVectorNode_1409C4FA0 status=cleaned name=AllocateVectorNode subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u16 AllocateVectorNode_1409C4FA0(Tree* tree)
{
    u16 index;
    if (tree->firstFree == 0xffffu)
    {
        Tree::Iterator next = tree->NextIndex();
        if (!tree->IsValid(next))
        {
            tree->Grow();
            next = tree->NextIndex();
        }
        tree->lastAllocated = next.index;
        index = tree->lastAllocated;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    _ReadWriteBarrier();
    const size_t offset = size_t(index) * sizeof(Node);
    byte* storage = reinterpret_cast<byte*>(tree->memory);
    Node& node = tree->memory[index];
    *reinterpret_cast<u64*>(storage + offset + 8) = 0;
    node.data[1] = 0;
    node.data[2] = 0;
    node.data[3] = 0;
    node.buffers[0].Initialize();
    node.buffers[1].Initialize();
    node.buffers[2].Initialize();
    node.buffers[3].Initialize();
    tree->nodes = tree->memory;
    return index;
}
} // namespace src_m0

// --- Merged from zqwc_vertices.cpp ---
namespace src_m1 {
// Weapons and combat: client and server implementations for vertex key value.

namespace CombatVertices
{
struct Vector { float components[3]; };
struct Vertices
{
    Vector* data;
    s64 capacity, grow;
    int count;
};

struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" double ParseFloat_1411B2F0C(const char*);
extern "C" int IsSpace_1411BB02C(int);
extern "C" void Grow_140223740(Vertices*, int);
extern "C" bool ClientKeyValue_1407D59C0(byte*, const char*, const char*);
extern "C" bool ServerKeyValue_140B5B2E0(byte*, const char*, const char*);

static FORCEINLINE bool IsVertices(const char* key)
{
    return strcmp(key, "verts") == 0;
}

static FORCEINLINE bool ReadVertices(Vertices& vertices, const char* value)
{
    vertices.count = 0;
    if (vertices.grow >= 0)
    {
        if (vertices.data)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            Vector* data = vertices.data;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                data = vertices.data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->Free(data);
            vertices.data = nullptr;
        }
        vertices.capacity = 0;
    }
    Vector point;
    int axis = 0;
    while (*value)
    {
        point.components[axis] = float(ParseFloat_1411B2F0C(value));
        if (axis == 2)
        {
            int index = vertices.count;
            Grow_140223740(&vertices, 1);
            vertices.data[index] = point;
        }
        axis = (axis + 1) % 3;
        while (*value && !IsSpace_1411BB02C(*value))
            ++value;
        while (*value && IsSpace_1411BB02C(*value))
            ++value;
    }
    return true;
}
}
using namespace CombatVertices;

// @decomp va=0x1409ced70 symbol=ClientVertexKeyValue_1409CED70 status=cleaned name=ClientVertexKeyValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientVertexKeyValue_1409CED70(byte* self, const char* key, const char* value)
{
    if (IsVertices(key))
        return ReadVertices(*reinterpret_cast<Vertices*>(self + 0xa48), value);
    return ClientKeyValue_1407D59C0(self, key, value);
}

// @decomp va=0x140f96350 symbol=ServerVertexKeyValue_140F96350 status=cleaned name=ServerVertexKeyValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerVertexKeyValue_140F96350(byte* self, const char* key, const char* value)
{
    if (IsVertices(key))
        return ReadVertices(*reinterpret_cast<Vertices*>(self + 0xb28), value);
    return ServerKeyValue_140B5B2E0(self, key, value);
}
} // namespace src_m1

// --- Merged from zqwc_weapon_attachments.cpp ---
namespace src_m2 {
// Shared weapons: resolves viewmodel and worldmodel attachment indices.

namespace ClientWeaponAttachmentLookup
{
struct Context;
struct Models;
struct Cache;
struct Allocator;
struct ModelMethods
{
    void* pad;
    void* (*Find)(Models*, int);
    int (*Index)(Models*, const char*);
    void* pad2;
    const char* (*Name)(Models*, int);
    void* gap[31];
    u16 (*GetHandle)(Models*, void*);
};
struct Models { ModelMethods* methods; };
struct CacheMethods
{
    void* pad[13];
    void* (*GetHeader)(Cache*, u16, Context*);
    void* gap[30];
    void (*Release)(Cache*, Context*);
};
struct Cache { CacheMethods* methods; };
struct AllocationMethods
{
    void* pad[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator { AllocationMethods* methods; };
extern "C" Models* g_models_14D413E20;
extern "C" Cache* g_cache_14D40B328;
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Init_14033D8B0(Context*, int, void*, Cache*);
extern "C" bool Valid_14033D9C0(Context*);
extern "C" void Release_14033F180(int, void*);

struct Header
{
    u8 pad[0xf4];
    int attachmentCount;
    int attachmentOffset;
};
struct Attachment
{
    int name;
    u8 pad[56];
};
struct Memory
{
    void* data;
    u64 count;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = CreateAllocator_140462930();
            g_allocator_14D40B538->methods->Free(g_allocator_14D40B538, data);
            data = nullptr;
        }
        count = 0;
    }

    FORCEINLINE ~Memory() { Purge(); }
};
struct alignas(16) Context
{
    void* pad;
    Header* header;
    void* aux;
    Memory items;
    int size;
    int gap;
    int local;
    int gap2;
    int* storage;
    u8 pad3[0x800];
    void* extra;
    void* pad4;
    void* block;
    u8 pad5[16];
    Cache* cache;
    void* cacheData;
    void* link;
    u16 handle;
    u16 gap6;
    int type;

    FORCEINLINE Context()
    {
        items.data = nullptr;
        _mm_store_si128(reinterpret_cast<__m128i*>(&items.count), _mm_setzero_si128());
        size = 0;
        local = 0;
        storage = &local;
        cache = nullptr;
        cacheData = nullptr;
        link = nullptr;
        handle = 0xffff;
        extra = nullptr;
    }

    FORCEINLINE ~Context()
    {
        Release_14033F180(type, block);
        block = nullptr;
        if (cache)
            cache->methods->Release(cache, this);
        size = 0;
        items.Purge();
    }
};

extern "C" void* Model_LookupStudioHdr_Cl_140a39f00(int);
extern "C" int FindAttachment_1401D7070(Context*, const char*);

static FORCEINLINE int Lookup(const char* model, const char* attachment)
{
    if (!model || !*model)
        return -1;
    int index = g_models_14D413E20->methods->Index(g_models_14D413E20, model);
    void* header = Model_LookupStudioHdr_Cl_140a39f00(index);
    if (!header)
        return -1;
    Context context;
    Init_14033D8B0(&context, 0, header, g_cache_14D40B328);
    return FindAttachment_1401D7070(&context, attachment) + 1;
}
}
using namespace ClientWeaponAttachmentLookup;

// @decomp va=0x140a39f60 symbol=LookupViewAttachment_140A39F60 status=cleaned name=LookupViewAttachment subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int LookupViewAttachment_140A39F60(byte* weapon, const char* attachment)
{
    int slot = *reinterpret_cast<int*>(weapon + 0x1434);
    const char* data = *reinterpret_cast<const char**>(weapon + 0x16b8);
    const char* model;
    if (slot < 0 || !*(model = data + 0x579d8 + 256LL * slot))
        model = data + 0x6e4 + *reinterpret_cast<u16*>(weapon + 0x2804);
    return Lookup(model, attachment);
}

// @decomp va=0x140a3a140 symbol=LookupWorldAttachment_140A3A140 status=cleaned name=LookupWorldAttachment subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int LookupWorldAttachment_140A3A140(byte* weapon, const char* attachment)
{
    const char* data = *reinterpret_cast<const char**>(weapon + 0x16b8);
    int index = *reinterpret_cast<int*>(weapon + 0x1314);
    const char* model = index > 0 ? g_models_14D413E20->methods->Name(g_models_14D413E20, index)
                                 : data + 0x6e4 + *reinterpret_cast<u16*>(weapon + 0x2806);
    return Lookup(model, attachment);
}
} // namespace src_m2

// --- Merged from zqwc_weapon_collision.cpp ---
namespace src_m3 {
// Shared weapons: client/server weapon collision predicates and flag setters.

extern "C" bool ClientState_CanCollide(void*, void*, int, unsigned);
extern "C" bool ServerState_CanCollide_140B5CB00(void*, void*, int, unsigned);
extern "C" void SetWeaponFlags_140B5D850(void*, int, int, int, void*, bool);
extern "C" void UpdateWeapon_140AA9BB0(void*, void*, int, int, void*, float);

// @decomp va=0x1409e7ca0 symbol=ClientWeapon_CanCollide status=cleaned name=ClientWeapon_CanCollide subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWeapon_CanCollide(void* self, void* other, int group, unsigned mask)
{
    // Groups 6 and 8 differ by bit 1 after subtracting the lower bound.
    if (((unsigned(group) - 6) & ~2u) == 0 || group == 9 || group == 18 || unsigned(group) - 11 <= 1)
        return false;
    return ClientState_CanCollide(self, other, group, mask);
}

// @decomp va=0x140fadb70 symbol=ServerWeapon_CanCollide status=cleaned name=ServerWeapon_CanCollide subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerWeapon_CanCollide(void* self, void* other, int group, unsigned mask)
{
    // Groups 6 and 8 differ by bit 1 after subtracting the lower bound.
    if (((unsigned(group) - 6) & ~2u) == 0 || group == 9 || group == 18 || unsigned(group) - 11 <= 1)
        return false;
    return ServerState_CanCollide_140B5CB00(self, other, group, mask);
}

// @decomp va=0x140fc4b80 symbol=Weapon_SetFlags status=cleaned name=Weapon_SetFlags subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_SetFlags(void* self, bool enabled)
{
    SetWeaponFlags_140B5D850(self, 2, 16, 0, nullptr, enabled);
    return true;
}

// @decomp va=0x140aa9ee0 symbol=Weapon_UpdateDefault status=cleaned name=Weapon_UpdateDefault subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_UpdateDefault(void*, void* arg, void* self)
{
    UpdateWeapon_140AA9BB0(self, arg, 1, 0, nullptr, 0.0f);
}
} // namespace src_m3

// --- Merged from zqwc_weapon_dtor.cpp ---
namespace src_m4 {
// Weapons and combat: unlinks a weapon from tracking lists, resets effects, and destroys base state.

namespace
{
struct Node
{
    byte* object;
    u16 prev, next;
};

struct TurretList
{
    Node* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};

struct Weapon
{
    void** methods;
    u32 handle;
    byte pad[0x29e8 - 12];
    Weapon* next;
    Weapon* prev;
};

extern "C" Weapon* g_Head_14D4EE8A0;
extern "C" Weapon** g_Weapons_1427D4820;
extern "C" int g_Count_1427D4838;
extern "C" TurretList g_Turrets_1427D4028;
extern "C" TurretList g_List_1427D48D8;
extern "C" TurretList g_List_1427D4908;
extern "C" void* g_Methods_1415AA678[];
extern "C" void ResetEffects_1410105E0(Weapon*);
extern "C" void SetOwner_140FFD3D0(Weapon*, void*);
extern "C" __declspec(noalias) void Remove_140698440(TurretList*, Weapon* const*);
extern "C" void DestroyOutput_140D0D0C0(byte*);
extern "C" void BaseDtor_140CC5120(Weapon*);

static FORCEINLINE bool IsLinked(Weapon* self)
{
    return self->next || self->prev || g_Head_14D4EE8A0 == self;
}

static FORCEINLINE void RemoveFromList(Weapon* self)
{
    if (IsLinked(self))
    {
        if (self->next)
            self->next->prev = self->prev;
        if (self->prev)
            self->prev->next = self->next;
        if (g_Head_14D4EE8A0 == self)
            g_Head_14D4EE8A0 = self->next;
        self->next = nullptr;
        self->prev = nullptr;
    }
}

static FORCEINLINE void Unlink(TurretList& list, u16 index)
{
    bool linked;
    if (index < list.capacity && index <= list.last)
        linked = list.nodes[index].prev != index;
    else
        linked = false;
    if (!linked)
        return;
    Node& node = list.nodes[index];
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}
}

// @decomp va=0x140ffad20 symbol=WeaponDtor_140FFAD20 status=cleaned name=WeaponDtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponDtor_140FFAD20(Weapon* weapon)
{
    weapon->methods = g_Methods_1415AA678;
    if (IsLinked(weapon))
        RemoveFromList(weapon);
    ResetEffects_1410105E0(weapon);
    SetOwner_140FFD3D0(weapon, nullptr);
    if (weapon->handle != ~0u)
    {
        int index = -1;
        for (int i = 0; i < g_Count_1427D4838; ++i)
        {
            if (g_Weapons_1427D4820[i] == weapon)
            {
                index = i;
                break;
            }
        }
        if (index != -1 && g_Count_1427D4838 > 0)
        {
            if (index != g_Count_1427D4838 - 1)
                g_Weapons_1427D4820[index] = g_Weapons_1427D4820[g_Count_1427D4838 - 1];
            --g_Count_1427D4838;
        }
    }
    byte* self = reinterpret_cast<byte*>(weapon);
    TurretList& list = g_Turrets_1427D4028;
    u16 index = list.head;
    while (index != 0xffff)
    {
        if (list.nodes[index].object == self)
            break;
        index = list.nodes[index].next;
    }
    if (index != 0xffff)
    {
        Unlink(list, index);
        list.nodes[index].next = list.freeHead;
        list.freeHead = index;
    }
    Weapon* entry = weapon;
    Remove_140698440(&g_List_1427D48D8, &entry);
    Remove_140698440(&g_List_1427D4908, &entry);
    DestroyOutput_140D0D0C0(self + 0x2a50);
    DestroyOutput_140D0D0C0(self + 0x2a28);
    DestroyOutput_140D0D0C0(self + 0x2a00);
    *reinterpret_cast<void**>(self + 0x1528) = nullptr;
    _ReadWriteBarrier();
    *reinterpret_cast<void**>(self + 0x1500) = nullptr;
    *reinterpret_cast<void**>(self + 0x14d8) = nullptr;
    BaseDtor_140CC5120(weapon);
}
} // namespace src_m4

// --- Merged from zqwc_weapon_text.cpp ---
namespace src_m5 {
// Shared weapons: RecvProxy for networked weapon text fields.

namespace
{
struct TextProp
{
    byte pad[24];
    int size;
};

struct TextProxyData
{
    byte pad[0x20];
    const char* text;
    byte pad1[16];
    TextProp* property;
    int element;
    int object;
};

struct TextEntity
{
    struct Functions
    {
        void* pad[170];
        TextEntity* (*asPlayer)(TextEntity*);
    } *vtable;
};

struct EntityList
{
    struct Functions
    {
        TextEntity* (*get)(EntityList*, int);
    } *vtable;
};

struct TextEngine
{
    struct Functions
    {
        void* pad[323];
        void (*process)(TextEngine*, const char*, int, int, char*, int, void*);
    } *vtable;
};

extern "C" EntityList g_EntityList_1421B3FA8;
extern "C" TextEngine* g_Engine_14D415040;

FORCEINLINE void CopyText(const TextProxyData* data, char* out)
{
    if (data->property->size > 0)
    {
        for (int i = 0; i < data->property->size - 1; ++i)
            if (!(out[i] = data->text[i]))
                break;
        out[data->property->size - 1] = 0;
    }
}

FORCEINLINE void ProcessText(const char* text, char* output)
{
    output[0] = 0;
    if (text[0])
        g_Engine_14D415040->vtable->process(g_Engine_14D415040, text, 0, 0, output, 32, nullptr);
}
}

// @decomp va=0x1409f9160 symbol=RecvProxy_WeaponText status=cleaned name=RecvProxy_WeaponText subsys=weapons_and_combat
extern "C" void RecvProxy_WeaponText(const TextProxyData* data, void*, char* output)
{
    auto entity = g_EntityList_1421B3FA8.vtable->get(&g_EntityList_1421B3FA8, data->object);
    if (entity)
        ProcessText(data->text, reinterpret_cast<char*>(entity) + 0x18d4);
    CopyText(data, output);
}
} // namespace src_m5

// --- Merged from zqwc_zipline_points.cpp ---
namespace src_m6 {
// Weapons and combat: retrieves zipline control points, segment lengths, and point count.

namespace
{
struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct Zipline
{
    struct Methods
    {
        void* slots[0x310 / 8];
        bool (*IsZipline)(Zipline*);
        void* reserved;
        bool (*IsAlternate)(Zipline*);
    }* methods;
    byte pad[0xb2c - 8];
    int alternateCount;
    byte pad1[0xb88 - 0xb30];
    Vector alternate[16];
    byte pad2[0xd38 - 0xc48];
    int count;
    byte pad3[0xf54 - 0xd3c];
    Vector points[16];
    float lengths[15];
};
}

// @decomp va=0x140fd8a90 symbol=GetZiplinePoints_140FD8A90 status=cleaned name=GetZiplinePoints subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GetZiplinePoints_140FD8A90(Zipline* self, Vector* points, float* lengths, int* count)
{
    if (self->methods->IsZipline(self))
    {
        *count = self->count;
        for (int i = 0; i < *count; ++i)
        {
            points[i] = self->points[i];
        }
        int segments = *count - 1;
        if (lengths)
            for (int i = 0; i < segments; ++i)
                lengths[i] = self->lengths[i];
    }
    else if (self->methods->IsAlternate(self))
    {
        *count = self->alternateCount;
        for (int i = 0; i < *count; ++i)
        {
            points[i] = self->alternate[i];
        }
        int segments = _mm_cvtsi128_si32(_mm_cvtsi32_si128(*count));
        if (lengths)
            for (int i = 0; i < segments - 1; ++i)
                lengths[i] = -1.f;
    }
    else
        *count = 0;
}
} // namespace src_m6
