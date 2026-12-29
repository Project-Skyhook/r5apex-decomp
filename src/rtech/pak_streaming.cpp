#include "tier0/platform.h"

#include <cstring>

// ============================================================================
// Source / RTech MaterialSystem, ColorCorrection, Persist & Pak Streaming Ops
// ============================================================================

extern "C" void Material_PreDestruct(void* self);
extern "C" void Material_UnregisterId(void* mgr, uint16* pId);
extern "C" void Material_RefreshInternal(void* self, int a, int b, int c);
extern "C" void Material_FlushState(void* self);
extern "C" void Material_ReleaseProxy(void* self);
extern "C" void MaterialSystem_FlushRenderThread();
extern "C" void CMaterialSystem_UpdateConfig49(void* self, void* cfg);
extern "C" void CClient_SendNetMsgEx(void* cl, void* msg, bool a, bool b, bool c);
extern "C" void Mat_ReleaseShaderChunk(void* chunk);
extern "C" void CMaterialSystem_UpdateVideoConfig(void* cfg);
extern "C" void CMaterialSystem_ApplyConfig28(void* self, void* cfg, bool bFlag);
extern "C" int32 crt_stat64i32(const char* path, void* st);
extern "C" void operator_delete_sized_pak(void* ptr, size_t size);
extern "C" void* MatParamBlock_GetVarBlock(void* block, int32 idx, int32 zero);
extern "C" void CInputSystem_ResetKeys(void* self, int32 a, int32 b);
extern "C" void CInputSystem_ClearAnalog(void* self, int32 a, int32 b);
extern "C" void CInputSystem_ResetMouse(void* self, int32 a);
extern "C" int32 CBaseFileSystem_GetMountedVPKHandle(void* self, const char* path);
extern "C" void MatDict_RemoveMat(void* dict, void* mat);
extern "C" int16 MatParamBlock_FindVar99(void* block, const char* name, int32 a, int32 flags);

extern "C" __declspec(dllimport) void XInputEnable(int32 enable, void* unused, uint32 flags, int32 ctrl, uint32 mask);

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

struct CColorCorrectionSystem
{
    uint8  m_pad00[0x08];
    struct LookupEntry
    {
        int32 m_nHandle00; // +0x00
        uint8 m_pad04[0x14];
        uint8 m_bLocked18; // +0x18
        uint8 m_pad19[3];
        float m_flWeight1C;// +0x1C
        uint8 m_bReset20;  // +0x20
    }** m_ppLookups08; // +0x08
    uint8  m_pad10[0x10];
    int32  m_nCount20; // +0x20
    uint8  m_pad24[0x08];
    bool   m_bEnabled;          // +0x2C
    uint8  m_pad2D[0x07];
    bool   m_bExclusionEnabled; // +0x34
};

struct CHudElementRaw
{
    uint8       m_pad00[0x18];
    const char* m_pszName; // +0x18
};

struct CMaterialRaw
{
    void*  vtable;        // +0x00
    uint8  m_pad08[0x14];
    uint16 m_nId;         // +0x1C
    uint8  m_pad1E[0x08];
    uint8  m_nFlags26;    // +0x26
    uint8  m_pad27[0x09];
    uint32 m_nShaderRef;  // +0x30
    uint32 m_pad34;
    uint8  m_Params38[0x08]; // +0x38
    uint8  m_pad40[0xD0];
    void*  m_pProxy;      // +0x110
};

class IMaterialProxy
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0;
    virtual int GetStatus() = 0; // +0x28
};

class IShaderDevice138
{
public:
    VPAD16(0) VPAD16(1)
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0;
    virtual bool IsActive138() = 0;     // slot 39 = +0x138
    virtual void FlushDevice140() = 0;  // slot 40 = +0x140
};

class IMaterialParentVTable
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5) VPAD4(6a) VPAD4(6b)
    virtual void vp_104() = 0;
    virtual bool IsVarDefined348(int16 idx) = 0;    // slot 105 = +0x348
    virtual void vp_106() = 0; virtual void vp_107() = 0; virtual void vp_108() = 0;
    virtual const char* GetNameAt368(int16 idx) = 0;// slot 109 = +0x368
    virtual void vp_110() = 0; virtual void vp_111() = 0; virtual void vp_112() = 0; virtual void vp_113() = 0;
    virtual void* GetVarBlock390(uint16 idx) = 0;   // slot 114 = +0x390
};

class IShaderFlag80
{
public:
    VPAD16(0)
    virtual void SetFlag80(bool bVal) = 0; // slot 16 = +0x80
};

class ISpeexCodec50
{
public:
    VPAD4(0) VPAD4(1)
    virtual void v8() = 0; virtual void v9() = 0;
    virtual void CtlEnc50(int32 req, int32 val) = 0; // slot 10 = +0x50
    virtual void CtlDec58(int32 req, int32 val) = 0; // slot 11 = +0x58
};

class IMaterialDestroy4B8
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7)
    VPAD16(8) VPAD4(9a)
    virtual void v148() = 0; virtual void v149() = 0; virtual void v150() = 0;
    virtual void Release4B8(int32 flag) = 0; // slot 151 = +0x4B8
};

#undef VPAD16
#undef VPAD4

struct MatParamSlot6Pak
{
    uint16 m_nNameIdx; // +0x00
    uint16 m_nOffset;  // +0x02
    uint8  m_nType;    // +0x04
    int8   m_nFlags;   // +0x05
};
static_assert(sizeof(MatParamSlot6Pak) == 6, "MatParamSlot6Pak size");

struct CMaterialSubRectRaw
{
    void**                 vtable;        // +0x00
    IMaterialParentVTable* m_pParentMat;  // +0x08
    uint16                 m_nId;         // +0x10
    uint8                  m_pad12[0x2E];
    MatParamSlot6Pak*      m_pParams40;   // +0x40
    uint8*                 m_pStringBase; // +0x48
};

struct CMaterialSystemRaw
{
    uint8 m_pad00[0x3D0];
    uint8 m_Dict3D0[0x625]; // +0x3D0
    bool  m_bFlag9F5;       // +0x9F5
    bool  m_bFlag9F6;       // +0x9F6
};

struct MatConfigBlock56
{
    uint8 m_pad00[0x2D];
    uint8 m_bFlag2D; // +0x2D
    uint8 m_pad2E[0x0E];
};
static_assert(sizeof(MatConfigBlock56) == 0x3C, "MatConfigBlock56 size");

struct MatVideoConfig52
{
    uint32 m_data[13];
};
static_assert(sizeof(MatVideoConfig52) == 0x34, "MatVideoConfig52 size");

struct SVC_PersistVarMsg
{
    void*  m_pVtable;  // +0x00
    int32  m_nGroup;   // +0x08
    uint8  m_bReliable;// +0x0C
    uint8  m_pad0D[3];
    void*  m_pNetChan; // +0x10
    uint8  m_pad18[8];
    uint64 m_nKey;     // +0x20
    int32  m_nType;    // +0x28
    uint32 m_pad2C;
    union {
        uint8       m_u8;
        int32       m_i32;
        float       m_f32;
        const char* m_str;
    } m_Val;           // +0x30
    uint8  m_pad38[0x100];
};

struct MatShaderRefObj
{
    uint8 m_pad00[0x08];
    void* m_pChunk08; // +0x08
    int32 m_nRef10;   // +0x10
};

struct MaterialReleaseObj
{
    uint8            m_pad00[0x10];
    MatShaderRefObj* m_pShader10; // +0x10
    uint8            m_pad18[0x60];
    void*            m_pChunk78;  // +0x78
};

struct ImeEditSessionRaw
{
    uint8 m_pad00[0x14];
    int32 m_nRefCount14; // +0x14
};

struct ImeBufEntry94
{
    uint16 m_wszText[64]; // +0x00
    uint32 m_nLen80;      // +0x80
    uint8  m_pad84[0x10];
};
static_assert(sizeof(ImeBufEntry94) == 0x94, "ImeBufEntry94 size");

struct ImeTextStoreBufsRaw
{
    uint8         m_pad00[0x78];
    ImeBufEntry94 m_aComp78[2]; // +0x78 (entry0 len at +0xF8)
    ImeBufEntry94 m_aCand1A0[2];// +0x1A0 (entry0 len at +0x220)
    uint8         m_pad2C8[0x17F2 - 0x2C8];
    uint8         m_nActiveIdx17F2; // +0x17F2
};

struct InputStackCtxItem
{
    uint8 m_pad00[0x08];
    uint8 m_bEnabled08; // +0x08
};

struct InputStackSysQuery
{
    uint8               m_pad00[0x08];
    InputStackCtxItem** m_ppItems08; // +0x08
    uint8               m_pad10[0x10];
    int32               m_nCount20;  // +0x20
};

struct MatQueueF2
{
    void (*m_pfn)(void*, uint16, float, float); // +0x00
    void*  m_pObj08; // +0x08
    uint16 m_uIdx10; // +0x10
    uint16 m_pad12;
    float  m_f14;    // +0x14
    float  m_f18;    // +0x18
};

struct MatQueueF3
{
    void (*m_pfn)(void*, float, float, float); // +0x00
    void* m_pObj08; // +0x08
    float m_f10;    // +0x10
    float m_f14;    // +0x14
    float m_f18;    // +0x18
};

struct MatQueueF3Idx
{
    void (*m_pfn)(void*, uint16, float, float, float); // +0x00
    void*  m_pObj08; // +0x08
    uint16 m_uIdx10; // +0x10
    uint16 m_pad12;
    float  m_f14;    // +0x14
    float  m_f18;    // +0x18
    float  m_f1C;    // +0x1C
};

struct MatQueueStreamRaw
{
    uint8  m_pad00[0x08];
    uint8* m_pBuf08;  // +0x08
    uint32 m_pad10;
    uint32 m_nRead14; // +0x14
};

struct ConVarWrapRaw
{
    uint8 m_pad00[0x08];
    struct Inner { uint8 pad[0x6C]; int32 val; }* m_pInner08; // +0x08
};

struct VoiceEncoderSpeexRaw
{
    uint8          m_pad00[0x10];
    ISpeexCodec50* m_pEnc10; // +0x10
    ISpeexCodec50* m_pDec18; // +0x18
};

struct FileInnerSize
{
    uint8 m_pad00[0x18];
    int64 m_nSize18; // +0x18
};

struct FileHandleSize
{
    uint8          m_pad00[0x10];
    FileInnerSize* m_pInner10;   // +0x10
    int32          m_nPackIdx18; // +0x18
    uint8          m_pad1C[0x0C];
    int64          m_nPackSize28;// +0x28
    uint8          m_pad30[0x38];
    int64          m_nStdSize68; // +0x68
    uint8          m_pad70[0x08];
    void*          m_pStdFile78; // +0x78
};

struct MatChannelSlot44
{
    uint8 m_pad00[0x20];
    float m_flVal20; // +0x20
    uint8 m_pad24[0x08];
};
static_assert(sizeof(MatChannelSlot44) == 0x2C, "MatChannelSlot44 size");

struct VpkMountEntry
{
    uint8 m_pad00[0x238];
    int32 m_nVersion238; // +0x238
};

struct FileSystemVpkMounts
{
    uint8           m_pad00[0x298];
    VpkMountEntry** m_ppMounts298; // +0x298
};

struct MatVideoModeReq
{
    uint8  m_pad00[0x20];
    uint32 m_nMode20; // +0x20
    uint32 m_nVal24;  // +0x24
    uint8  m_pad28[6];
    uint8  m_bFlag2E; // +0x2E
};

extern "C" void* g_pMaterialRegistry;
extern "C" int32 g_nMaterialThreadMode;
extern "C" int32 g_nRenderFlushFlag;
extern "C" bool  g_bMaterialRefreshEnabled;
extern "C" MatConfigBlock56 g_MatCurrentConfig;
extern "C" void* g_SVC_PersistVar_Vtable;
extern "C" IShaderDevice138* g_pShaderDevice138;
extern "C" MatVideoConfig52 g_MatVideoConfigGlobal;
extern "C" IShaderFlag80* g_pShaderFlag80;
extern "C" int32 g_aMatChannelIds[32];
extern "C" MatChannelSlot44 g_aMatChannelSlots[32];

// ============================================================================
// MaterialSystem, ColorCorrection & Persistence Operations
// ============================================================================

// @decomp va=0x1403a8410 symbol=CColorCorrectionSystem_EnableColorCorrection status=cleaned name=CColorCorrectionSystem::EnableColorCorrection subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CColorCorrectionSystem_EnableColorCorrection(CColorCorrectionSystem* self, bool bEnable)
{
    self->m_bEnabled = bEnable;
}

// @decomp va=0x1403a8f60 symbol=CColorCorrectionSystem_SetColorCorrectionDesaturationExclusionDisabled status=cleaned name=CColorCorrectionSystem::SetColorCorrectionDesaturationExclusionDisabled subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CColorCorrectionSystem_SetColorCorrectionDesaturationExclusionDisabled(CColorCorrectionSystem* self)
{
    self->m_bExclusionEnabled = false;
}

// @decomp va=0x1403b4180 symbol=CHudElement_GetName status=cleaned name=CHudElement::GetName subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* CHudElement_GetName(const CHudElementRaw* self)
{
    return self->m_pszName;
}

// @decomp va=0x1403adf10 symbol=CMaterial_DtorUnregister status=cleaned name=CMaterial::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_DtorUnregister(CMaterialRaw* self)
{
    uint16 id = self->m_nId;
    Material_PreDestruct(self);
    Material_UnregisterId(g_pMaterialRegistry, &id);
}

// @decomp va=0x1403b5ad0 symbol=CMaterialSubRect_DtorUnregister status=cleaned name=CMaterialSubRect::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_DtorUnregister(CMaterialSubRectRaw* self)
{
    uint16 id = self->m_nId;
    Material_PreDestruct(self);
    Material_UnregisterId(g_pMaterialRegistry, &id);
}

// @decomp va=0x1403aec90 symbol=CMaterial_HasShaderRef status=cleaned name=CMaterial::vfunc_31 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CMaterial_HasShaderRef(CMaterialRaw* self)
{
    if ((self->m_nFlags26 & 0x18) == 0)
        Material_RefreshInternal(self, 0, 0, 0);
    return self->m_nShaderRef > 0;
}

// @decomp va=0x1403adf90 symbol=CMaterial_vfunc7 status=cleaned name=CMaterial::vfunc_7 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CMaterial_vfunc7(CMaterialRaw* self)
{
    Material_ReleaseProxy(self);
    if (self->m_pProxy)
        return reinterpret_cast<IMaterialProxy*>(self->m_pProxy)->GetStatus();
    return 1;
}

// @decomp va=0x1403adea0 symbol=CMaterial_vfunc82 status=cleaned name=CMaterial::vfunc_82 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc82(CMaterialRaw* self)
{
    if (g_nMaterialThreadMode < 2 && g_bMaterialRefreshEnabled)
    {
        Material_FlushState(self);
        Material_ReleaseProxy(self);
    }
}

// @decomp va=0x1403bd440 symbol=CMaterialSystem_vfunc140 status=cleaned name=CMaterialSystem::vfunc_140 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CMaterialSystem_vfunc140(CMaterialSystemRaw* self, bool bNew)
{
    bool bOld = self->m_bFlag9F6;
    self->m_bFlag9F6 = bNew;
    if (bOld && !bNew)
    {
        g_nRenderFlushFlag = 1;
        MaterialSystem_FlushRenderThread();
    }
    return bOld;
}

// @decomp va=0x1403b6860 symbol=CMaterialSubRect_vfunc109 status=cleaned name=CMaterialSubRect::vfunc_109 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* CMaterialSubRect_vfunc109(CMaterialSubRectRaw* self, int16 idx)
{
    if (idx < 1000)
        return self->m_pParentMat->GetNameAt368(idx);
    uint16 strOff = self->m_pParams40[idx - 1000].m_nOffset;
    return reinterpret_cast<const char*>(self->m_pStringBase + strOff);
}

// @decomp va=0x1403bd310 symbol=CMaterialSystem_SetConfigFlag status=cleaned name=CMaterialSystem::vfunc_61 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_SetConfigFlag(void* self, uint8 bFlag)
{
    MatConfigBlock56 cfg = g_MatCurrentConfig;
    cfg.m_bFlag2D = bFlag;
    CMaterialSystem_UpdateConfig49(self, &cfg);
}

// @decomp va=0x1403abd20 symbol=Material_ReleaseShaderResources status=cleaned name=Material_ReleaseShaderResources subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_ReleaseShaderResources(MaterialReleaseObj* self)
{
    if (!self->m_pShader10)
        return;
    --self->m_pShader10->m_nRef10;
    if (self->m_pShader10->m_nRef10 == 0 && self->m_pShader10->m_pChunk08)
    {
        Mat_ReleaseShaderChunk(self->m_pShader10->m_pChunk08);
        self->m_pShader10->m_pChunk08 = nullptr;
    }
    if (self->m_pChunk78)
    {
        Mat_ReleaseShaderChunk(self->m_pChunk78);
        self->m_pChunk78 = nullptr;
    }
}

// @decomp va=0x140361000 symbol=Persist_SendIntVar status=cleaned name=Persist_SendIntVar subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Persist_SendIntVar(void* cl, uint64 key, int32 val)
{
    SVC_PersistVarMsg msg;
    msg.m_pVtable = &g_SVC_PersistVar_Vtable;
    msg.m_bReliable = 1;
    msg.m_pNetChan = nullptr;
    msg.m_nGroup = 2;
    msg.m_nKey = key;
    msg.m_nType = 1;
    msg.m_Val.m_i32 = val;
    CClient_SendNetMsgEx(cl, &msg, false, true, false);
}

// @decomp va=0x140361060 symbol=Persist_SendFloatVar status=cleaned name=Persist_SendFloatVar subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Persist_SendFloatVar(void* cl, uint64 key, float val)
{
    SVC_PersistVarMsg msg;
    msg.m_pVtable = &g_SVC_PersistVar_Vtable;
    msg.m_bReliable = 1;
    msg.m_pNetChan = nullptr;
    msg.m_nGroup = 2;
    msg.m_nKey = key;
    msg.m_nType = 2;
    msg.m_Val.m_f32 = val;
    CClient_SendNetMsgEx(cl, &msg, false, true, false);
}

// @decomp va=0x1403610c0 symbol=Persist_SendStringVar status=cleaned name=Persist_SendStringVar subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Persist_SendStringVar(void* cl, uint64 key, const char* val)
{
    SVC_PersistVarMsg msg;
    msg.m_pVtable = &g_SVC_PersistVar_Vtable;
    msg.m_bReliable = 1;
    msg.m_pNetChan = nullptr;
    msg.m_nGroup = 2;
    msg.m_nKey = key;
    msg.m_nType = 3;
    msg.m_Val.m_str = val;
    CClient_SendNetMsgEx(cl, &msg, false, true, false);
}

// @decomp va=0x140361120 symbol=Persist_SendEnumVar status=cleaned name=Persist_SendEnumVar subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Persist_SendEnumVar(void* cl, uint64 key, uint8 val)
{
    SVC_PersistVarMsg msg;
    msg.m_pVtable = &g_SVC_PersistVar_Vtable;
    msg.m_bReliable = 1;
    msg.m_pNetChan = nullptr;
    msg.m_nGroup = 2;
    msg.m_nKey = key;
    msg.m_nType = 4;
    msg.m_Val.m_u8 = val;
    CClient_SendNetMsgEx(cl, &msg, false, true, false);
}

// @decomp va=0x1403bec80 symbol=CMaterialSystem_ReloadVideoConfig status=cleaned name=CMaterialSystem::vfunc_27 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_ReloadVideoConfig(CMaterialSystemRaw* self, bool bFlag)
{
    if (g_pShaderDevice138 && g_pShaderDevice138->IsActive138())
    {
        if (g_nMaterialThreadMode == 1)
        {
            g_nRenderFlushFlag = 1;
            MaterialSystem_FlushRenderThread();
            self->m_bFlag9F5 = true;
        }
        g_pShaderDevice138->FlushDevice140();
    }
    MatVideoConfig52 cfg = g_MatVideoConfigGlobal;
    if (g_pShaderDevice138)
        CMaterialSystem_UpdateVideoConfig(&cfg);
    CMaterialSystem_ApplyConfig28(self, &cfg, bFlag);
}

// ============================================================================
// FileSystem, VPK & MaterialSystem Operations
// ============================================================================

// @decomp va=0x1403bd710 symbol=CMaterialSystem_FlushThreaded status=cleaned name=CMaterialSystem::vfunc_141 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_FlushThreaded(CMaterialSystemRaw* self)
{
    if (g_nMaterialThreadMode == 1)
    {
        g_nRenderFlushFlag = 1;
        MaterialSystem_FlushRenderThread();
        self->m_bFlag9F5 = true;
    }
}

// @decomp va=0x1403ba2c0 symbol=CMaterialSystem_RemoveMaterial status=cleaned name=CMaterialSystem::vfunc_184 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_RemoveMaterial(CMaterialSystemRaw* self, IMaterialDestroy4B8* mat)
{
    MatDict_RemoveMat(self->m_Dict3D0, mat);
    if (mat)
        mat->Release4B8(1);
}

#pragma float_control(precise, off)

// @decomp va=0x140368a80 symbol=Pak_GetBucketTier status=cleaned name=Pak_GetBucketTier subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 Pak_GetBucketTier(uint32 val)
{
    uint32 limits[7] = { 2000, 2500, 0, 4000, 6000, 8000, 0xFFFFFFFFu };
    for (uint32 i = 0; i < 7; ++i)
    {
        if (val < limits[i])
            return i;
    }
    return 0;
}

// ============================================================================
// RPak, FileSystem & MaterialSystem Streaming Operations
// ============================================================================

#include <intrin.h>

extern "C" void Pak_ResolveAssetHeader(void* pakFile, void* assetEntry, uint32 assetIdx, uint32 pageIdx);
extern "C" void Pak_LinkDependency(void* slot64, void* assetPtr, void* pSlotState, void* pDepTable, void* zero5);
extern "C" void Pak_FinalizeAssetBind(void* pakFile, void* assetEntry);
extern "C" void RTech_ClearStreamTable(void* inner, uint32 count);
extern "C" void FS_NotifyFileLock(void* fs, size_t size, void* stdFile, bool bEnter);
extern "C" void MatSys_PreFlush3DF090();
extern "C" void MatSys_RebuildAll3BA670();
extern "C" void CBaseFileSystem_OpenInternal260(void* self, void* arg2, void* arg3, void* arg4, void* arg5);
extern "C" bool MatSys_CheckFeature416C50(void* arg, int32 zero);
extern "C" void MatSys_QueueCommand1E97E0(void* queue, void** pArg);

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

class IFileSystemWrite398
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5) VPAD16(6)
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0;
    virtual int64 WriteStd398(const void* data, size_t size, void* stdFile) = 0; // slot 115 = +0x398
};

class IBaseFSOpen328
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5)
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0;
    virtual void* OpenEx328(const char* name, int32 zero, const char* pathId, void* arg5) = 0; // slot 101 = +0x328
};

class IMatQueuedCtx48
{
public:
    VPAD4(0) VPAD4(1)
    virtual void v8() = 0;
    virtual void EndFrame48(int32 a, void* b, int32 c, int32 d) = 0; // slot 9 = +0x48
};

#undef VPAD16
#undef VPAD4

struct PakFileRelationsRaw
{
    uint8   m_pad00[0x580];
    uint32* m_pAssetIndices580; // +0x580
};

struct PakAssetSlot32
{
    uint64 m_uState00; // +0x00
    uint32 m_nDepIdx08;// +0x08
    uint32 m_pad0C[5];
};
static_assert(sizeof(PakAssetSlot32) == 0x20, "PakAssetSlot32 size");

struct PakDepEntry24
{
    void*  m_pDep00;
    uint64 m_u08;
    uint64 m_u10;
};
static_assert(sizeof(PakDepEntry24) == 0x18, "PakDepEntry24 size");

struct PakGlobalTableRaw
{
    uint8          m_aPageSlots00[0x1000];     // 64B slots at +0x0000
    PakAssetSlot32 m_aAssets1000[0x40000];     // +0x1000..+0x801000
    PakDepEntry24  m_aDepTable801000[1];       // +0x801000
};

#pragma pack(push, 4)
struct RTechStreamStateRaw
{
    uint32 m_nState00;       // +0x00
    uint8  m_aInner04[0x54C];// +0x04
    uint32 m_nMode550;       // +0x550
    uint32 m_pad554;
    uint64 m_u558;           // +0x558
    uint64 m_u560;           // +0x560
    uint64 m_u568;           // +0x568
    uint64 m_u570;           // +0x570
    uint8  m_b578;           // +0x578
    uint8  m_pad579[7];
    uint64 m_u580;           // +0x580
    uint64 m_u588;           // +0x588
    uint32 m_pad590;
    uint32 m_nTableCount594; // +0x594
    uint8  m_pad598[0x10];
    uint32 m_n5A8;           // +0x5A8
    uint8  m_pad5AC[0x497C];
    uint32 m_n4F28;          // +0x4F28
    uint64 m_u4F2C;          // +0x4F2C
    uint64 m_u4F34;          // +0x4F34
    uint8  m_pad4F3C[0x3C];
    uint32 m_n4F78;          // +0x4F78
    uint8  m_pad4F7C[0x38];
    uint32 m_n4FB4;          // +0x4FB4
    uint64 m_u4FB8;          // +0x4FB8
    uint64 m_u4FC0;          // +0x4FC0
    uint64 m_u4FC8;          // +0x4FC8
};
#pragma pack(pop)

struct FileHandleWriteRaw
{
    uint8                m_pad00[0x78];
    void*                m_pStdFile78; // +0x78
    IFileSystemWrite398* m_pOwner80;   // +0x80
};

struct CZipRaw
{
    uint8  m_pad00[0x0C];
    uint32 m_nFileCount0C; // +0x0C
    bool   m_bOpen10;      // +0x10
};

struct AsyncIOStateRaw
{
    uint8 m_pad00[0xC8];
    int32 m_nActiveC8; // +0xC8
};

struct SearchPathTableRaw
{
    uint8  m_pad00[0xC0];
    uint8* m_pEntriesC0; // +0xC0, stride 0x218
};

struct SearchPathOrderEntry
{
    uint8  m_pad00[0x08];
    uint32 m_uOrder08; // +0x08
};

struct FileSystemMountTable
{
    uint8  m_pad00[0x298];
    void** m_ppMounts298; // +0x298
    uint8  m_pad2A0[0x10];
    int32  m_nMountCount2B0; // +0x2B0
};

struct AsyncFileOpRaw
{
    uint8 m_pad00[0x10];
    void* m_pPath10; // +0x10
    void* m_pHandle18; // +0x18
    struct OpsVtbl { void* v0; void* (*Open08)(void*); }* m_pOps20; // +0x20
};

struct ConVarInt6CPak
{
    uint8 m_pad00[0x6C];
    int32 m_nValue6C;
};

extern "C" PakGlobalTableRaw g_PakGlobalTable;
extern "C" uint32 g_nMatSysActiveSlot;
extern "C" uint64 g_aMatSysSlotHandles[64];
extern "C" ConVarInt6CPak* g_pInputEnableCvar;
extern "C" void* g_pInputActiveHandle;

// @decomp va=0x1403695c0 symbol=RTech_ResetStreamContext status=cleaned name=RTech_ResetStreamContext subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RTech_ResetStreamContext(RTechStreamStateRaw* self)
{
    RTech_ClearStreamTable(self->m_aInner04, self->m_nTableCount594);
    self->m_nMode550 = 1;
    self->m_nState00 = 0;
    self->m_u4F2C = 0;
    self->m_u4F34 = 0;
    self->m_n4F28 = 0;
    self->m_u558 = 0;
    self->m_u560 = 0;
    self->m_u568 = 0;
    self->m_u570 = 0;
    self->m_b578 = 0;
    self->m_n5A8 = 0;
    self->m_u580 = 0;
    self->m_u588 = 0;
    self->m_n4F78 = 0;
    self->m_n4FB4 = 0;
    self->m_u4FC0 = 0;
    self->m_u4FC8 = 0;
    self->m_u4FB8 = 1;
}

// @decomp va=0x14038cff0 symbol=CFileHandle_WriteLocked status=cleaned name=CFileHandle_WriteLocked subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int64 CFileHandle_WriteLocked(FileHandleWriteRaw* self, const void* data, size_t size)
{
    if (!self->m_pStdFile78)
        return 0;
    FS_NotifyFileLock(self->m_pOwner80, size, self->m_pStdFile78, true);
    int64 written = self->m_pOwner80->WriteStd398(data, size, self->m_pStdFile78);
    FS_NotifyFileLock(self->m_pOwner80, size, self->m_pStdFile78, false);
    return written;
}

// @decomp va=0x1403ba760 symbol=MatSys_FlushAndRebuild status=cleaned name=MatSys_FlushAndRebuild subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatSys_FlushAndRebuild()
{
    MatSys_PreFlush3DF090();
    MatSys_RebuildAll3BA670();
}

// @decomp va=0x140380240 symbol=CBaseFileSystem_vfunc19 status=cleaned name=CBaseFileSystem::vfunc_19 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_vfunc19(void* self, void* a, void* b, void* c)
{
    CBaseFileSystem_OpenInternal260(self, a, a, c, b);
}

// @decomp va=0x1403bd520 symbol=CMaterialSystem_vfunc146 status=cleaned name=CMaterialSystem::vfunc_146 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 CMaterialSystem_vfunc146(void* self, void* arg)
{
    return MatSys_CheckFeature416C50(arg, 0);
}

// @decomp va=0x1403bd650 symbol=CMaterialSystem_vfunc36 status=cleaned name=CMaterialSystem::vfunc_36 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint64 CMaterialSystem_vfunc36()
{
    return g_aMatSysSlotHandles[g_nMatSysActiveSlot] >> 20;
}

// @decomp va=0x14038aee0 symbol=CBaseFileSystem_IsSearchPathPack status=cleaned name=CBaseFileSystem::vfunc_34 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CBaseFileSystem_IsSearchPathPack(const SearchPathTableRaw* self, uint16 idx)
{
    uint32 flags = *reinterpret_cast<const uint32*>(self->m_pEntriesC0 + (uint64)idx * 0x218);
    return (flags >> 4) & 1;
}

// @decomp va=0x14038b840 symbol=CBaseFileSystem_OpenWithPathID status=cleaned name=CBaseFileSystem::vfunc_39 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CBaseFileSystem_OpenWithPathID(IBaseFSOpen328* self, const char* name, const char* pathId, void* arg)
{
    return self->OpenEx328(name, 0, pathId, arg);
}

// @decomp va=0x140383820 symbol=CBaseFileSystem_GetMountByIndex status=cleaned name=CBaseFileSystem::vfunc_75 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CBaseFileSystem_GetMountByIndex(const FileSystemMountTable* self, int32 idx)
{
    if (idx < 0 || idx >= self->m_nMountCount2B0)
        return nullptr;
    return self->m_ppMounts298[idx];
}

// @decomp va=0x1403b6f70 symbol=CMatQueuedRenderContext_vfunc8 status=cleaned name=CMatQueuedRenderContext::vfunc_8 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc8(IMatQueuedCtx48* self, void* arg)
{
    self->EndFrame48(0, arg, 0, 0);
}

// @decomp va=0x1403bdc20 symbol=CMaterialSystem_vfunc77 status=cleaned name=CMaterialSystem::vfunc_77 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc77(uint8* self, void* arg)
{
    MatSys_QueueCommand1E97E0(self + 0x920, &arg);
}
