#include "tier0/platform.h"
#include <malloc.h>
#include <string.h>
#include <stdarg.h>

// ---------------------------------------------------------------------------
// Source Engine client prediction copy helpers & field describers
// ---------------------------------------------------------------------------

struct PredTypeDesc
{
    int fieldType;        // +0x00
    int pad_04;           // +0x04
    const char* fieldName;// +0x08
    int fieldOffset;      // +0x10
    int pad_14;           // +0x14
    int flags;            // +0x18
};

struct PredDataMap
{
    u8 pad_00[0x10];
    const char* dataClassName; // +0x10
};

struct PredCopyFnState
{
    u8 pad_00[0x30];
    void (__fastcall* m_pfnReport)(const char* pClassName, const char* pFieldName, const char* pTypeName, bool bWarn, bool bPrint, bool bError, const char* pMsg); // +0x30
};

struct CEntInfoPred
{
    void* m_pEntity;     // +0x00
    int m_SerialNumber;  // +0x08
    int m_pad0c;
    u8 pad_10[0x10];
}; // sizeof = 0x20

struct IModelInfoPred
{
    virtual void vfunc0() = 0;
    virtual const void* GetModel(int modelindex) = 0;          // +0x08
    virtual void vfunc2() = 0;
    virtual const char* GetModelName(const void* model) = 0;   // +0x18
};

struct PredListEntry
{
    u8 pad_00[0x08];
    const char* m_pszName; // +0x08
    u8 pad_10[0x70];
}; // sizeof = 0x80

struct PredListVec
{
    PredListEntry* m_pMemory; // +0x00
    u8 pad_08[0x10];
    int m_Size;               // +0x18
};

struct PredEntityBase
{
    virtual const char* GetDebugName(); // placeholder
};

extern CEntInfoPred g_EntListPred[];
extern IModelInfoPred* g_pModelInfoPred;
extern const char* g_pszPredFieldTypeNames[];
extern u8 g_PredGlobalClassName;

extern "C" void PredictionCopy_ReportError(void* self, void* pDataMap, void* pField, const char* fmt, ...);
extern "C" void PredictionCopy_ReportDiff(void* self, void* pDataMap, void* pField, int diffType, const char* fmt, ...);
extern "C" void Pred_StrCopy(const char* pSrc, char* pDst, int maxLen);
extern "C" void* COM_GetPrintMessageBuffer(void);
extern "C" int Pred_VsnprintfInternal(u64 options, char* buf, size_t bufCount, const char* fmt, void* locale, va_list ap);
extern "C" int Pred_StrCmp(const char* a, const char* b);
extern "C" void* Pred_GetEntityClassDesc(void* pEnt);
extern "C" const char* Pred_FormatEntityName(void* pClassNameField, void* pDefault);

static __forceinline void* ResolveEHandlePred(const u32* pHandle)
{
    u32 h = *pHandle;
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CEntInfoPred* pInfo = &g_EntListPred[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}

// @decomp va=0x1409076b0 symbol=Pred_SwapMemoryBuffers status=cleaned name=Pred_SwapMemoryBuffers subsys=client_entities
extern "C" DECOMP_NOINLINE void Pred_SwapMemoryBuffers(void* pA, void* pB, size_t nBytes)
{
    void* pTemp = _alloca(nBytes);
    memcpy(pTemp, pA, nBytes);
    memcpy(pA, pB, nBytes);
    memcpy(pB, pTemp, nBytes);
}

// @decomp va=0x140907ca0 symbol=CPredictionCopy_DescribeField_Int status=cleaned name=CPredictionCopy::DescribeField<int> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_Int(void* self, void* pDataMap, PredTypeDesc* pField, int diffType, const int* pOut, const int* pIn, int count)
{
    if (diffType == 0)
    {
        if (count > 1)
        {
            for (int i = 0; i < count; ++i)
            {
                if (pIn[i] != pOut[i])
                {
                    PredictionCopy_ReportError(self, pDataMap, pField,
                        "int array element %i differs (net %i pred %i) diff(%i)\n",
                        i, pIn[i], pOut[i], pOut[i] - pIn[i]);
                }
            }
        }
        else
        {
            PredictionCopy_ReportError(self, pDataMap, pField,
                "int differs (net %i pred %i) diff(%i)\n",
                *pIn, *pOut, *pOut - *pIn);
        }
    }

    if (pField->flags & 0x800)
    {
        const void* pModel = g_pModelInfoPred->GetModel(*pOut);
        if (pModel)
        {
            char szModelName[512];
            szModelName[0] = '\0';
            const char* pszName = g_pModelInfoPred->GetModelName(pModel);
            if (pszName)
            {
                Pred_StrCopy(pszName, szModelName, 512);
            }
            else
            {
                szModelName[0] = '\0';
            }
            PredictionCopy_ReportDiff(self, pDataMap, pField, diffType,
                "integer (%i->%s)\n", *pOut, szModelName);
            return;
        }
    }

    PredictionCopy_ReportDiff(self, pDataMap, pField, diffType,
        "integer (%i)\n", *pOut);
}

struct PredColor32
{
    u8 r, g, b, a;
};

struct PredVec3
{
    float x, y, z;
};

struct PredQuat
{
    float x, y, z, w;
};

struct PredEHandle
{
    u32 m_Index;
    __forceinline void* Get() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        CEntInfoPred* pInfo = &g_EntListPred[(u16)m_Index];
        if (pInfo->m_SerialNumber != (int)(m_Index >> 16))
            return nullptr;
        return pInfo->m_pEntity;
    }
    __forceinline int GetEntryIndex() const
    {
        return (m_Index != 0xFFFFFFFFu) ? (int)(u16)m_Index : 0xFFFF;
    }
    __forceinline void* GetFull() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        CEntInfoPred* pInfo = &g_EntListPred[GetEntryIndex()];
        if (pInfo->m_SerialNumber != (int)(m_Index >> 16))
            return nullptr;
        return pInfo->m_pEntity;
    }
};

// @decomp va=0x140907ff0 symbol=CPredictionCopy_DescribeField_Vector status=cleaned name=CPredictionCopy::DescribeField<Vector> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_Vector(void* self, void* pDataMap, void* pField, int diffType, const PredVec3* pOut, const PredVec3* pIn)
{
    if (diffType == 0)
    {
        PredVec3 delta;
        delta.x = pOut->x - pIn->x;
        delta.y = pOut->y - pIn->y;
        delta.z = pOut->z - pIn->z;
        PredictionCopy_ReportError(self, pDataMap, pField,
            "vec[] differs (1st diff) (net %f %f %f - pred %f %f %f) delta(%f %f %f)\n",
            (double)pIn->x, (double)pIn->y, (double)pIn->z,
            (double)pOut->x, (double)pOut->y, (double)pOut->z,
            (double)delta.x, (double)delta.y, (double)delta.z);
    }
    PredictionCopy_ReportDiff(self, pDataMap, pField, diffType,
        "vector (%f %f %f)\n",
        (double)pOut->x, (double)pOut->y, (double)pOut->z);
}





