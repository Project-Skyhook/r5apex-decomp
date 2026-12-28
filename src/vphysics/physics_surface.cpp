// VPhysics surface properties, ConVar, event system, VTF texture, and client proxy helpers

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// External runtime / engine interfaces & symbols
// ---------------------------------------------------------------------------

struct CSurface;
struct Vector3
{
    f32 x;
    f32 y;
    f32 z;
};

class IPhysicsSurfacePropsVTable
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual CSurface* GetSurfaceData(s32 surfaceDataIndex) = 0;
};

class IEventCallback
{
public:
    virtual void Slot0() = 0;
    virtual void Release() = 0;
};

class IVTFTextureVTable
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual bool UnserializeEx(void* buf, bool bHeaderOnly, s32 nSkipMipLevels, s32 nFlags, bool bForce, bool bFlag, s32 nExtra) = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void ReleaseImageMemory(bool bKeep) = 0;
};

class IClientAnimEntity
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual void Slot65() = 0;
    virtual void Slot66() = 0;
    virtual void Slot67() = 0;
    virtual void Slot68() = 0;
    virtual void Slot69() = 0;
    virtual void Slot70() = 0;
    virtual void Slot71() = 0;
    virtual void Slot72() = 0;
    virtual void Slot73() = 0;
    virtual void Slot74() = 0;
    virtual void Slot75() = 0;
    virtual void Slot76() = 0;
    virtual void Slot77() = 0;
    virtual void Slot78() = 0;
    virtual void Slot79() = 0;
    virtual void Slot80() = 0;
    virtual void Slot81() = 0;
    virtual void Slot82() = 0;
    virtual void Slot83() = 0;
    virtual void Slot84() = 0;
    virtual void Slot85() = 0;
    virtual void Slot86() = 0;
    virtual void Slot87() = 0;
    virtual void Slot88() = 0;
    virtual void Slot89() = 0;
    virtual void Slot90() = 0;
    virtual void Slot91() = 0;
    virtual void Slot92() = 0;
    virtual void Slot93() = 0;
    virtual void Slot94() = 0;
    virtual void Slot95() = 0;
    virtual void Slot96() = 0;
    virtual void Slot97() = 0;
    virtual void Slot98() = 0;
    virtual void Slot99() = 0;
    virtual void Slot100() = 0;
    virtual void Slot101() = 0;
    virtual void Slot102() = 0;
    virtual void Slot103() = 0;
    virtual void Slot104() = 0;
    virtual void Slot105() = 0;
    virtual void Slot106() = 0;
    virtual void Slot107() = 0;
    virtual void Slot108() = 0;
    virtual void Slot109() = 0;
    virtual void Slot110() = 0;
    virtual void Slot111() = 0;
    virtual void Slot112() = 0;
    virtual void Slot113() = 0;
    virtual f32 GetTextureAnimationStartTime() = 0;
    virtual void TextureAnimationWrapped() = 0;
};

class IClientUnknownVTable
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual IClientAnimEntity* GetBaseEntity() = 0;
};

class IClientRenderableVTable
{
public:
    virtual void Slot0() = 0;
    virtual IClientUnknownVTable* GetIClientUnknown() = 0;
};

class IMaterialProxyVTable
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void* ScalarDtor(u32 flags) = 0;
};

class IClientEntityModelSlot
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual s32 GetModelIndex() = 0;
};

struct CEntityListEntry
{
    void* pEntity;
    u32 nSerialNumber;
    u32 _pad0C;
    u64 _pad10;
    u64 _pad18;
};
static_assert(sizeof(CEntityListEntry) == 0x20, "CEntityListEntry size");

class IMaterialRefCount
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void DecrementReferenceCount() = 0;
};

struct CGamepadPanelObj
{
    void* vftable;
    u8 _pad08[0x278];
    IMaterialRefCount* m_pMaterial;
    bool m_bKeepMaterial;
};

extern "C" {
    void Physics_OperatorDelete(void* ptr, size_t size);
    const char* CUtlSymbolTable_String(void* table, const u16* sym);
    s32 CCvar_QueuedSet_AddToTail(void* vec);
    void EventQueue_Dispatch14(void* target, void* ev, void* cb);
    void EventQueue_Dispatch12(void* target, void* a, void* b, void* cb);
    void* CVTFTexture_FindResource(void* self, u32 tag);
    s32 CVTFTexture_ComputeImageOffset(void* self, s32 frame, s32 face, s32 slice, s32 mipLevel);
    void C_Player_GetEyePosition(void* self, Vector3* pOut);
    void C_Player_GetEyeAngles(void* self, Vector3* pOut);
    void C_Player_GetAimVector(void* self, Vector3* pOut);
    void* GetHudParentPanel();
    void HudPanel_InitNamed(void* parent, const char* name);
    void HudPanel_Dtor(void* self);
    void CAnimatedEntityTextureProxy_OnBind(void* self, void* pEntity);

    extern u8 g_SurfaceSymbolTable[];
    extern void* g_pPanelMaterialSystem;
    extern Vector3 g_vecDefaultOrigin;

    extern void* g_IPhysicsSurfaceProps_vftable;
    extern void* g_IVP_Material_vftable_surf;
    extern void* g_IVP_Material_Manager_vftable_surf;
    extern void* g_IVPhysicsKeyParser_vftable;
    extern void* g_ICVarIteratorInternal_vftable;
    extern void* g_IVTFTexture_vftable;
    extern void* g_IClientRenderable_vftable;
    extern void* g_IClientNetworkable_vftable;
    extern void* g_IMaterialProxy_vftable;
    extern void* g_IEffectsList_vftable;
    extern void* g_GamepadCurvePanel_vftable;
    extern void* g_GamepadDeadzonesPanel_vftable;
}

// ---------------------------------------------------------------------------
// Structures
// ---------------------------------------------------------------------------

struct CSurface
{
    void** vftable;
    u8 _pad08[0x08];
    u16 m_nameSym;
    u8 _pad12[0x66];
};

struct CPhysicsSurfaceProps
{
    void** vftable;
    u8 m_SymbolTable[0x68];
    CSurface* m_pProps;
    u8 _pad78[0x10];
    s32 m_nPropCount;
    u8 _pad8C[0x3C];
    u16 m_worldMaterialRemap[128];
};

struct CIVPMaterialManager
{
    void** vftable;
    u8 _pad08[0x08];
    IPhysicsSurfacePropsVTable* m_pProps;
    u16 m_remapTable[128];
};

struct CVarIterNode
{
    u8 _pad00[0x10];
    CVarIterNode* pNext;
    CVarIterNode* pPrev;
};

struct CCVarIteratorInternal
{
    void** vftable;
    u8 _pad08[0x10];
    s32 m_nBucket;
    u32 _pad1C;
    CVarIterNode* m_pNode;
};

struct CVarQueuedSetEntry
{
    void* pConVar;
    s32 type;
    union
    {
        s32 intVal;
        struct
        {
            s32 _pad;
            f32 floatVal;
        };
    };
    u8 _pad14[0x24];
};

struct CCvarObj
{
    void** vftable;
    u8 _pad08[0x128];
    CVarQueuedSetEntry* m_pQueuedSets;
};

struct CVTFTextureObj
{
    void** vftable;
    u8 _pad08[0x08];
    s32 m_nWidth;
    s32 m_nHeight;
    s32 m_nDepth;
    s32 m_nMipCount;
    s32 m_nFormat;
    u8 _pad24[0x08];
    u32 m_nImageSize;
    u8 _pad30[0x08];
    u8* m_pImageData;
    u8 _pad40[0x50];
    f32 m_flBumpScale;
    f32 m_flReflectivity;
};

struct CAnimatedProxyObj
{
    void* vftable;
    void* m_pAnimatedTextureVar;
    s32 m_nFrameIndex;
    u32 _pad14;
    u64 _pad18;
    f32 m_flTimeOffset;
};

struct CResourcePrecacher
{
    u8 _pad00[0x18];
    void (__fastcall* m_pfnCache)(void* resource, bool bLoad);
};

// ---------------------------------------------------------------------------
// CPhysicsSurfaceProps / CSurface / CIVPMaterialManager
// ---------------------------------------------------------------------------

// @decomp va=0x14058f6b0 symbol=IPhysicsSurfaceProps_ScalarDtor status=cleaned name=IPhysicsSurfaceProps::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IPhysicsSurfaceProps_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IPhysicsSurfaceProps_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x14058f6e0 symbol=CSurface_ScalarDtor status=cleaned name=CSurface::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* CSurface_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVP_Material_vftable_surf;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, sizeof(CSurface));
    }
    return self;
}

// @decomp va=0x14058f710 symbol=CPhysicsSurfaceProps_RemapIndex status=cleaned name=CPhysicsSurfaceProps::vfunc_14 subsys=physics
extern "C" DECOMP_NOINLINE s32 CPhysicsSurfaceProps_RemapIndex(CPhysicsSurfaceProps* self, s32 index)
{
    if (index > 127)
        return index;
    return self->m_worldMaterialRemap[index];
}

// @decomp va=0x14058f740 symbol=CSurface_GetName status=cleaned name=CSurface::vfunc_6 subsys=physics
extern "C" DECOMP_NOINLINE const char* CSurface_GetName(CSurface* self)
{
    u16 sym = self->m_nameSym;
    return CUtlSymbolTable_String(g_SurfaceSymbolTable, &sym);
}

// @decomp va=0x140591480 symbol=CPhysicsSurfaceProps_SetWorldMaterialIndexTable status=cleaned name=CPhysicsSurfaceProps::vfunc_9 subsys=physics
extern "C" DECOMP_NOINLINE void CPhysicsSurfaceProps_SetWorldMaterialIndexTable(CPhysicsSurfaceProps* self, const s32* pMapArray, s32 mapSize)
{
    s32 count = (mapSize <= 128) ? mapSize : 128;
    for (s32 i = 0; i < count; ++i)
    {
        self->m_worldMaterialRemap[i] = static_cast<u16>(pMapArray[i]);
    }
}

// @decomp va=0x1405914c0 symbol=CIVPMaterialManager_ScalarDtor status=cleaned name=CIVPMaterialManager::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* CIVPMaterialManager_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVP_Material_Manager_vftable_surf;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x118);
    }
    return self;
}

// @decomp va=0x1405914f0 symbol=CIVPMaterialManager_GetMaterial status=cleaned name=CIVPMaterialManager::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE CSurface* CIVPMaterialManager_GetMaterial(CIVPMaterialManager* self, void* a2, void* a3, s32 index)
{
    (void)a2;
    (void)a3;
    if (index <= 127)
    {
        index = self->m_remapTable[index];
    }
    CSurface* pMat = self->m_pProps->GetSurfaceData(index);
    if (!pMat)
    {
        return self->m_pProps->GetSurfaceData(0);
    }
    return pMat;
}

// ---------------------------------------------------------------------------
// IVPhysicsKeyParser / CVPhysicsParse / CVPhysicsPackedParser
// ---------------------------------------------------------------------------

// @decomp va=0x1405933a0 symbol=IVPhysicsKeyParser_ScalarDtor status=cleaned name=IVPhysicsKeyParser::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IVPhysicsKeyParser_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVPhysicsKeyParser_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x1405933e0 symbol=CVPhysicsParse_ScalarDtor status=cleaned name=CVPhysicsParse::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* CVPhysicsParse_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVPhysicsKeyParser_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x410);
    }
    return self;
}

// @decomp va=0x140595b20 symbol=CVPhysicsPackedParser_ScalarDtor status=cleaned name=CVPhysicsPackedParser::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* CVPhysicsPackedParser_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVPhysicsKeyParser_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x30);
    }
    return self;
}

// ---------------------------------------------------------------------------
// CCvar / CEventSystem
// ---------------------------------------------------------------------------

// @decomp va=0x1405979d0 symbol=ICVarIteratorInternal_ScalarDtor status=cleaned name=ICvar::ICVarIteratorInternal::vfunc_4 subsys=physics
extern "C" DECOMP_NOINLINE void* ICVarIteratorInternal_ScalarDtor(void** self, u32 flags)
{
    *self = &g_ICVarIteratorInternal_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x140597a90 symbol=CCVarIteratorInternal_ScalarDtor status=cleaned name=CCvar::CCVarIteratorInternal::vfunc_4 subsys=physics
extern "C" DECOMP_NOINLINE void* CCVarIteratorInternal_ScalarDtor(void** self, u32 flags)
{
    *self = &g_ICVarIteratorInternal_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x28);
    }
    return self;
}

// @decomp va=0x140597bd0 symbol=CCVarIteratorInternal_IsValid status=cleaned name=CCvar::CCVarIteratorInternal::vfunc_2 subsys=physics
extern "C" DECOMP_NOINLINE bool CCVarIteratorInternal_IsValid(CCVarIteratorInternal* self)
{
    CVarIterNode* pNode;
    if (self->m_nBucket < 0 || !(pNode = self->m_pNode))
        return false;
    if (pNode->pNext != pNode || pNode->pPrev == pNode)
        return true;
    return false;
}

// @decomp va=0x140598940 symbol=CCvar_QueueMaterialThreadSetValueInt status=cleaned name=CCvar::QueueMaterialThreadSetValue_Int subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_QueueMaterialThreadSetValueInt(CCvarObj* self, void* pConVar, s32 nValue)
{
    s32 idx = CCvar_QueuedSet_AddToTail(&self->m_pQueuedSets);
    self->m_pQueuedSets[idx].pConVar = pConVar;
    self->m_pQueuedSets[idx].type = 1;
    self->m_pQueuedSets[idx].intVal = nValue;
}

// @decomp va=0x1405989a0 symbol=CCvar_QueueMaterialThreadSetValueFloat status=cleaned name=CCvar::QueueMaterialThreadSetValue_Float subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_QueueMaterialThreadSetValueFloat(CCvarObj* self, void* pConVar, f32 flValue)
{
    s32 idx = CCvar_QueuedSet_AddToTail(&self->m_pQueuedSets);
    self->m_pQueuedSets[idx].pConVar = pConVar;
    self->m_pQueuedSets[idx].type = 2;
    self->m_pQueuedSets[idx].floatVal = flValue;
}

// @decomp va=0x14059c0d0 symbol=CEventSystem_Dispatch14 status=cleaned name=CEventSystem::vfunc_14 subsys=physics
extern "C" DECOMP_NOINLINE void CEventSystem_Dispatch14(void* self, void* pTarget, void* pEvent, IEventCallback* pCallback)
{
    (void)self;
    if (pEvent && pTarget)
    {
        EventQueue_Dispatch14(pTarget, pEvent, pCallback);
    }
    pCallback->Release();
}

// @decomp va=0x14059c110 symbol=CEventSystem_Dispatch12 status=cleaned name=CEventSystem::vfunc_12 subsys=physics
extern "C" DECOMP_NOINLINE void CEventSystem_Dispatch12(void* self, void* pTarget, void* a3, void* a4, IEventCallback* pCallback)
{
    (void)self;
    if (pTarget)
    {
        EventQueue_Dispatch12(pTarget, a3, a4, pCallback);
    }
    pCallback->Release();
}

// ---------------------------------------------------------------------------
// CVTFTexture
// ---------------------------------------------------------------------------

// @decomp va=0x1405a0cd0 symbol=IVTFTexture_ScalarDtor status=cleaned name=IVTFTexture::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IVTFTexture_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IVTFTexture_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x1405a1550 symbol=CVTFTexture_SetBumpScale status=cleaned name=CVTFTexture::vfunc_56 subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_SetBumpScale(CVTFTextureObj* self, f32 bumpScale, f32 reflectivity)
{
    self->m_flBumpScale = bumpScale;
    self->m_flReflectivity = reflectivity;
}

// @decomp va=0x1405a1730 symbol=CVTFTexture_SetDimensions status=cleaned name=CVTFTexture::vfunc_60 subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_SetDimensions(CVTFTextureObj* self, s32 w, s32 h, s32 d, s32 fmt)
{
    self->m_nFormat = fmt;
    self->m_nWidth = w;
    self->m_nHeight = h;
    self->m_nDepth = d;
}

// @decomp va=0x1405a1e10 symbol=CVTFTexture_HasResource status=cleaned name=CVTFTexture::vfunc_8 subsys=physics
extern "C" DECOMP_NOINLINE bool CVTFTexture_HasResource(CVTFTextureObj* self, u32 tag)
{
    return CVTFTexture_FindResource(self, tag) != nullptr;
}

// @decomp va=0x1405a3350 symbol=CVTFTexture_ImageData status=cleaned name=CVTFTexture::vfunc_41 subsys=physics
extern "C" DECOMP_NOINLINE u8* CVTFTexture_ImageData(CVTFTextureObj* self, s32 frame, s32 face, s32 slice)
{
    s32 offset = CVTFTexture_ComputeImageOffset(self, frame, face, slice, self->m_nMipCount);
    return self->m_pImageData + offset;
}

// ---------------------------------------------------------------------------
// Client renderable / entity / proxy / precacher helpers
// ---------------------------------------------------------------------------

// @decomp va=0x1405a8370 symbol=IClientRenderable_ScalarDtor status=cleaned name=IClientRenderable::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IClientRenderable_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IClientRenderable_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x1405a83d0 symbol=IClientNetworkable_ScalarDtor status=cleaned name=IClientNetworkable::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IClientNetworkable_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IClientNetworkable_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x1405a9420 symbol=CBaseEntity_GetRenderGroup status=cleaned name=shared_vfunc_5a9420 subsys=physics
extern "C" DECOMP_NOINLINE u8 CBaseEntity_GetRenderGroup(const u8* self, u32* pOutParam)
{
    *pOutParam = *reinterpret_cast<const u32*>(self + 0x390);
    return self[0x38C];
}

// @decomp va=0x1405a9480 symbol=CBaseEntity_UpdateModelIndex status=cleaned name=shared_vfunc_5a9480 subsys=physics
extern "C" DECOMP_NOINLINE void CBaseEntity_UpdateModelIndex(u8* self)
{
    s32 idx = reinterpret_cast<IClientEntityModelSlot*>(self)->GetModelIndex();
    *reinterpret_cast<s32*>(self + 0x378) = idx;
}

// @decomp va=0x1405a9560 symbol=CBaseEntity_GetDefaultBounds status=cleaned name=shared_vfunc_5a9560 subsys=physics
extern "C" DECOMP_NOINLINE void CBaseEntity_GetDefaultBounds(void* self, Vector3* pOut)
{
    (void)self;
    pOut->x = g_vecDefaultOrigin.x;
    pOut->y = g_vecDefaultOrigin.y;
    pOut->z = g_vecDefaultOrigin.z;
}

// @decomp va=0x1405a9950 symbol=CBaseEntity_GetLeafHandle status=cleaned name=shared_vfunc_5a9950 subsys=physics
extern "C" DECOMP_NOINLINE u16 CBaseEntity_GetLeafHandle(const u8* self)
{
    if (self[0x731] != 0)
        return *reinterpret_cast<const u16*>(self + 0x732);
    return 0xFFFFu;
}

// @decomp va=0x1405aa0b0 symbol=C_Player_GetEyePositionWrap status=cleaned name=C_Player::vfunc_282 subsys=physics
extern "C" DECOMP_NOINLINE Vector3* C_Player_GetEyePositionWrap(void* self, Vector3* pOut)
{
    C_Player_GetEyePosition(self, pOut);
    return pOut;
}

// @decomp va=0x1405aa0d0 symbol=C_Player_GetEyeAnglesWrap status=cleaned name=C_Player::vfunc_284 subsys=physics
extern "C" DECOMP_NOINLINE Vector3* C_Player_GetEyeAnglesWrap(void* self, Vector3* pOut)
{
    C_Player_GetEyeAngles(self, pOut);
    return pOut;
}

// @decomp va=0x1405aa0f0 symbol=C_Player_GetAimVectorWrap status=cleaned name=C_Player::vfunc_285 subsys=physics
extern "C" DECOMP_NOINLINE Vector3* C_Player_GetAimVectorWrap(void* self, Vector3* pOut)
{
    C_Player_GetAimVector(self, pOut);
    return pOut;
}

// @decomp va=0x1405b2bd0 symbol=GamepadCurvePanel_Init status=cleaned name=GamepadCurvePanel::vfunc_35 subsys=physics
extern "C" DECOMP_NOINLINE void GamepadCurvePanel_Init()
{
    HudPanel_InitNamed(GetHudParentPanel(), "GamepadCurvePanel");
}

// @decomp va=0x1405b3180 symbol=GamepadCurvePanel_ScalarDtor status=cleaned name=GamepadCurvePanel::vfunc_37 subsys=physics
extern "C" DECOMP_NOINLINE void* GamepadCurvePanel_ScalarDtor(CGamepadPanelObj* self, u32 flags)
{
    self->vftable = &g_GamepadCurvePanel_vftable;
    if (self->m_pMaterial && g_pPanelMaterialSystem)
    {
        if (!self->m_bKeepMaterial)
        {
            self->m_pMaterial->DecrementReferenceCount();
        }
        self->m_pMaterial = nullptr;
    }
    HudPanel_Dtor(self);
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x290);
    }
    return self;
}

// @decomp va=0x1405b3400 symbol=GamepadDeadzonesPanel_Init status=cleaned name=GamepadDeadzonesPanel::vfunc_35 subsys=physics
extern "C" DECOMP_NOINLINE void GamepadDeadzonesPanel_Init()
{
    HudPanel_InitNamed(GetHudParentPanel(), "GamepadDeadzonesPanel");
}

// @decomp va=0x1405b3c60 symbol=GamepadDeadzonesPanel_ScalarDtor status=cleaned name=GamepadDeadzonesPanel::vfunc_37 subsys=physics
extern "C" DECOMP_NOINLINE void* GamepadDeadzonesPanel_ScalarDtor(CGamepadPanelObj* self, u32 flags)
{
    self->vftable = &g_GamepadDeadzonesPanel_vftable;
    if (self->m_pMaterial && g_pPanelMaterialSystem)
    {
        if (!self->m_bKeepMaterial)
        {
            self->m_pMaterial->DecrementReferenceCount();
        }
        self->m_pMaterial = nullptr;
    }
    HudPanel_Dtor(self);
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x290);
    }
    return self;
}

// @decomp va=0x1405b4290 symbol=IMaterialProxy_ScalarDtor status=cleaned name=IMaterialProxy::vfunc_5 subsys=physics
extern "C" DECOMP_NOINLINE void* IMaterialProxy_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IMaterialProxy_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}

// @decomp va=0x1405b42c0 symbol=IMaterialProxy_Release status=cleaned name=shared_vfunc_5b42c0 subsys=physics
extern "C" DECOMP_NOINLINE void IMaterialProxy_Release(IMaterialProxyVTable* self)
{
    if (self)
    {
        self->ScalarDtor(1);
    }
}

// @decomp va=0x1405b42e0 symbol=CAnimatedEntityTextureProxy_ScalarDtor status=cleaned name=CAnimatedEntityTextureProxy::vfunc_5 subsys=physics
extern "C" DECOMP_NOINLINE void* CAnimatedEntityTextureProxy_ScalarDtor(CAnimatedProxyObj* self, u32 flags)
{
    self->m_pAnimatedTextureVar = nullptr;
    self->vftable = &g_IMaterialProxy_vftable;
    self->m_nFrameIndex = -1;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x20);
    }
    return self;
}

// @decomp va=0x1405b4400 symbol=CAnimatedOffsetTextureProxy_ScalarDtor status=cleaned name=CAnimatedOffsetTextureProxy::vfunc_5 subsys=physics
extern "C" DECOMP_NOINLINE void* CAnimatedOffsetTextureProxy_ScalarDtor(CAnimatedProxyObj* self, u32 flags)
{
    self->m_pAnimatedTextureVar = nullptr;
    self->vftable = &g_IMaterialProxy_vftable;
    self->m_nFrameIndex = -1;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 0x28);
    }
    return self;
}

// @decomp va=0x1405b44a0 symbol=CAnimatedOffsetTextureProxy_OnBind status=cleaned name=CAnimatedOffsetTextureProxy::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE void CAnimatedOffsetTextureProxy_OnBind(CAnimatedProxyObj* self, IClientAnimEntity* pEntity)
{
    if (pEntity)
    {
        self->m_flTimeOffset = pEntity->GetTextureAnimationStartTime();
    }
    CAnimatedEntityTextureProxy_OnBind(self, pEntity);
}

// @decomp va=0x1405b4a60 symbol=IEffectsList_ScalarDtor status=cleaned name=IEffectsList::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void* IEffectsList_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IEffectsList_vftable;
    if (flags & 1)
    {
        Physics_OperatorDelete(self, 8);
    }
    return self;
}
