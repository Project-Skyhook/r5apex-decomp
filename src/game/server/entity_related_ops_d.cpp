#include "tier0/platform.h"

namespace ServerEntityOps
{
struct PropEntry
{
    const char* m_pszModelA;
    const char* m_pszModelB;
    u64 reserved;
    int m_nIndexA;
    int m_nIndexB;
};

struct ModelInfo
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual int FindOrLoadModel(const char*, bool) = 0;
};

struct PropData
{
    u8 reserved[0x18];
    bool m_bInitialized;
    u8 padding[0x17];
    u8 m_Dict[0x20];
};

struct ModelPrecache
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual int PrecacheModel(const char*) = 0;
    virtual u8 IsModelPrecached(const char*) = 0;
};

struct PrecacheSetting
{
    u8 reserved[0x6c];
    int m_nValue;
};

struct StringRef
{
    const char* m_pStr;
    u64 reserved[2];
    u64 m_nLen;
};

extern PropEntry propTable_141726900[15];
extern u8 modelInfo_141F105C0[];
extern int resetId_14D4EB6AC;
extern void ClearDict_140489FF0(void*);
extern void ParseProps_140C0C9E0(PropData*);
extern ModelPrecache* precache_14D4EC388;
extern u8 allowLatePrecache_14D4E6F1B;
extern PrecacheSetting* strictPrecache_14231B898;
extern void RaiseError_1408DDB70(const char*, ...);
extern u32 (*GetCurrentThreadId_141296978)();
extern u32 mainThreadId_1641E443C;
extern void RegisterModel_140CFD4C0(int);
extern int CompareStrings_140466D30(const char*, const char*);
}
using namespace ServerEntityOps;

// @decomp va=0x140c0c940 symbol=CPropData_LevelInitPreEntity_140C0C940 status=cleaned name=CPropData::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPropData_LevelInitPreEntity_140C0C940(PropData* self)
{
    if (!self->m_bInitialized)
    {
        self->m_bInitialized = true;
        for (int i = 0; i < 15; ++i)
        {
            propTable_141726900[i].m_nIndexA = reinterpret_cast<ModelInfo*>(modelInfo_141F105C0)->FindOrLoadModel(propTable_141726900[i].m_pszModelA, true);
            propTable_141726900[i].m_nIndexB = reinterpret_cast<ModelInfo*>(modelInfo_141F105C0)->FindOrLoadModel(propTable_141726900[i].m_pszModelB, true);
        }
    }
    resetId_14D4EB6AC = -1;
    ClearDict_140489FF0(self->m_Dict);
    ParseProps_140C0C9E0(self);
}

// @decomp va=0x140d4dad0 symbol=CWindowPane_PrecacheGlassShard status=cleaned name=CWindowPane::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CWindowPane_PrecacheGlassShard()
{
    const char* pszModel = "models/gibs/glass_shard01.mdl";
    if (!precache_14D4EC388->IsModelPrecached(pszModel))
    {
        if (!allowLatePrecache_14D4E6F1B && strictPrecache_14231B898->m_nValue != 0)
        {
            RaiseError_1408DDB70(
                "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                pszModel,
                "PrecacheModel",
                pszModel);
        }
        if (GetCurrentThreadId_141296978() != mainThreadId_1641E443C)
            return;
    }
    s32 idx = precache_14D4EC388->PrecacheModel(pszModel);
    if (idx != -1)
        RegisterModel_140CFD4C0(idx);
}

// @decomp va=0x140e0c0c0 symbol=Server_StringLess_140E0C0C0 status=cleaned name=sub_140e0c0c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Server_StringLess_140E0C0C0(const StringRef* a, const StringRef* b)
{
    const char* sb = b->m_nLen == 0 ? "" : b->m_pStr;
    const char* sa = a->m_nLen == 0 ? "" : a->m_pStr;
    return static_cast<u32>(CompareStrings_140466D30(sa, sb)) >> 31;
}
