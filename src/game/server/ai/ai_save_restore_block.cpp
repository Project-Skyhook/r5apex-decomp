// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/memalloc.h"
#include <intrin.h>

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}

namespace
{
struct Save
{
    struct Methods
    {
        void* slots[2];
        int (*Position)(Save*);
        void (*Seek)(Save*, int);
        void (*WriteFields)(Save*, void*, void*);
        void* reserved[2];
        void (*StartBlock)(Save*, const char*);
        void (*EndBlock)(Save*);
        void* slot9;
        void (*WriteShort)(Save*, u16*, int);
        void* slot11;
        void (*WriteInt)(Save*, int*, int);
        void* slot13;
        void (*WriteBool)(Save*, bool*, int);
        void* slots3[3];
        void (*WriteBytes)(Save*, void*, int);
        void (*WriteString)(Save*, const char*, const char**, int);
    }* methods;
};

template<class T>
struct List
{
    T* data;
    s64 capacity;
    s64 grow;
    int size;
};

struct SaveContext
{
    List<u32>* blocks;
    void* owner;
    void* field;
};

struct FieldOps;
struct Methods
{
    void (*Write)(FieldOps*, SaveContext*, Save*);
};

extern "C" Methods g_Methods_141510568;
struct FieldOps
{
    Methods* methods;
    FieldOps() { _ReadWriteBarrier(); methods = &g_Methods_141510568; }
};

}

namespace
{
static FORCEINLINE void Purge(List<u32>& blocks)
{
    if (blocks.grow >= 0)
    {
        if (blocks.data)
        {
            MemAlloc_Get()->FreeImpl(blocks.data);
            blocks.data = nullptr;
        }
        blocks.capacity = 0;
    }
}

static FORCEINLINE void Write(Save* save, List<u32>& blocks)
{
    static FieldOps operations;
    SaveContext context = {&blocks, nullptr, nullptr};
    operations.methods->Write(&operations, &context, save);
}
}

namespace
{
struct Buffer
{
    Buffer();
    ~Buffer();
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;

    FORCEINLINE bool CheckPut(ptrdiff_t size)
    {
        if ((error & 1) || (flags & 8))
            return false;
        if (put < offset || capacity < put - offset + size)
        {
            if (!putOverflow(this, size))
            {
                error |= 1;
                return false;
            }
        }
        return true;
    }

    FORCEINLINE void Terminate(ptrdiff_t end)
    {
        if (end > maxPut)
        {
            if (!(flags & 8) && !(error & 1))
            {
                if (CheckPut(1))
                    data[end - offset] = 0;
                else
                    error &= ~1;
            }
            maxPut = end;
        }
    }
};
}
extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

namespace
{
FORCEINLINE Buffer::Buffer()
{
    _mm_store_si128(reinterpret_cast<__m128i*>(&data), _mm_setzero_si128());
    grow = 0;
    error = flags = 0;
    swap = bigEndian = false;
    get = 0;
    put = 0;
    tabs = 0;
    offset = 0;
    maxPut = 0;
    getOverflow = GetOverflow_1401F9930;
    putOverflow = PutOverflow_14047F000;
}

FORCEINLINE Buffer::~Buffer()
{
    if (grow >= 0 && data)
        MemAlloc_Get()->FreeImpl(data);
}

}
namespace
{
struct Poly
{
    byte pad[0x1c];
    u16 flags;
    byte pad2[0x16];
};

struct TileHeader
{
    byte pad[0x18];
    int polyCount;
};

struct Tile
{
    u32 salt;
    TileHeader* header;
    Poly* polys;
    byte pad[0x68];
};

struct Mesh
{
    byte pad[0x10];
    Tile* tiles;
    byte pad2[0x74 - 0x18];
    int maxTiles;
    byte pad3[0xc];
    u32 tileBits;
    u32 polyBits;

    u32 BaseRef(Tile* tile) const
    {
        return (tile->salt << (tileBits + polyBits)) | (u32(tile - tiles) << polyBits);
    }
};
extern "C" Mesh* g_meshes_14D4ECF00[5];
extern "C" void Grow_140225F70(List<u32>*, int);

static FORCEINLINE void Append(List<u32>& list, u32 ref)
{
    int index = list.size;
    Grow_140225F70(&list, 1);
    list.data[index] = ref;
}
}

// Save the two polygon flag sets separately for each navigation mesh.
extern "C"
{
static DECOMP_NOINLINE void SaveMeshFlags_140C97950(void*, Save* save)
{
    int meshes = 5;
    int refSize = sizeof(u32);
    save->methods->WriteInt(save, &meshes, 1);
    save->methods->WriteInt(save, &refSize, 1);
    for (int i = 0; i < 5; ++i)
    {
        save->methods->StartBlock(save, "mesh");
        Mesh* mesh = g_meshes_14D4ECF00[i];
        List<u32> flags200;
        flags200.data = nullptr;
        flags200.capacity = 0;
        flags200.grow = 0;
        flags200.size = 0;
        List<u32> flags100;
        flags100.data = nullptr;
        flags100.capacity = 0;
        flags100.grow = 0;
        flags100.size = 0;
        if (mesh)
        {
            for (int j = 0; j < mesh->maxTiles; ++j)
            {
                Tile* tile = &mesh->tiles[j];
                if (!tile->header)
                    continue;
                u32 base = mesh->BaseRef(tile);
                for (int k = 0; k < tile->header->polyCount; ++k)
                {
                    Poly* poly = &tile->polys[k];
                    if (!poly)
                        continue;
                    u32 ref = base | k;
                    if (poly->flags & 0x100)
                        Append(flags100, ref);
                    if (poly->flags & 0x200)
                        Append(flags200, ref);
                }
            }
        }
        Write(save, flags200);
        Write(save, flags100);
        save->methods->EndBlock(save);
        flags100.size = 0;
        Purge(flags100);
        flags200.size = 0;
        Purge(flags200);
    }
}
}

namespace
{
struct AIData { byte pad[0x1e08]; void* kv; };
struct Melee { byte pad[0x1f0]; Melee* next; };
struct Record { Record* next; const char* name; };
extern "C" int g_count_165E4B868;
extern "C" AIData* g_data_165E4B850;
extern "C" byte g_map_1417279D0[], g_meleeMap_1417273D0[], g_recordMap_141727730[];
extern "C" bool g_init_14D4EDBF0[20];
extern "C" Melee* g_matrix_14D4EDC10[20][20];
extern "C" byte g_danger_165C54D70[], g_areas_165C4EAA8[], g_weapons_165DB1610[];
extern "C" int g_count_165C4EEF0;
extern "C" Record* g_first_165C4EEF8;
extern "C" void SaveKV_140476CB0(void*, Buffer*);

struct Context { void* data; void* owner; void* field; };
struct Ops;
struct OpsMethods { void (*SaveList)(Ops*, Context*, Save*); };
extern "C" OpsMethods g_dangerOps_14150EEA8, g_weaponOps_14150D158;
struct Ops
{
    OpsMethods* methods;
    Ops(OpsMethods* table) { _ReadWriteBarrier(); methods = table; }
};
template<OpsMethods* table>
static FORCEINLINE void SaveList(Save* save, void* data)
{
    static Ops ops(table);
    Context context = {data, nullptr, nullptr};
    ops.methods->SaveList(&ops, &context, save);
}
}

// @decomp va=0x140c97120 symbol=SaveAI_140C97120 status=cleaned name=CAI_SaveRestoreBlockHandler::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveAI_140C97120(void* self, Save* save)
{
    const char* recordName;
    {
        alignas(16) Buffer buffer;
        int count = g_count_165E4B868;
        save->methods->WriteInt(save, &count, 1);
        for (int i = 0; i < count; ++i)
        {
            AIData* data = &g_data_165E4B850[i];
            save->methods->WriteFields(save, data, g_map_1417279D0);
            save->methods->StartBlock(save, "m_pKV");
            buffer.get = 0;
            buffer.put = 0;
            buffer.error = 0;
            buffer.offset = 0;
            buffer.maxPut = -1;
            buffer.Terminate(0);
            if (data->kv)
                SaveKV_140476CB0(data->kv, &buffer);
            int size = int(buffer.put);
            save->methods->WriteInt(save, &size, 1);
            if (size > 0)
                save->methods->WriteBytes(save, buffer.data, size);
            save->methods->EndBlock(save);
        }
    }
    save->methods->StartBlock(save, "syncedMeleeDataInit");
    save->methods->WriteBool(save, g_init_14D4EDBF0, 20);
    save->methods->EndBlock(save);
    for (int i = 0; i < 20; ++i)
    {
        for (int j = 0; j < 20; ++j)
        {
            save->methods->StartBlock(save, "MeleeMatrix");
            Melee* node = g_matrix_14D4EDC10[i][j];
            int count = 0;
            for (; node; node = node->next)
                ++count;
            save->methods->WriteInt(save, &count, 1);
            for (node = g_matrix_14D4EDC10[i][j]; node; node = node->next)
                save->methods->WriteFields(save, node, g_meleeMap_1417273D0);
            save->methods->EndBlock(save);
        }
    }
    save->methods->StartBlock(save, "DangerousAreas");
    SaveList<&g_dangerOps_14150EEA8>(save, g_danger_165C54D70);
    SaveList<&g_dangerOps_14150EEA8>(save, g_areas_165C4EAA8);
    save->methods->EndBlock(save);
    save->methods->StartBlock(save, "SharedGrenadeWeapons");
    SaveList<&g_weaponOps_14150D158>(save, g_weapons_165DB1610);
    save->methods->EndBlock(save);
    save->methods->WriteInt(save, &g_count_165C4EEF0, 1);
    int total = 0;
    for (Record* node = g_first_165C4EEF8; node; node = node->next)
        ++total;
    u16 count = u16(total);
    save->methods->WriteShort(save, &count, 1);
    Record* node = g_first_165C4EEF8;
    if (node)
    {
        Record* entry = node;
        do
        {
            const char* name = entry->name;
            if (!name || !*name)
                name = nullptr;
            recordName = name;
            save->methods->WriteString(save, "", &recordName, 1);
            save->methods->WriteFields(save, entry, g_recordMap_141727730);
            entry = node;
            if (node)
                entry = node->next;
            node = entry;
        } while (entry);
    }
    SaveMeshFlags_140C97950(self, save);
}
