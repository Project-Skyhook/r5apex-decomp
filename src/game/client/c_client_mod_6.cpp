// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <emmintrin.h>
#include "tier1/utl_tree_ops.h"
#include "vscript/script_numeric.h"

// --- Merged from sr16_compute_asset_crc.cpp ---
namespace src_m0 {
// Computes a CRC-32 key from a directory path, filename basename, and two 32-bit tags.

extern "C" const u32 g_CrcTable_141314540[256];
extern "C" void CRC32_ProcessBuffer_14046DEE0(u32* state, const void* buffer, size_t length);
extern "C" char* sub_1411BD6D0(char* dst, const char* src, size_t count); // strncpy
extern "C" char* sub_1411C1878(char* str);                                // _strlwr

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

static FORCEINLINE void CRC32_ProcessBuffer_Inline(u32* state, const void* buffer, size_t length)
{
    u32 crc = *state;
    const u8* data = static_cast<const u8*>(buffer);
    for (;;)
    {
        switch (length)
        {
        case 7: crc = UpdateByte(crc, *data++);
        case 6: crc = UpdateByte(crc, *data++);
        case 5: crc = UpdateByte(crc, *data++);
        case 4:
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            *state = crc;
            return;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            *state = crc;
            return;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        }

        const u32* p = reinterpret_cast<const u32*>(data);
        for (size_t blocks = length >> 3; blocks; --blocks)
        {
            crc ^= p[0];
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc ^= p[1];
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            p += 2;
        }
        data = reinterpret_cast<const u8*>(p);
        length &= 7;
    }
}

// @decomp va=0x140880560 symbol=ComputeAssetCRC status=cleaned name=sub_140880560 subsys=client_entities
extern "C" DECOMP_NOINLINE u32 ComputeAssetCRC(const char* dir, const char* path, u32 valA, u32 valB)
{
    u32 crc = 0xFFFFFFFFu;
    char buf[512];

    sub_1411BD6D0(buf, dir, sizeof(buf));
    buf[sizeof(buf) - 1] = '\0';
    sub_1411C1878(buf);

    CRC32_ProcessBuffer_14046DEE0(&crc, buf, strlen(buf));

    sub_1411BD6D0(buf, path, sizeof(buf));
    buf[sizeof(buf) - 1] = '\0';
    sub_1411C1878(buf);

    const char* name = buf + strlen(buf);
    while (name > buf)
    {
        const char* prev = name;
        char c = *--name;
        if (c == '\\' || c == '/')
        {
            name = prev;
            break;
        }
    }

    CRC32_ProcessBuffer_14046DEE0(&crc, name, strlen(name));

    u32* pCrc = &crc;
    CRC32_ProcessBuffer_Inline(pCrc, &valA, 4);
    CRC32_ProcessBuffer_Inline(pCrc, &valB, 4);
    return ~crc;
}
} // namespace src_m0

// --- Merged from sr2_precompile_client_scripts.cpp ---
namespace src_m1 {
extern "C" void sub_140464C60(const char* fmt, ...);
extern "C" void* sub_14047BDA0(void* table, const char* name);
extern "C" void sub_1408EB320(void* buf, const char* fmt, ...);
extern "C" u8 sub_141055630(void* vm, const char* fullPath, const char* relPath, int flag);

extern "C" u8 g_Global_14132A0A8[];
extern "C" void* g_Global_14D4EC358;
extern "C" u8 g_Global_1647CCF48[];
extern "C" int g_Global_14D4D96B8[];
extern "C" void* g_Global_1685AEA60[][1024];

struct ScriptPathBuf
{
    void* vtable;       // +0x00
    u8 flags;           // +0x08
    char text[263];     // +0x09..+0x10F
    u64 tail;           // +0x110
};

// @decomp va=0x1408b14b0 symbol=CSquirrelVM_PrecompileClientScripts status=cleaned name=CSquirrelVM::PrecompileClientScripts subsys=client_entities
extern "C" DECOMP_NOINLINE bool CSquirrelVM_PrecompileClientScripts(void* vm, int slot, const char* const* scriptPaths, int scriptCount)
{
    int* pCount = &g_Global_14D4D96B8[slot];
    ScriptPathBuf bufA;
    ScriptPathBuf bufB;
    if (scriptCount + *pCount > 1024)
    {
        sub_140464C60("Too many precompiled scripts; increase MAX_PRECOMPILED_SCRIPTS");
    }

    using PrecompileNotifyFn = void(__fastcall*)(void*, int, int);
    for (int i = 0; i < scriptCount; ++i)
    {
        (*reinterpret_cast<PrecompileNotifyFn*>(*reinterpret_cast<u8**>(g_Global_14D4EC358) + 0x58))(g_Global_14D4EC358, -1, 0);
        bufA.vtable = g_Global_14132A0A8;
        bufA.flags = 1;
        bufA.text[0] = 0;
        bufA.tail = 0;
        sub_1408EB320(&bufA, "scripts/vscripts/%s", scriptPaths[i]);
        if (!sub_141055630(vm, bufA.text, scriptPaths[i], 0))
        {
            const char* name = scriptPaths[i];
            void* handle = (name && *name) ? sub_14047BDA0(g_Global_1647CCF48, name) : nullptr;
            int n = *pCount;
            g_Global_1685AEA60[slot][n] = handle;
            *pCount = n + 1;
            return false;
        }
    }

    for (int i = 0; i < scriptCount; ++i)
    {
        (*reinterpret_cast<PrecompileNotifyFn*>(*reinterpret_cast<u8**>(g_Global_14D4EC358) + 0x58))(g_Global_14D4EC358, -1, 0);
        bufB.vtable = g_Global_14132A0A8;
        bufB.flags = 1;
        bufB.text[0] = 0;
        bufB.tail = 0;
        sub_1408EB320(&bufB, "scripts/vscripts/%s", scriptPaths[i]);
        bool ok = (bufB.text[0] != 0) ? (sub_141055630(vm, bufB.text, scriptPaths[i], 1) != 0) : false;
        const char* name = scriptPaths[i];
        void* handle = (name && *name) ? sub_14047BDA0(g_Global_1647CCF48, name) : nullptr;
        int n = *pCount;
        g_Global_1685AEA60[slot][n] = handle;
        *pCount = n + 1;
        if (!ok)
            return false;
    }

    return true;
}
} // namespace src_m1

// --- Merged from zq2c_animating_updates.cpp ---
namespace src_m2 {
namespace
{
struct BaseAnimating
{
    struct Methods
    {
        void* reserved[246];
        int (*GetUpdateFlags)(BaseAnimating*);
    }* methods;
    byte reserved08[0xef4 - 8];
    int updateIndex;
    byte reservedEF8[0xff0 - 0xef8];
    bool updateFlags;
};

struct UpdateRecord
{
    BaseAnimating* entity;
    int flags;
};

struct UpdateList
{
    UpdateRecord* entries;
    s64 capacity, growth;
    int count;
};

struct Allocator
{
    virtual void v0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" UpdateList g_AnimatingUpdates_16434D920;
}

static FORCEINLINE s64 ComputeSize(s64 capacity, s64 growth, s64 required)
{
    if (growth)
    {
        const s64 base = required - 1;
        capacity = (1 + (base / growth)) * growth;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        while (capacity < required)
            capacity *= 2;
    }
    return capacity;
}

// @decomp va=0x1405fb900 symbol=RegisterAnimatingUpdate_1405FB900 status=cleaned name=RegisterAnimatingUpdate subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterAnimatingUpdate_1405FB900(BaseAnimating* entity)
{
    if (entity->updateIndex != -1)
        return;

    UpdateRecord record;
    UpdateList& list = g_AnimatingUpdates_16434D920;
    s64 capacity = list.capacity;
    record.entity = entity;
    const int index = list.count;
    record.flags = 0;
    u64 difference;
    _subborrow_u64(0, s64(index + 1), capacity, &difference);
    const s64 increment = difference;
    if (increment > 0 && list.growth >= 0)
    {
        const s64 required = increment + capacity;
        const s64 growth = list.growth;
        capacity = ComputeSize(capacity, growth, required);
        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                {
                    u64 sum;
                    _addcarry_u64(0, required, capacity, &sum);
                    capacity = s64(sum) / 2;
                }
        }

        UpdateRecord* items = list.entries;
        Allocator* allocator = g_pMemAlloc;
        list.capacity = capacity;
        if (items)
        {
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                items = list.entries;
                capacity = list.capacity;
                g_pMemAlloc = allocator;
            }
            list.entries = static_cast<UpdateRecord*>(allocator->Reallocate(items, capacity * sizeof(*items)));
        }
        else
        {
            const size_t bytes = capacity * sizeof(*items);
            allocator = (Allocator*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)allocator));
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_pMemAlloc = allocator;
            }
            list.entries = static_cast<UpdateRecord*>(allocator->Allocate(bytes));
        }
    }
    ++list.count;
    const intptr_t offset = intptr_t(index) << 4;
    list.entries[index] = record;
    entity->updateIndex = index;
    if (entity->updateFlags && index != -1)
    {
        auto* entry = reinterpret_cast<UpdateRecord*>(reinterpret_cast<byte*>(list.entries) + offset);
        entry->flags = entity->methods->GetUpdateFlags(entity);
    }
}
} // namespace src_m2

// --- Merged from zq2c_attached_group.cpp ---
namespace src_m3 {
namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

struct Entity
{
    struct Methods
    {
        void* reserved[0x3a0 / 8];
        void (*SetNextThink)(Entity*, float);
    }* methods;
    int handle;
    byte pad[0x870 - 12];
    Matrix transform;
};

template<int MatchOffset>
struct LinkedEntity : Entity
{
    byte reserved[0xa09 - sizeof(Entity)];
    bool active;
    byte beforeGroup[MatchOffset - 0xa0a];
    int group;
};

template<int MatchOffset>
struct EntityList
{
    LinkedEntity<MatchOffset>** entities;
    s64 allocation, grow;
    int count;
};

extern "C" EntityList<0xa18> g_Entities_16434DC08;
extern "C" void ComputeOrigin_14061F810(Entity*);

extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
extern "C" void SetParent_14061AE90(Entity*, Entity*, int, int);
extern "C" void SetOrigin_14061E9A0(Entity*, const Vector*);
extern "C" void SetAngles_14061ECA0(Entity*, const Vector*);

struct Allocator
{
    virtual void v0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct HandleList
{
    int* entries;
    long long capacity;
    long long growSize;
    int size;

    __forceinline void EnsureCapacity(long long requested)
    {
        u64 diff;
        _subborrow_u64(0, requested, capacity, &diff);
        if (s64(diff) <= 0 || growSize < 0)
            return;

        long long newCapacity = capacity;
        if (growSize)
        {
            s64 base = requested - 1;
            newCapacity = growSize - base % growSize + base;
        }
        else
        {
            if (!newCapacity)
                newCapacity = 8;
            if (newCapacity >= requested)
                goto resize;
            do
                newCapacity *= 2;
            while (newCapacity < requested);
        }

        _ReadWriteBarrier();
        if (newCapacity < requested)
        {
            if (newCapacity == 0 && requested < 0)
                newCapacity = -1;
            else
                while (newCapacity < requested)
                    newCapacity = (newCapacity + requested) / 2;
        }

    resize:
        auto* allocator = g_Allocator_14D40B538;
        capacity = newCapacity;
        _ReadWriteBarrier();
        int* data = entries;
        if (data)
        {
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                newCapacity = capacity;
                data = entries;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            entries = static_cast<int*>(allocator->Reallocate(data, newCapacity * sizeof(*entries)));
        }
        else
        {
            const size_t bytes = newCapacity * sizeof(*entries);

            allocator = (Allocator*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)allocator));
            if (!allocator)
                g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
            entries = static_cast<int*>(allocator->Allocate(bytes));
        }
    }
};

template<int Offset>
struct Parent : Entity
{
    byte reserved[Offset - sizeof(Entity)];
    HandleList handles;
};

template<int MatchOffset, int Offset>
static FORCEINLINE void AttachGroup(EntityList<MatchOffset>& list, int group, Parent<Offset>* parent)
{
    s64 count = list.count;
    if (count <= 0) return;
    for (s64 index = 0; index < count; ++index)
    {
        union
        {
            LinkedEntity<MatchOffset>* child;
            u32 handle;
        } current;
        current.child = (decltype(current.child))_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)list.entities[index]));
        if (current.child->group != group)
            continue;
        ComputeOrigin_14061F810(parent);
        ComputeOrigin_14061F810(current.child);
        Vector origin, angles;
        const Matrix& inverse = parent->transform;
        alignas(16) Matrix relative;
        __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
        __m128 i = LoadRow(inverse.rows[0]);
        __m128 j = LoadRow(inverse.rows[1]);
        __m128 k = LoadRow(inverse.rows[2]);
        __m128 b = LoadRow(current.child->transform.rows[1]);
        __m128 a = LoadRow(current.child->transform.rows[0]);
        __m128 c = LoadRow(current.child->transform.rows[2]);
        __m128 row0 = MultiplyRow(i, a, b, c, mask);
        _mm_store_ps(relative.rows[0], row0);
        __m128 row1 = MultiplyRow(j, a, b, c, mask);
        _mm_store_ps(relative.rows[1], row1);
        __m128 row2 = MultiplyRow(k, a, b, c, mask);
        _mm_store_ps(relative.rows[2], row2);
        MatrixAngles_14042AAA0(&relative, &angles);

        origin.x = _mm_cvtss_f32(_mm_shuffle_ps(row0, row0, 255));
        origin.y = _mm_cvtss_f32(_mm_shuffle_ps(row1, row1, 255));
        origin.z = _mm_cvtss_f32(_mm_shuffle_ps(row2, row2, 255));
        SetOrigin_14061E9A0(current.child, &origin);
        SetAngles_14061ECA0(current.child, &angles);
        SetParent_14061AE90(current.child, parent, 0, 0);
        if (!current.child->active)
        {
            current.child->active = true;
            current.child->methods->SetNextThink(current.child, -1293.0f);
        }
        current.handle = current.child->handle;
        const int elem = parent->handles.size;
        parent->handles.EnsureCapacity(elem + 1);
        int* entries = parent->handles.entries;
        ++parent->handles.size;
        u32 handle;
        _addcarry_u32(0, 0, current.handle, &handle);
        entries[elem] = handle;
    }
}
}

// @decomp va=0x140643e10 symbol=AttachLinkedEntities_140643E10 status=cleaned name=AttachLinkedEntities subsys=client_entities
extern "C" DECOMP_NOINLINE void AttachLinkedEntities_140643E10(int group, Parent<0xa48>* parent)
{
    AttachGroup(g_Entities_16434DC08, group, parent);
}
} // namespace src_m3

// --- Merged from zq2c_basename.cpp ---
namespace src_m4 {
namespace
{
struct Engine
{
    struct Table
    {
        void* slots[0x690 / 8];
        const char* (*GetMapPath)(Engine*);
    }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" char g_MapName_16A2DCA90[];
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" char* Lowercase_1411C1878(char*);

static FORCEINLINE const char* Path()
{
    return g_Engine_14D415040->methods->GetMapPath(g_Engine_14D415040);
}

static FORCEINLINE const char* Last(char match)
{
    const char* text = Path();
    const char* end = text;
    size_t count = strlen(text);
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(end), count, &address);
    end = reinterpret_cast<const char*>(address);
    while (count)
    {
        --end;
        --count;
        if (*end == match)
            return end;
    }
    return nullptr;
}
}

// @decomp va=0x1408b1a70 symbol=MapBaseName_1408B1A70 status=cleaned name=MapBaseName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* MapBaseName_1408B1A70()
{
    // Skip the last path separator, or use the entire path when neither occurs.
    const char* separator = (Last('/') > Last('\\') ? Last('/') : Last('\\'));
    const char* file = reinterpret_cast<const char*>(reinterpret_cast<u64>(separator) + 1);
    if (file <= Path())
        file = Path();
    const char* dot = Last('.');
    if (!dot)
    {
        size_t len = strlen(Path());
        dot = Path() + len;
    }
    size_t capacity = static_cast<int>(dot - file) + s64(1);
    Copy_1411BD6D0(g_MapName_16A2DCA90, file, capacity);
    if (static_cast<s64>(capacity) > 0)
        g_MapName_16A2DCA90[capacity - 1] = 0;
    Lowercase_1411C1878(g_MapName_16A2DCA90);
    return g_MapName_16A2DCA90;
}
} // namespace src_m4

// --- Merged from zq2c_binding_changed.cpp ---
namespace src_m5 {
namespace
{
using Tree = UtlTree::CUtlRBTree<int, 56>;
using Links = UtlTree::RBNode<int, 56>;

struct ListenerList
{
    void** entries;
    s64 capacity, growth;
    int count;
};

struct Binding
{
    const char* name;
    ListenerList listeners;
};

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" Links* TreeLinks_1406BA860(Tree*, int);
struct Listener
{
    struct Methods
    {
        void (*OnBindingChanged)(Listener*, int, int, const char*, const char*);
    }* methods;
};

extern "C" ListenerList g_KeyListeners_141F30D78[];
extern "C" Tree g_NamedBindings_141F33438;

FORCEINLINE void InitializeBinding(Binding& binding, const char* name)
{
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&binding.listeners.entries), _mm_setzero_si128());
    binding.listeners.count = 0;
    binding.name = name;
    binding.listeners.growth = 0;
}

FORCEINLINE Binding& NodeBinding(Tree& tree, int index)
{
    return *reinterpret_cast<Binding*>(tree.m_pElements[index].m_pad);
}

FORCEINLINE int FindBinding(Tree& tree, const Binding& value)
{
    int index = tree.m_Root;
    while (index != -1)
    {
        if (tree.m_LessFunc(&value, &NodeBinding(tree, index)))
            index = TreeLinks_1406BA860(&tree, index)->m_Left;
        else if (tree.m_LessFunc(&NodeBinding(tree, index), &value))
            index = TreeLinks_1406BA860(&tree, index)->m_Right;
        else
            break;
    }
    return index;
}

FORCEINLINE void FreeEntries(ListenerList& list)
{
    void** entries = list.entries;
    if (entries)
    {
        Allocator* allocator = g_pMemAlloc_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            entries = list.entries;
            g_pMemAlloc_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, entries);
        list.entries = reinterpret_cast<void**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    }
    list.capacity = 0;
}

FORCEINLINE void Destroy(ListenerList& list)
{
    list.count = 0;
    if (list.growth >= 0)
    {
        FreeEntries(list);
        if (list.growth >= 0)
            FreeEntries(list);
    }
}

}

// @decomp va=0x1405c1560 symbol=NotifyBindingChanged_1405C1560 status=cleaned name=NotifyBindingChanged subsys=client_entities
extern "C" DECOMP_NOINLINE void NotifyBindingChanged_1405C1560(void*, int key, const char* previous, const char* current)
{
    ListenerList& keyListeners = g_KeyListeners_141F30D78[key];
    for (int index = 0; index < keyListeners.count; ++index)
    {
        auto* listener = static_cast<Listener*>(keyListeners.entries[index]);
        listener->methods->OnBindingChanged(listener, 0, key, previous, current);
    }
    if (!current)
        return;

    Binding query;
    InitializeBinding(query, current);
    int binding = FindBinding(g_NamedBindings_141F33438, query);
    Destroy(query.listeners);

    if (binding != -1)
    {
        ListenerList& listeners = NodeBinding(g_NamedBindings_141F33438, binding).listeners;
        for (int index = 0; index < listeners.count; ++index)
        {
            auto* listener = static_cast<Listener*>(listeners.entries[index]);
            listener->methods->OnBindingChanged(listener, 0, key, previous, current);
        }
    }
}
} // namespace src_m5

// --- Merged from zq2c_client_npc.cpp ---
namespace src_m6 {
namespace
{
using Method = void (*)();
struct StatusEffectTimed
{
    Method* methods;
    byte reserved[0x10];
};
struct StatusEffectEndless
{
    Method* methods;
    byte reserved[8];
};
struct ClientNPC
{
    Method* methods;
    byte reserved08[8];
    Method* interfaces[4];
    byte reserved30[0x968 - 0x30];
    bool updateReady;
    byte reserved969[0xa27 - 0x969];
    bool enabled;
    byte reservedA28[0x1880 - 0xa28];
    int state;
    byte reserved1884[4];
    StatusEffectTimed timed[3];
    StatusEffectEndless endless[6];
    void* effectCache[2];
    StatusEffectTimed localTimed[3];
    StatusEffectEndless localEndless[6];
    bool pending;
};
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct RecordStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            s64 current = nNewSize - 1;
            nAllocationCount = current - current % nGrowSize + nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE u8* AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};

extern "C" void* InitCombatCharacter_140602440(void*);
extern "C" RecordVector<sizeof(ClientNPC*)> g_ClientNPCs_14231EB30;
extern "C" Method g_NPCMethods_1413E6C98[];
extern "C" Method g_NPCMethods_1413DF138[];
extern "C" Method g_NPCMethods_1413E2A80[];
extern "C" Method g_NPCMethods_1413D73D0[];
extern "C" Method g_NPCMethods_1413DD4A8[];
extern "C" Method g_TimedEffectMethods_1413EA298[];
extern "C" Method g_EndlessEffectMethods_1413CC180[];
}

// @decomp va=0x1405dd250 symbol=ConstructClientNPC_1405DD250 status=cleaned name=ConstructClientNPC subsys=client_entities
extern "C" DECOMP_NOINLINE void* ConstructClientNPC_1405DD250(void* storage)
{
    auto* npc = static_cast<ClientNPC*>(storage);
    InitCombatCharacter_140602440(npc);
    npc->methods = g_NPCMethods_1413E6C98;
    npc->interfaces[0] = g_NPCMethods_1413DF138;
    npc->interfaces[1] = g_NPCMethods_1413E2A80;
    npc->interfaces[2] = g_NPCMethods_1413D73D0;
    npc->interfaces[3] = g_NPCMethods_1413DD4A8;
    npc->timed[0].methods = g_TimedEffectMethods_1413EA298;
    npc->timed[1].methods = g_TimedEffectMethods_1413EA298;
    npc->timed[2].methods = g_TimedEffectMethods_1413EA298;
    npc->endless[0].methods = g_EndlessEffectMethods_1413CC180;
    npc->endless[1].methods = g_EndlessEffectMethods_1413CC180;
    npc->endless[2].methods = g_EndlessEffectMethods_1413CC180;
    npc->endless[3].methods = g_EndlessEffectMethods_1413CC180;
    npc->endless[4].methods = g_EndlessEffectMethods_1413CC180;
    npc->endless[5].methods = g_EndlessEffectMethods_1413CC180;
    npc->localTimed[0].methods = g_TimedEffectMethods_1413EA298;
    npc->localTimed[1].methods = g_TimedEffectMethods_1413EA298;
    npc->localTimed[2].methods = g_TimedEffectMethods_1413EA298;
    npc->localEndless[0].methods = g_EndlessEffectMethods_1413CC180;
    npc->localEndless[1].methods = g_EndlessEffectMethods_1413CC180;
    npc->localEndless[2].methods = g_EndlessEffectMethods_1413CC180;
    npc->localEndless[3].methods = g_EndlessEffectMethods_1413CC180;
    npc->localEndless[4].methods = g_EndlessEffectMethods_1413CC180;
    npc->localEndless[5].methods = g_EndlessEffectMethods_1413CC180;

    *reinterpret_cast<ClientNPC**>(g_ClientNPCs_14231EB30.AddToTail()) = npc;
    npc->state = 4;
    npc->updateReady = true;
    npc->enabled = true;
    npc->pending = true;
    npc->effectCache[0] = nullptr;
    npc->effectCache[1] = nullptr;
    return npc;
}
} // namespace src_m6

// --- Merged from zq2c_contacts.cpp ---
namespace src_m7 {
// Accumulate a contact value and refresh its position on stronger hits.

namespace ClientContacts
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE s32 AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        ++m_Size;
        return elem;
    }
};

struct Vector { float x, y, z; };
struct Body
{
    struct Methods { void* pad[0x130/8]; void (*GetPosition)(Body*, Vector*, Vector*); }* methods;
};
struct Contact
{
    void* owner;
    int index, flags;
    float value, expiry;
    u16 first, second;
    Vector position;
    s64 data;
};
}
using namespace ClientContacts;

// @decomp va=0x1407372e0 symbol=UpdateContact_1407372E0 status=cleaned name=PhysicsContact_Update subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateContact_1407372E0(CUtlVector<Contact>* list, void* owner, int, void*, void*, Body* body, int first, int second, float value, float time)
{
    float expiry = float(time + 0.0001);
    for (int i = list->m_Size - 1; i >= 0; --i)
    {
        Contact& item = list->m_Memory.m_pMemory[i];
        if (first == item.first || list->m_Size > 4)
        {
            if (value > item.value)
            {
                body->methods->GetPosition(body, &item.position, nullptr);
                item.owner = owner;
                item.index = 0;
                item.flags = 0;
                item.second = u16(second);
                item.data = -1;
            }
            item.value += value;
            item.expiry = expiry > item.expiry ? expiry : item.expiry;
            return;
        }
    }
    int slot = list->AddToTail();
    Contact& item = list->m_Memory.m_pMemory[slot];
    item.owner = owner;
    item.index = 0;
    item.flags = 0;
    item.data = -1;
    body->methods->GetPosition(body, &item.position, nullptr);
    item.second = u16(second);
    item.first = u16(first);
    item.value = value;
    item.expiry = expiry;
}
} // namespace src_m7

// --- Merged from zq2c_deferred_trace_fraction.cpp ---
namespace src_m8 {
namespace
{
using namespace ScriptNumeric;
struct Context
{
    byte pad[0x58];
    u64 tag;
    u32 id;
};
struct Slot
{
    void* entity;
    u32 serial;
    byte pad[20];
};
struct Trace
{
    byte prefix[0x30];
    float fraction;
    byte beforeEntity[0x2c];
    void* entity;
    byte data[0x13c];
    u32 handle;
    byte tail[0x18];
};
struct Request
{
    int index;
    int state;
    byte pad[0x38];
    void* lock;
    byte gap[0x38];
    Trace result;
};
static_assert(sizeof(Request) == 0x240, "request stride");
extern "C" Slot g_Slots_141F33F58[];
extern "C" Request g_Requests_1647E8C40[];
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" void PushFloat_141061DA0(VM*, float);
extern "C" void Complete_1408ACD80(Request*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

static FORCEINLINE bool GetContext(VM* vm, Context*& out)
{
    Value* arg = vm->args + 1;
    if (arg->type != 0x0a000080)
    {
        Value type;
        type.tag = 0x01000001;
        type.object = nullptr;
        SQ_TypeName_14109AED0(vm, arg, &type);
        SQ_ThrowError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "userdata", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = reinterpret_cast<Context*>(arg->object);
    return out->tag == 0xfff7fff700000008ull;
}

static FORCEINLINE int Poll(u32 id, Trace*& out)
{
    Request& req = g_Requests_1647E8C40[_mm_cvtsi128_si32(_mm_cvtsi32_si128(id)) & 0x1fff];
    if (req.state == 1)
    {
        AcquireSRWLockExclusive(&req.lock);
        if (req.state == 1)
        {
            Complete_1408ACD80(reinterpret_cast<Request*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&req)))));
            req.state = 2;
        }
        ReleaseSRWLockExclusive(reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&req.lock)))));
    }
    if (req.state == 2)
    {
        union
        {
            unsigned h;
            struct { unsigned keyIndex : 16; unsigned serial : 16; };
        };
        h = req.result.handle;
        void* entity = nullptr;
        if (h != ~0u)
        {
            Slot& slot = g_Slots_141F33F58[keyIndex];
            if (slot.serial == serial)
                entity = slot.entity;
        }
        req.result.entity = entity;
        out = &req.result;
        return 1;
    }
    return req.state == 3 ? 2 : 0;
}
}

// @decomp va=0x1408b8010 symbol=GetDeferredTraceResultFraction_1408B8010 status=cleaned name=GetDeferredTraceResultFraction subsys=client_entities
extern "C" DECOMP_NOINLINE int GetDeferredTraceResultFraction_1408B8010(VM* vm)
{
    Context* ctx;
    if (!GetContext(vm, ctx))
    {
        ReportError_1408DDB70("GetDeferredTraceResultFraction: Argument wasn't a deferred trace context.\n");
        return -1;
    }
    Trace* trace = nullptr;
    if (ctx->id == -1 || _mm_cvtsi128_si32(_mm_cvtsi32_si128(Poll(ctx->id, trace))) == 2)
    {
        ReportError_1408DDB70("GetDeferredTraceResultFraction: Deferred trace was cancelled.\n");
        return -1;
    }
    u64 address;
    _addcarry_u64(0, 0, u64(trace), &address);
    trace = reinterpret_cast<Trace*>(address);
    PushFloat_141061DA0(vm, trace->fraction);
    return 1;
}
} // namespace src_m8

// --- Merged from zq2c_deferred_trace_result.cpp ---
namespace src_m9 {
namespace
{
using namespace ScriptNumeric;
struct Context
{
    byte pad[0x58];
    u64 tag;
    u32 id;
};
struct Slot
{
    void* entity;
    u32 serial;
    byte pad[20];
};
struct Trace
{
    byte prefix[0x60];
    void* entity;
    byte data[0x13c];
    u32 handle;
    byte tail[0x18];
};
struct Request
{
    int index;
    int state;
    byte pad[0x38];
    void* lock;
    byte gap[0x38];
    Trace result;
};
static_assert(sizeof(Request) == 0x240, "request stride");
extern "C" Slot g_Slots_141F33F58[];
extern "C" Request g_Requests_1647E8C40[];
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" int g_ResultType_142394D18;
extern "C" void NewTable_141063280(VM*, int);
extern "C" void WriteTraceResult_1408B47C0(VM*, Trace*);
extern "C" void Complete_1408ACD80(Request*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

static FORCEINLINE bool GetContext(VM* vm, Context*& out)
{
    Value* arg = vm->args + 1;
    if (arg->type != 0x0a000080)
    {
        Value type;
        type.tag = 0x01000001;
        type.object = nullptr;
        SQ_TypeName_14109AED0(vm, arg, &type);
        SQ_ThrowError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "userdata", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = reinterpret_cast<Context*>(arg->object);
    return out->tag == 0xfff7fff700000008ull;
}

static FORCEINLINE int Poll(u32 id, Trace*& out)
{
    Request& req = g_Requests_1647E8C40[_mm_cvtsi128_si32(_mm_cvtsi32_si128(id)) & 0x1fff];
    if (req.state == 1)
    {
        AcquireSRWLockExclusive(&req.lock);
        if (req.state == 1)
        {
            Complete_1408ACD80(reinterpret_cast<Request*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&req)))));
            req.state = 2;
        }
        ReleaseSRWLockExclusive(reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&req.lock)))));
    }
    if (req.state == 2)
    {
        union
        {
            unsigned h;
            struct { unsigned keyIndex : 16; unsigned serial : 16; };
        };
        h = req.result.handle;
        void* entity = nullptr;
        if (h != ~0u)
        {
            Slot& slot = g_Slots_141F33F58[keyIndex];
            if (slot.serial == serial)
                entity = slot.entity;
        }
        req.result.entity = entity;
        out = &req.result;
        return 1;
    }
    return req.state == 3 ? 2 : 0;
}
}

// @decomp va=0x1408b81c0 symbol=GetDeferredTraceResult_1408B81C0 status=cleaned name=GetDeferredTraceResult subsys=client_entities
extern "C" DECOMP_NOINLINE int GetDeferredTraceResult_1408B81C0(VM* vm)
{
    Context* ctx;
    if (!GetContext(vm, ctx))
    {
        ReportError_1408DDB70("GetDeferredTraceResult: Argument wasn't a deferred trace context.\n");
        return -1;
    }
    Trace* trace = nullptr;
    if (ctx->id == -1 || _mm_cvtsi128_si32(_mm_cvtsi32_si128(Poll(ctx->id, trace))) == 2)
    {
        ReportError_1408DDB70("GetDeferredTraceResult: Deferred trace was cancelled.\n");
        return -1;
    }
    NewTable_141063280(vm, g_ResultType_142394D18);
    WriteTraceResult_1408B47C0(vm, trace);
    return 1;
}
} // namespace src_m9

// --- Merged from zq2c_effect_groups.cpp ---
namespace src_m10 {
namespace
{
struct ParticleCollection
{
    byte reserved[0x7a0];
    byte flags;
    byte reserved7A1[15];
    int attachment;
};
struct EffectEntry
{
    byte reserved[0x20];
    ParticleCollection* particles;
};
struct EffectList
{
    EffectEntry* entries;
    byte reserved[0x10];
    int count;
};
struct ClientEntity
{
    byte reserved[0x830];
    EffectList effects;
};
struct EntitySlot
{
    ClientEntity* entity;
    unsigned serial;
    byte reserved[20];
};
struct Group
{
    void* pad00;
    void* name;
    void* pad10;
};
struct ModelFx
{
    byte pad00[8];
    unsigned groupCount;
    void* keys;
    Group* groups;
    byte pad20[0x10];
    unsigned entityHandle;
};
struct Allocator
{
    struct Methods
    {
        void* pad00[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" EntitySlot g_EntitySlots_141F33F58[];
extern "C" bool g_EnableModelFx_14D41277E;
extern "C" void RemoveEffect_14090D200(EffectList*, int);
extern "C" void StopParticleEmission_140B18DF0(ParticleCollection*, bool, bool, bool, bool);
extern "C" void DisableGroup_1406EE060(ClientEntity*, int);

FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    return allocator;
}
}

// @decomp va=0x1406ed880 symbol=DestroyModelEffectGroups_1406ED880 status=cleaned name=DestroyModelEffectGroups subsys=client_entities
extern "C" void DestroyModelEffectGroups_1406ED880(ModelFx* modelFx)
{
    const unsigned handle = modelFx->entityHandle;

    ClientEntity* entity;
    if (handle == 0xffffffff)
        goto missing;
    {
        const auto* slot = &g_EntitySlots_141F33F58[static_cast<u16>(handle)];
        if (slot->serial != (handle >> 16))
            goto missing;
        entity = slot->entity;
        goto resolved;
    }
missing:
    entity = nullptr;
resolved:

    if (g_EnableModelFx_14D41277E && entity) {
        for (unsigned index = 0; index < modelFx->groupCount; ++index)
            DisableGroup_1406EE060(entity, index);
        int index = entity->effects.count - 1;
        if (index >= 0) {
            auto& effects = entity->effects;
            do {
                auto* particles = effects.entries[index].particles;
                RemoveEffect_14090D200(&effects, index);
                particles->attachment = -1;
                StopParticleEmission_140B18DF0(particles, false, true, false, false);
                particles->flags |= 0x20;
            } while (--index >= 0);
        }
    }

    for (unsigned index = 0; index < modelFx->groupCount; ++index) {
        void* name = modelFx->groups[index].name;
        auto* allocator = GetAllocator();
        allocator->methods->Free(allocator, name);
    }
    if (void* groups = modelFx->groups) {
        auto* allocator = GetAllocator();
        allocator->methods->Free(allocator, groups);
    }
    if (void* keys = modelFx->keys) {
        auto* allocator = GetAllocator();
        allocator->methods->Free(allocator, keys);
    }
}
} // namespace src_m10

// --- Merged from zq2c_effects.cpp ---
namespace src_m11 {
namespace
{
struct ModelEffect
{
    int count;
    byte reserved[0x24];
    struct Entries
    {
        void* memory;
        int64_t growSize;
        int64_t capacity;
        int count;
    } entries[5];
    uint64_t handle;
};
static_assert(sizeof(ModelEffect) == 0xd0, "");
struct RegistryEntry
{
    const char* name;
    ModelEffect* effect;
};
struct Node
{
    int left, right, parent, color;
    RegistryEntry entry;
};
struct Registry
{
    bool (*less)(const RegistryEntry*, const RegistryEntry*);
    Node* nodes;
    byte pad10[0x10];
    int root;
    int count;
};
struct RegistryOwner
{
    byte reserved[8];
    Registry effects;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        ModelEffect* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" RegistryOwner* g_EffectRegistry_14D415130;
extern "C" const char* CopyName_1401B3310(const char*);
extern "C" Node* GetNode_140711EC0(Registry*, int);
extern "C" int AllocateNode_1402262F0(Registry*);
extern "C" void Rebalance_1407130D0(Registry*, int);
}

// @decomp va=0x1406eb2b0 symbol=RegisterModelEffect_1406EB2B0 status=cleaned name=RegisterModelEffect subsys=client_entities
extern "C" int RegisterModelEffect_1406EB2B0(const char* name)
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    auto* effect = allocator->methods->Allocate(allocator, sizeof(ModelEffect));
    if (effect) {
        volatile auto* entries = effect->entries;
        entries[0].memory = nullptr;
        entries[0].growSize = 0;
        entries[0].capacity = 0;
        entries[0].count = 0;
        entries[1].memory = nullptr;
        entries[1].growSize = 0;
        entries[1].capacity = 0;
        entries[1].count = 0;
        entries[2].memory = nullptr;
        entries[2].growSize = 0;
        entries[2].capacity = 0;
        entries[2].count = 0;
        entries[3].memory = nullptr;
        entries[3].growSize = 0;
        entries[3].capacity = 0;
        entries[3].count = 0;
        entries[4].memory = nullptr;
        entries[4].growSize = 0;
        entries[4].capacity = 0;
        entries[4].count = 0;
    } else {
        effect = nullptr;
    }
    auto* registry = &g_EffectRegistry_14D415130->effects;
    effect->count = 0;
    effect->handle = ~uint64_t(0);
    const auto* copiedName = CopyName_1401B3310(name);
    int cursor = registry->root;
    int previous = -1;
    RegistryEntry entry;
    entry.effect = effect;
    bool wentLeft = false;
    entry.name = copiedName;
    if (cursor != -1) {
        do {
            previous = cursor;
            const bool left = registry->less(const_cast<const RegistryEntry*>(&entry), &registry->nodes[cursor].entry);
            const auto* node = GetNode_140711EC0(registry, cursor);
            if (left) {
                cursor = node->left;
                wentLeft = true;
            } else {
                cursor = node->right;
                wentLeft = false;
            }
        } while (cursor != -1);
    }

    const int index = AllocateNode_1402262F0(registry);
    const size_t offset = static_cast<int64_t>(index) * sizeof(Node);
    auto* nodes = registry->nodes;
    auto& node = *reinterpret_cast<Node*>(offset + reinterpret_cast<uintptr_t>(nodes));
    node.parent = previous;
    node.left = node.right = -1;
    node.color = 0;
    if (previous != -1) {
        Node& parent = *reinterpret_cast<Node*>((sizeof(Node)*static_cast<int64_t>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(previous)))) + reinterpret_cast<uintptr_t>(registry->nodes));
        if (wentLeft)
            parent.left = index;
        else
            parent.right = index;
    } else {
        registry->root = index;
    }
    Rebalance_1407130D0(registry, index);
    nodes = registry->nodes;
    _ReadWriteBarrier();
    auto& stored = *reinterpret_cast<RegistryEntry*>((reinterpret_cast<uintptr_t>(nodes) + offsetof(Node, entry)) + _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)));
    const auto* savedName = entry.name;
    ++registry->count;
    stored.name = savedName;
    stored.effect = entry.effect;
    return index;
}
} // namespace src_m11
