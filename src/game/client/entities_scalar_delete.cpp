// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_1405C4E40(void* self);
extern "C" void DestroyObject_1405C5A00(void* self);
extern "C" void DestroyObject_1405C6BB0(void* self);
extern "C" void DestroyObject_140A6CC10(void* self);
extern "C" void DestroyObject_1405CF100(void* self);
extern "C" void DestroyObject_1405D6800(void* self);
extern "C" void DestroyObject_140633970(void* self);
extern "C" void DestroyObject_1406BDC10(void* self);
extern "C" void DestroyObject_1406BE8C0(void* self);
extern "C" void DestroyObject_1406C7590(void* self);
extern "C" void DestroyObject_1406D2470(void* self);
extern "C" void DestroyObject_1406D5000(void* self);
extern "C" void DestroyObject_1406E4CD0(void* self);
extern "C" void DestroyObject_14049E930(void* self);
extern "C" void DestroyObject_1404C3050(void* self);
extern "C" void DestroyObject_1404EF9C0(void* self);
extern "C" void DestroyObject_140715BB0(void* self);
extern "C" void DestroyObject_140716710(void* self);
extern "C" void DestroyObject_1407288A0(void* self);
extern "C" void DestroyObject_14072B7E0(void* self);
extern "C" void DestroyObject_14072CA20(void* self);
extern "C" void DestroyObject_14072E490(void* self);
extern "C" void DestroyObject_1407349C0(void* self);
extern "C" void DestroyObject_140737570(void* self);
extern "C" void DestroyObject_140801CE0(void* self);
extern "C" void DestroyObject_140802180(void* self);
extern "C" void DestroyObject_140839340(void* self);
extern "C" void DestroyObject_140716530(void* self);
extern "C" void DestroyObject_140880CF0(void* self);
extern "C" void DestroyObject_140883CF0(void* self);
extern "C" void DestroyObject_1408B66D0(void* self);
extern "C" void DestroyObject_1408B8420(void* self);
extern "C" void DestroyObject_140903C00(void* self);
extern "C" void DestroyObject_14090A190(void* self);
extern "C" void DestroyObject_140911480(void* self);
extern "C" void DestroyObject_140927660(void* self);
extern "C" void DestroyObject_14092A870(void* self);
extern "C" void DestroyObject_140944CA0(void* self);

// @decomp va=0x1405c4ed0 symbol=CClassMap_ScalarDelete_1405C4ED0 status=cleaned name=CClassMap::VectorDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClassMap_ScalarDelete_1405C4ED0(void* self, unsigned flags)
{
    DestroyObject_1405C4E40(self);
    if (flags & 1)
        SizedDelete(self, 0x38);
    return self;
}

// @decomp va=0x1405c59c0 symbol=CClientEntityList_ScalarDelete_1405C59C0 status=cleaned name=CClientEntityList::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClientEntityList_ScalarDelete_1405C59C0(void* self, unsigned flags)
{
    DestroyObject_1405C5A00(self);
    if (flags & 1)
        SizedDelete(self, 0x3800C0);
    return self;
}

// @decomp va=0x1405c6a70 symbol=CClientLeafSystem_ScalarDelete_1405C6A70 status=cleaned name=CClientLeafSystem::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClientLeafSystem_ScalarDelete_1405C6A70(void* self, unsigned flags)
{
    DestroyObject_1405C6BB0(self);
    if (flags & 1)
        SizedDelete(self, 0x12ADD0);
    return self;
}

// @decomp va=0x1405ce490 symbol=FullscreenViewport_ScalarDelete_1405CE490 status=cleaned name=FullscreenViewport::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* FullscreenViewport_ScalarDelete_1405CE490(void* self, unsigned flags)
{
    DestroyObject_140A6CC10(self);
    if (flags & 1)
        SizedDelete(self, 0x388);
    return self;
}

// @decomp va=0x1405cf4b0 symbol=CClientShadowMgr_ScalarDelete_1405CF4B0 status=cleaned name=CClientShadowMgr::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClientShadowMgr_ScalarDelete_1405CF4B0(void* self, unsigned flags)
{
    DestroyObject_1405CF100(self);
    if (flags & 1)
        SizedDelete(self, 0x298);
    return self;
}

// @decomp va=0x1405d67c0 symbol=CClientThinkList_ScalarDelete_1405D67C0 status=cleaned name=CClientThinkList::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClientThinkList_ScalarDelete_1405D67C0(void* self, unsigned flags)
{
    DestroyObject_1405D6800(self);
    if (flags & 1)
        SizedDelete(self, 0x60);
    return self;
}

// @decomp va=0x140633930 symbol=CCascadeLightManager_ScalarDelete_140633930 status=cleaned name=CCascadeLightManager::VectorDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CCascadeLightManager_ScalarDelete_140633930(void* self, unsigned flags)
{
    DestroyObject_140633970(self);
    if (flags & 1)
        SizedDelete(self, 0x80);
    return self;
}

// @decomp va=0x1406bdad0 symbol=C_BroadcastRecipientFilter_ScalarDelete_1406BDAD0 status=cleaned name=C_BroadcastRecipientFilter::VectorDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BroadcastRecipientFilter_ScalarDelete_1406BDAD0(void* self, unsigned flags)
{
    DestroyObject_1406BDC10(self);
    if (flags & 1)
        SizedDelete(self, 0x38);
    return self;
}

// @decomp va=0x1406be880 symbol=CRopeManager_ScalarDelete_1406BE880 status=cleaned name=CRopeManager::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CRopeManager_ScalarDelete_1406BE880(void* self, unsigned flags)
{
    DestroyObject_1406BE8C0(self);
    if (flags & 1)
        SizedDelete(self, 0x30);
    return self;
}

// @decomp va=0x1406c7820 symbol=C_SoundscapeSystem_ScalarDelete_1406C7820 status=cleaned name=C_SoundscapeSystem::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_SoundscapeSystem_ScalarDelete_1406C7820(void* self, unsigned flags)
{
    DestroyObject_1406C7590(self);
    if (flags & 1)
        SizedDelete(self, 0x110);
    return self;
}

// @decomp va=0x1406d2370 symbol=CRagdollExplosionEnumerator_ScalarDelete_1406D2370 status=cleaned name=CRagdollExplosionEnumerator::VectorDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CRagdollExplosionEnumerator_ScalarDelete_1406D2370(void* self, unsigned flags)
{
    DestroyObject_1406D2470(self);
    if (flags & 1)
        SizedDelete(self, 0x40);
    return self;
}

// @decomp va=0x1406d4fc0 symbol=CTempEnts_ScalarDelete_1406D4FC0 status=cleaned name=CTempEnts::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CTempEnts_ScalarDelete_1406D4FC0(void* self, unsigned flags)
{
    DestroyObject_1406D5000(self);
    if (flags & 1)
        SizedDelete(self, 0x68);
    return self;
}

// @decomp va=0x1406e4d80 symbol=CVGuiScreenEnumerator_ScalarDelete_1406E4D80 status=cleaned name=CVGuiScreenEnumerator::ScalarDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CVGuiScreenEnumerator_ScalarDelete_1406E4D80(void* self, unsigned flags)
{
    DestroyObject_1406E4CD0(self);
    if (flags & 1)
        SizedDelete(self, 0x28);
    return self;
}

// @decomp va=0x1406e4dc0 symbol=CVGuiScreenPanel_ScalarDelete_1406E4DC0 status=cleaned name=CVGuiScreenPanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CVGuiScreenPanel_ScalarDelete_1406E4DC0(void* self, unsigned flags)
{
    DestroyObject_14049E930(self);
    if (flags & 1)
        SizedDelete(self, 0x2D8);
    return self;
}

// @decomp va=0x1406f23b0 symbol=CBaseHudChatInputLine_ScalarDelete_1406F23B0 status=cleaned name=CBaseHudChatInputLine::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CBaseHudChatInputLine_ScalarDelete_1406F23B0(void* self, unsigned flags)
{
    DestroyObject_1404C3050(self);
    if (flags & 1)
        SizedDelete(self, 0x290);
    return self;
}

// @decomp va=0x1406f2660 symbol=CBaseHudChatEntry_ScalarDelete_1406F2660 status=cleaned name=CBaseHudChatEntry::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CBaseHudChatEntry_ScalarDelete_1406F2660(void* self, unsigned flags)
{
    DestroyObject_1404EF9C0(self);
    if (flags & 1)
        SizedDelete(self, 0x780);
    return self;
}

// @decomp va=0x140715c70 symbol=CDefaultClientRenderable_ScalarDelete_140715C70 status=cleaned name=CDefaultClientRenderable::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CDefaultClientRenderable_ScalarDelete_140715C70(void* self, unsigned flags)
{
    DestroyObject_140715BB0(self);
    if (flags & 1)
        SizedDelete(self, 0x20);
    return self;
}

// @decomp va=0x1407166d0 symbol=CPrediction_ScalarDelete_1407166D0 status=cleaned name=CPrediction::VectorDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CPrediction_ScalarDelete_1407166D0(void* self, unsigned flags)
{
    DestroyObject_140716710(self);
    if (flags & 1)
        SizedDelete(self, 0x4B0);
    return self;
}

// @decomp va=0x140728860 symbol=CModelRenderSystem_ScalarDelete_140728860 status=cleaned name=CModelRenderSystem::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CModelRenderSystem_ScalarDelete_140728860(void* self, unsigned flags)
{
    DestroyObject_1407288A0(self);
    if (flags & 1)
        SizedDelete(self, 0xA8);
    return self;
}

// @decomp va=0x14072b7a0 symbol=CPanelMetaClassMgrImp_ScalarDelete_14072B7A0 status=cleaned name=CPanelMetaClassMgrImp::VectorDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CPanelMetaClassMgrImp_ScalarDelete_14072B7A0(void* self, unsigned flags)
{
    DestroyObject_14072B7E0(self);
    if (flags & 1)
        SizedDelete(self, 0x98);
    return self;
}

// @decomp va=0x14072c9e0 symbol=CLegacyParticleEffectBinding_ScalarDelete_14072C9E0 status=cleaned name=CLegacyParticleEffectBinding::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CLegacyParticleEffectBinding_ScalarDelete_14072C9E0(void* self, unsigned flags)
{
    DestroyObject_14072CA20(self);
    if (flags & 1)
        SizedDelete(self, 0x130);
    return self;
}

// @decomp va=0x14072e450 symbol=CParticleMgr_ScalarDelete_14072E450 status=cleaned name=CParticleMgr::VectorDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CParticleMgr_ScalarDelete_14072E450(void* self, unsigned flags)
{
    DestroyObject_14072E490(self);
    if (flags & 1)
        SizedDelete(self, 0x1D0);
    return self;
}

// @decomp va=0x140734a80 symbol=CViewRender_ScalarDelete_140734A80 status=cleaned name=CViewRender::vfunc_32 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CViewRender_ScalarDelete_140734A80(void* self, unsigned flags)
{
    DestroyObject_1407349C0(self);
    if (flags & 1)
        SizedDelete(self, 0x1A94C0);
    return self;
}

// @decomp va=0x140737530 symbol=CPhysicsSystem_ScalarDelete_140737530 status=cleaned name=CPhysicsSystem::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CPhysicsSystem_ScalarDelete_140737530(void* self, unsigned flags)
{
    DestroyObject_140737570(self);
    if (flags & 1)
        SizedDelete(self, 0x38);
    return self;
}

// @decomp va=0x140749da0 symbol=CFPSPanel_ScalarDelete_140749DA0 status=cleaned name=CFPSPanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CFPSPanel_ScalarDelete_140749DA0(void* self, unsigned flags)
{
    DestroyObject_1404C3050(self);
    if (flags & 1)
        SizedDelete(self, 0x468);
    return self;
}

// @decomp va=0x1407698c0 symbol=Beam_t_ScalarDelete_1407698C0 status=cleaned name=Beam_t::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Beam_t_ScalarDelete_1407698C0(void* self, unsigned flags)
{
    DestroyObject_140715BB0(self);
    if (flags & 1)
        SizedDelete(self, 0x3A0);
    return self;
}

// @decomp va=0x140801ca0 symbol=C_BaseEntityList_ScalarDelete_140801CA0 status=cleaned name=C_BaseEntityList::ScalarDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseEntityList_ScalarDelete_140801CA0(void* self, unsigned flags)
{
    DestroyObject_140801CE0(self);
    if (flags & 1)
        SizedDelete(self, 0x280058);
    return self;
}

// @decomp va=0x140802140 symbol=C_EnvWindShared_ScalarDelete_140802140 status=cleaned name=C_EnvWindShared::ScalarDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EnvWindShared_ScalarDelete_140802140(void* self, unsigned flags)
{
    DestroyObject_140802180(self);
    if (flags & 1)
        SizedDelete(self, 0x178);
    return self;
}

// @decomp va=0x140839550 symbol=C_GameStringPool_ScalarDelete_140839550 status=cleaned name=C_GameStringPool::ScalarDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameStringPool_ScalarDelete_140839550(void* self, unsigned flags)
{
    DestroyObject_140839340(self);
    if (flags & 1)
        SizedDelete(self, 0x70);
    return self;
}

// @decomp va=0x14084be50 symbol=shared_vfunc_84be50_ScalarDelete_14084BE50 status=cleaned name=shared_vfunc_84be50 subsys=client_entities
extern "C" DECOMP_NOINLINE void* shared_vfunc_84be50_ScalarDelete_14084BE50(void* self, unsigned flags)
{
    DestroyObject_140716530(self);
    if (flags & 1)
        SizedDelete(self, 0xD0);
    return self;
}

// @decomp va=0x140880db0 symbol=C_PropData_ScalarDelete_140880DB0 status=cleaned name=C_PropData::ScalarDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PropData_ScalarDelete_140880DB0(void* self, unsigned flags)
{
    DestroyObject_140880CF0(self);
    if (flags & 1)
        SizedDelete(self, 0x50);
    return self;
}

// @decomp va=0x140883cb0 symbol=C_PropSurvivalList_ScalarDelete_140883CB0 status=cleaned name=C_PropSurvivalList::VectorDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PropSurvivalList_ScalarDelete_140883CB0(void* self, unsigned flags)
{
    DestroyObject_140883CF0(self);
    if (flags & 1)
        SizedDelete(self, 0x38);
    return self;
}

// @decomp va=0x1408ae470 symbol=shared_vfunc_8ae470_ScalarDelete_1408AE470 status=cleaned name=shared_vfunc_8ae470 subsys=client_entities
extern "C" DECOMP_NOINLINE void* shared_vfunc_8ae470_ScalarDelete_1408AE470(void* self, unsigned flags)
{
    DestroyObject_140716530(self);
    if (flags & 1)
        SizedDelete(self, 0xE8);
    return self;
}

// @decomp va=0x1408ae690 symbol=C_TraceFilterProjectile_ScalarDelete_1408AE690 status=cleaned name=C_TraceFilterProjectile::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TraceFilterProjectile_ScalarDelete_1408AE690(void* self, unsigned flags)
{
    DestroyObject_140716530(self);
    if (flags & 1)
        SizedDelete(self, 0xF8);
    return self;
}

// @decomp va=0x1408aeaa0 symbol=shared_vfunc_8aeaa0_ScalarDelete_1408AEAA0 status=cleaned name=shared_vfunc_8aeaa0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* shared_vfunc_8aeaa0_ScalarDelete_1408AEAA0(void* self, unsigned flags)
{
    DestroyObject_140716530(self);
    if (flags & 1)
        SizedDelete(self, 0xF0);
    return self;
}

// @decomp va=0x1408b6690 symbol=C_EntsAlongLineFilter_ScalarDelete_1408B6690 status=cleaned name=C_EntsAlongLineFilter::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EntsAlongLineFilter_ScalarDelete_1408B6690(void* self, unsigned flags)
{
    DestroyObject_1408B66D0(self);
    if (flags & 1)
        SizedDelete(self, 0x178);
    return self;
}

// @decomp va=0x1408b83e0 symbol=C_FindVisibleEntitiesInConeFilter_ScalarDelete_1408B83E0 status=cleaned name=C_FindVisibleEntitiesInConeFilter::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_FindVisibleEntitiesInConeFilter_ScalarDelete_1408B83E0(void* self, unsigned flags)
{
    DestroyObject_1408B8420(self);
    if (flags & 1)
        SizedDelete(self, 0xF0);
    return self;
}

// @decomp va=0x140903bc0 symbol=CParticleProperty_ScalarDelete_140903BC0 status=cleaned name=CParticleProperty::VectorDeletingDestructor subsys=client_entities
extern "C" DECOMP_NOINLINE void* CParticleProperty_ScalarDelete_140903BC0(void* self, unsigned flags)
{
    DestroyObject_140903C00(self);
    if (flags & 1)
        SizedDelete(self, 0x38);
    return self;
}

// @decomp va=0x14090a150 symbol=CRagdollLRURetirement_ScalarDelete_14090A150 status=cleaned name=CRagdollLRURetirement::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CRagdollLRURetirement_ScalarDelete_14090A150(void* self, unsigned flags)
{
    DestroyObject_14090A190(self);
    if (flags & 1)
        SizedDelete(self, 0x88);
    return self;
}

// @decomp va=0x140911530 symbol=CCopyableUtlVector_ScalarDelete_140911530 status=cleaned name=CCopyableUtlVector::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CCopyableUtlVector_ScalarDelete_140911530(void* self, unsigned flags)
{
    DestroyObject_140911480(self);
    if (flags & 1)
        SizedDelete(self, 0x28);
    return self;
}

// @decomp va=0x140927620 symbol=BaseModUI_CBaseModFrame_ScalarDelete_140927620 status=cleaned name=BaseModUI::CBaseModFrame::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* BaseModUI_CBaseModFrame_ScalarDelete_140927620(void* self, unsigned flags)
{
    DestroyObject_140927660(self);
    if (flags & 1)
        SizedDelete(self, 0x710);
    return self;
}

// @decomp va=0x14092a830 symbol=BaseModUI_CBaseModPanel_ScalarDelete_14092A830 status=cleaned name=BaseModUI::CBaseModPanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* BaseModUI_CBaseModPanel_ScalarDelete_14092A830(void* self, unsigned flags)
{
    DestroyObject_14092A870(self);
    if (flags & 1)
        SizedDelete(self, 0x3E0);
    return self;
}

// @decomp va=0x140932be0 symbol=PlayerListItem_ScalarDelete_140932BE0 status=cleaned name=PlayerListItem::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* PlayerListItem_ScalarDelete_140932BE0(void* self, unsigned flags)
{
    DestroyObject_140944CA0(self);
    if (flags & 1)
        SizedDelete(self, 0x740);
    return self;
}
