// Engine Core: Build or retrieve the model cache header for a studio model entry.
#include <stddef.h>
#include <stdint.h>

namespace
{
struct MemAlloc;
struct MemAllocVTable
{
    void* pad00;
    void* (*Alloc)(MemAlloc*, size_t);
};
struct MemAlloc
{
    MemAllocVTable* vt;
};

struct HeaderItem
{
    uint16_t handle;
    uint8_t pad02[0x0e];
    uint8_t blockA[0x20];
    uint8_t blockB[0xc0];
};
static_assert(sizeof(HeaderItem) == 0xf0, "HeaderItem size");

struct HeaderVec
{
    HeaderItem* items;
    uint8_t pad08[0x98];
};

struct ModelHeader
{
    int state;
    uint32_t pad04;
    uint8_t pad08[0x60];
    HeaderVec vec;
};
static_assert(sizeof(ModelHeader) == 0x108, "ModelHeader size");

struct SubEntry
{
    const void* name;
    const void* key;
};

struct StudioModelInfo
{
    uint8_t pad00[0x38];
    SubEntry* const* subEntries;
    uint32_t numSubEntries;
    uint8_t pad44[0x1c];
    int countA;
    int countB;
};

struct CacheSlot
{
    const void* dataA;
    const void* const* dataB;
    uint16_t pad10;
    uint16_t flags;
    uint8_t pad14[0x24];
    ModelHeader* header;
};

struct CacheTableEntry
{
    uint8_t pad00[0x10];
    CacheSlot* slot;
};
static_assert(sizeof(CacheTableEntry) == 0x18, "CacheTableEntry size");

struct ModelData
{
    uint8_t pad00[0x158];
    int valid;
};
} // namespace

extern "C" {
extern __declspec(dllimport) void EnterCriticalSection(void*);
extern __declspec(dllimport) void LeaveCriticalSection(void*);
extern uint8_t g_ModelCacheLock_14172E0C8[];
extern uint8_t g_ModelCacheOwner_14172E090[];
extern CacheTableEntry* g_ModelCacheTable_14172E0A0;
extern MemAlloc* g_pMemAlloc_14D40B538;
extern MemAlloc* CreateMemAlloc_140462930();
extern int HeaderVec_Add_1401E95A0(HeaderVec*);
extern void HeaderItem_Init_1401EC400(ModelHeader*, int, const void*, const void*);
extern void HeaderItem_Copy_1401E9470(void*, const void*);
extern void HeaderItem_SetExtra_1401ECD20(ModelHeader*, int, const void*);
extern uint16_t LookupModel_1401E5F00(void*, const void*);
extern void LoadModelSlot_1401E77B0(void*, uint16_t, CacheSlot*, int);
extern void FinalizeHeader_1401ED020(ModelHeader*);
}

static __forceinline ModelHeader* AllocHeader()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    ModelHeader* h = static_cast<ModelHeader*>(g_pMemAlloc_14D40B538->vt->Alloc(g_pMemAlloc_14D40B538, sizeof(ModelHeader)));
    if (!static_cast<bool>(!h))
        {
uint64_t* q = reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(h) + 8);
    for (int i = 0; i < 8; ++i)
    {
        q[0] = 0;
        q[1] = 0;
        q[2] = 0;
        *reinterpret_cast<uint32_t*>(&q[3]) = 0;
        q += 4;
    }
    return h;
} else return nullptr;
}

// @decomp va=0x1401e6cc0 symbol=GetHeader_1401E6CC0 status=cleaned name=CMDLCache::vfunc_38 subsys=engine_core
extern "C" ModelHeader* GetHeader_1401E6CC0(void* self, ModelData* model, uint16_t handle)
{
    if (!model->valid)
        return nullptr;

    EnterCriticalSection(g_ModelCacheLock_14172E0C8);
    CacheSlot* slot = g_ModelCacheTable_14172E0A0[handle].slot;
    LeaveCriticalSection(g_ModelCacheLock_14172E0C8);

    if (!slot->header)
    {
        slot->header = AllocHeader();
        int idx = HeaderVec_Add_1401E95A0(&slot->header->vec);
        slot->header->vec.items[idx].handle = handle;
        slot->header->state = 1;
        HeaderItem_Init_1401EC400(slot->header, 0, model, nullptr);

        const StudioModelInfo* info = reinterpret_cast<const StudioModelInfo*>(slot->dataA);
        if (info)
        {
            if (reinterpret_cast<const StudioModelInfo*>(slot->dataA)->countB > 0 || reinterpret_cast<const StudioModelInfo*>(slot->dataA)->countA > 0)
            {
                int extraIdx = HeaderVec_Add_1401E95A0(&slot->header->vec);
                slot->header->vec.items[extraIdx].handle = handle;
                HeaderItem* items = slot->header->vec.items;
                const void* srcA = &items[0].blockA;
                void* dstA = &items[extraIdx].blockA;
                if (srcA != dstA)
                    HeaderItem_Copy_1401E9470(dstA, srcA);
                items = slot->header->vec.items;
                const void* srcB = &items[0].blockB;
                void* dstB = &items[extraIdx].blockB;
                if (srcB != dstB)
                    HeaderItem_Copy_1401E9470(dstB, srcB);
                HeaderItem_SetExtra_1401ECD20(slot->header, extraIdx, &reinterpret_cast<const StudioModelInfo*>(slot->dataA)->countA);
                slot->header->state = 2;
                info = reinterpret_cast<const StudioModelInfo*>(slot->dataA);
            }

            for (uint32_t i = 0; i < reinterpret_cast<const StudioModelInfo*>(slot->dataA)->numSubEntries; ++i)
            {
                const SubEntry* sub = reinterpret_cast<const StudioModelInfo*>(slot->dataA)->subEntries[i];
                const void* subName = sub->name;
                int subIdx = HeaderVec_Add_1401E95A0(&slot->header->vec);
                uint16_t subHandle = LookupModel_1401E5F00(self, sub->key);
                slot->header->vec.items[subIdx].handle = subHandle;

                EnterCriticalSection(g_ModelCacheLock_14172E0C8);
                CacheSlot* subSlot = g_ModelCacheTable_14172E0A0[subHandle].slot;
                LeaveCriticalSection(g_ModelCacheLock_14172E0C8);

                if ((subSlot->flags & 0x600) == 0)
                {
                    LoadModelSlot_1401E77B0(g_ModelCacheOwner_14172E090, subHandle, subSlot, 0);
                }
                else
                {
                    const void* data = subSlot->dataA;
                    if (!data)
                    {
                        if (!subSlot->dataB || !*subSlot->dataB)
                            LoadModelSlot_1401E77B0(g_ModelCacheOwner_14172E090, subHandle, subSlot, 0);
                    }
                    else if (!*reinterpret_cast<const void* const*>(data))
                    {
                        LoadModelSlot_1401E77B0(g_ModelCacheOwner_14172E090, subHandle, subSlot, 0);
                    }
                }
                HeaderItem_Init_1401EC400(slot->header, subIdx, subName, sub);
            }
        }
        FinalizeHeader_1401ED020(slot->header);
    }

    return slot->header;
}
