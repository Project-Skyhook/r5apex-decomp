#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client templated helpers: prediction field describers,
// entity data instantiators, string-pair setters, and script dispatchers
// ---------------------------------------------------------------------------

// ---- C_EntityDataInstantiator::vfunc_3 ----

struct EntityDataEntry
{
    void* key;  // +0x00
    void* data; // +0x08
};

struct EntityDataBucket
{
    EntityDataEntry* entries; // +0x00
    u8 pad_08[0x10];
    int count;                // +0x18
    int pad_1c;
};

struct EntityDataMap
{
    EntityDataBucket* buckets; // +0x00
};

struct EntityDataInstantiator
{
    u8 pad_00[0x08];
    EntityDataMap map; // +0x08
};

extern "C" int EntityDataMap_Find(EntityDataMap* pMap, EntityDataEntry* pKey);
extern "C" void EntityData_Free(void* pData, u64 size);

template<u64 DataSize>
static __forceinline void EntityDataInstantiator_Remove(EntityDataInstantiator* self, void* pEnt)
{
    EntityDataEntry key;
    key.key = pEnt;
    key.data = nullptr;
    int handle = EntityDataMap_Find(&self->map, &key);
    if (handle != -1)
    {
        u32 bucketIdx = (u32)handle >> 16;
        EntityData_Free(self->map.buckets[bucketIdx].entries[(u16)handle].data, DataSize);

        EntityDataBucket* pBucket = &self->map.buckets[bucketIdx];
        int count = pBucket->count;
        if ((u16)handle < count && count > 0)
        {
            if ((u16)handle != count - 1)
                pBucket->entries[(u16)handle] = pBucket->entries[count - 1];
            --pBucket->count;
        }
    }
}




// ---- CPredictionCopy::DescribeField<T> ----

extern "C" void PredictionCopy_ReportError(void* self, void* pField, const char* pFieldName, const char* fmt, ...);
extern "C" void PredictionCopy_ReportDiff(void* self, void* pField, const char* pFieldName, int diffType, const char* fmt, ...);

// @decomp va=0x140907c00 symbol=CPredictionCopy_DescribeField_Short status=cleaned name=CPredictionCopy::DescribeField<short> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_Short(void* self, void* pField, const char* pFieldName, int diffType, const s16* pOut, const s16* pIn)
{
    if (diffType == 0)
    {
        PredictionCopy_ReportError(self, pField, pFieldName, "short differs (net %i pred %i) diff(%i)\n", (int)*pIn, (int)*pOut, (int)*pOut - (int)*pIn);
    }
    PredictionCopy_ReportDiff(self, pField, pFieldName, diffType, "short (%i)\n", (int)*pOut);
}

// @decomp va=0x140907e70 symbol=CPredictionCopy_DescribeField_Bool status=cleaned name=CPredictionCopy::DescribeField<bool> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_Bool(void* self, void* pField, const char* pFieldName, int diffType, const u8* pOut, const u8* pIn)
{
    if (diffType == 0)
    {
        PredictionCopy_ReportError(self, pField, pFieldName, "bool differs (net %s pred %s)\n", *pIn ? "true" : "false", *pOut ? "true" : "false");
    }
    PredictionCopy_ReportDiff(self, pField, pFieldName, diffType, "bool (%s)\n", *pOut ? "true" : "false");
}

// @decomp va=0x140907f30 symbol=CPredictionCopy_DescribeField_Float status=cleaned name=CPredictionCopy::DescribeField<float> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_Float(void* self, void* pField, const char* pFieldName, int diffType, const float* pOut, const float* pIn)
{
    if (diffType == 0)
    {
        PredictionCopy_ReportError(self, pField, pFieldName, "float differs (net %f pred %f) diff(%f)\n", (double)*pIn, (double)*pOut, (double)(*pOut - *pIn));
    }
    PredictionCopy_ReportDiff(self, pField, pFieldName, diffType, "float (%f)\n", (double)*pOut);
}

// @decomp va=0x1409085d0 symbol=CPredictionCopy_DescribeField_UChar status=cleaned name=CPredictionCopy::DescribeField<unsigned char> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_UChar(void* self, void* pField, const char* pFieldName, int diffType, const u8* pOut, const u8* pIn)
{
    if (diffType == 0)
    {
        PredictionCopy_ReportError(self, pField, pFieldName, "byte differs (net %d pred %d)\n", (int)*pIn, (int)*pOut);
    }
    PredictionCopy_ReportDiff(self, pField, pFieldName, diffType, "byte (%d)\n", (int)*pOut);
}

// ---- String pair setters (0x14047fa30) ----

extern "C" void Client_UtlStr_Set(void* pDst, const char* pStr, size_t nLen);

static __forceinline size_t ClientStrLenPlus1(const char* pStr)
{
    return pStr ? strlen(pStr) + 1 : 0;
}




// ---- Squirrel CallScriptFunction wrappers (0x141055bf0) ----

#pragma pack(push, 4)
struct ScriptArg
{
    union
    {
        u64 u64Val;
        s32 i32Val;
        float vec[3];
        const char* strVal;
        void* ptrVal;
    };
    u32 type; // +0x0c
};
#pragma pack(pop)

extern "C" void Client_CallScriptFn(void* pVM, void* pFunc, ScriptArg* args, int nArgs, void* pRet, void* pThis);





