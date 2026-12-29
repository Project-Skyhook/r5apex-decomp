// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Data
{
    byte pad[0x180];
    int id;
};
struct Init
{
    Data* data;
    int count;
    void* asset;
    u16 assetId;
};
struct Resource
{
    struct Methods
    {
        void* slot;
        void (*AddRef)(Resource*);
    }* methods;
};
struct Object
{
    void* methods;
    byte unknown[8];
    byte payload[0x78];
    int flags;
    byte pad1[0x67];
    byte type;
    byte pad2[12];
    void* data;
    Resource* resource;
    void* cache;
    int index;
    u16 dataId, id, assetId;
    byte storage[14];
};
extern "C" {
extern byte g_Methods_141358BC8[];
extern byte g_DataLock_1635A6400[];
extern byte g_ObjectLock_1635A6440[];
extern u64 g_DataIds_167173D70[];
extern u64 g_ObjectIds_167171D50[];
extern void* g_Objects_14C19A630[];
extern Resource* g_Default_167173D60;
extern Resource* g_Alternate_167173D68;
__declspec(dllimport) void AcquireSRWLockExclusive(void*);
__declspec(dllimport) void ReleaseSRWLockExclusive(void*);
u16 GetAsset_14043B680(void*, u16);
void* CreateData_1403EF6E0(int, Data*, int);
}
template<size_t N>
static FORCEINLINE unsigned Find(u64* table)
{
    for (unsigned i = 0; i < N; ++i)
    {
        u64 bits = ~table[i];
        if (bits)
        {
            return i * 64 + unsigned(__popcnt64((bits - 1) & ~bits));
        }
    }
    return N * 64;
}

template<size_t N>
static FORCEINLINE unsigned Assign(void* lock, u64* table)
{
    AcquireSRWLockExclusive(lock);
    unsigned id = Find<N>(table);
    table[id >> 6] |= 1ull << (id & 63);
    ReleaseSRWLockExclusive(lock);
    return id;
}
}

// @decomp va=0x1403b49e0 symbol=InitMaterialObject_1403B49E0 status=cleaned name=InitMaterialObject subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void InitMaterialObject_1403B49E0(Object* self, Init* init)
{
    self->methods = g_Methods_141358BC8;
    if (self->flags & 0x2000)
        self->assetId = GetAsset_14043B680(init->asset, init->assetId);
    bool registered = false;
    self->data = nullptr;
    self->resource = nullptr;
    if (init->count)
    {
        if (!self->type)
        {
            const auto source = _mm_cvtsi64_si128(reinterpret_cast<u64>(init));
            Data* data = reinterpret_cast<Init*>(_mm_cvtsi128_si64(source))->data;
            self->dataId = u16(data->id);
            if ((self->flags & 64) && data->id != 0x3fff)
            {
                data->id = Assign<256>(g_DataLock_1635A6400, g_DataIds_167173D70);
                self->dataId = u16(data->id);
            }
            unsigned id = Assign<1024>(g_ObjectLock_1635A6440, g_ObjectIds_167171D50);
            self->id = u16(id);
            g_Objects_14C19A630[id] = self->payload;
            registered = true;
        }
        self->data = CreateData_1403EF6E0(init->count, init->data, 0);
    }
    if (!registered)
        self->id = 0;
    Resource* resource;
    if (self->type == 0 || self->type == 2)
        resource = g_Default_167173D60;
    else if (self->type == 4)
        resource = g_Alternate_167173D68;
    else
        goto done;
    self->resource = resource;
    resource->methods->AddRef(resource);
done:
    self->cache = nullptr;
    self->index = 0;
    memset(self->storage, 0, sizeof(self->storage));
}
