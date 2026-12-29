// Small client entity helpers, virtual thunks, and property accessors.
#include "tier0/platform.h"

namespace ClientEntitySmallD
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    u8 m_pad00[0x10];
    float curtime;    // +0x10
    u8 m_pad14[0x20];
    s32 maxClients;   // +0x34
    u8 m_pad38[0x04];
    s32 m_nGameState; // +0x3C
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct Vec3
{
    float x, y, z;
};

struct Vec4
{
    float x, y, z, w;
};

struct ScrubReader
{
    u8 m_pad00[0x04];
    s32 m_nState;       // +0x04
    u8 m_pad08[0x410];
    const char* m_pArg; // +0x418
};

struct SpotlightVtbl
{
    u8 m_pad00[0x3A0];
    void (*SetIntensity)(void* self, float value);
};

struct SpotlightOwner
{
    SpotlightVtbl* vtbl;
    u8 m_pad08[0x10];
};

struct EntryIndexHolder
{
    u8 m_pad00[0x38];
    s32 m_nIndex; // +0x38
};

struct PhysTargetVtbl
{
    u8 m_pad00[0x10];
    bool (*IsEnabled)(void* self);
    u8 m_pad18[0xB8];
    float (*GetValue)(void* self);
};

struct PhysTarget
{
    PhysTargetVtbl* vtbl;
};

struct PhysPropOuter
{
    PhysTarget* m_pTarget; // +0x00
    u8 m_pad08[0xB88];
};

struct MaskBlock
{
    u8 m_pad00[0x30];
    u32 m_nMask; // +0x30
};

struct MaskHolder
{
    u8 m_pad00[0x2CC0];
    MaskBlock m_defaultBlock; // +0x2CC0
    u8 m_pad2CF4[0x25C];
    MaskBlock* m_pOverride;   // +0x2F50
};

struct ViewmodelAttach
{
    u8 m_pad00[0x3EC];
    u32 m_fFlags; // +0x3EC
};

struct ProxyData
{
    u8 m_pad00[0x3CC];
    float m_flScale; // +0x3CC
};

struct ProxyNodeVtbl
{
    u8 m_pad00[0x30];
    ProxyData* (*GetData)(void* self);
};

struct ProxyNode
{
    ProxyNodeVtbl* vtbl;
};

struct ProxyArgVtbl
{
    u8 m_pad00[0x08];
    ProxyNode* (*GetNode)(void* self);
};

struct ProxyArg
{
    ProxyArgVtbl* vtbl;
};

struct EntityBaseVtbl
{
    u8 m_pad00[0x30];
    void* (*GetOuter)(void* self);
    u8 m_pad38[0x518];
    void* (*GetSub)(void* self);
};

struct EntityBase
{
    EntityBaseVtbl* vtbl;
};

struct PlayerVtbl
{
    u8 m_pad00[0x598];
    bool (*CheckActive)(void* self);
};

struct PlayerEnt
{
    PlayerVtbl* vtbl;
    u8 m_pad08[0x1A2C];
    s32 m_nSlot; // +0x1A34
};

struct SlotInfo
{
    u8 m_pad00[0xF8C];
    s32 m_nMode;     // +0xF8C
    u8 m_padF90[0xB38];
};

struct StatueProp
{
    u8 m_pad00[0x12F8];
    u8 m_bStateA;   // +0x12F8
    u8 m_pad12F9[0x0B];
    u8 m_bStateB;   // +0x1304
};

struct CachedOriginEnt
{
    u8 m_pad00[0x40C0];
    u8 m_bValid;     // +0x40C0
    u8 m_pad40C1[0x03];
    s32 m_origin[3]; // +0x40C4
};

struct SpecInfo
{
    void* m_pad00;   // +0x00
    void* m_pTarget; // +0x08
    u8 m_pad10[0x168];
    s32 m_nState;    // +0x178
    u8 m_pad17C[0x83];
    u8 m_bActive;    // +0x1FF
};

struct EngineVtbl
{
    u8 m_pad00[0x80];
    bool (*IsModelResident)(void* self, u16 handle);
    u8 m_pad88[0xCD0];
    SpecInfo* (*GetSpecInfo)(void* self);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct SpecOwner
{
    u8 m_pad00[0x2220];
    void* m_pTarget; // +0x2220
};

struct BoundsBox
{
    Vec3 m_vecMins; // +0x00
    Vec3 m_vecMaxs; // +0x0C
    u8 m_pad18[0x58];
    u32 m_nFlags;   // +0x70
};

struct FlagTreeNode
{
    u8 m_pad00[0xE4];
    u32 m_fFlags;                // +0xE4
    u8 m_padE8[0x80];
    FlagTreeNode* m_pNext;       // +0x168
    u8 m_pad170[0x30];
    FlagTreeNode* m_pFirstChild; // +0x1A0
};
} // namespace ClientEntitySmallD

using namespace ClientEntitySmallD;

extern "C" EntInfo g_EntInfo_141F33F58[];
extern "C" GlobalVarsBase* g_pGlobals_14171F448;
extern "C" EngineClient* g_pEngineClient_14CE15040;
extern "C" SlotInfo* g_pSlotTable_16570C5C0;
extern "C" ConVar* g_pStatueConVar_141F334B8;
extern "C" void* g_pEntryTable_14CE14740;
extern "C" s32 g_nBoundsMode_14232F64C;
extern "C" void (*g_pPreResetFn_14C1DF330)();

extern "C" void Scrub_OpenFile_140645470(const char* name);
extern "C" const char* EntryTable_GetName_14068DB80(void* table, s32 index);
extern "C" u8 Proxy_CheckKey_1406E7860(void* self, void* a2, void* a3, s32 mode);
extern "C" void ResetSub_1403BA670();
extern "C" void ResetMain_1405C7F10();
extern "C" void Ent_RefreshA_1407203A0(u8 flag);
extern "C" void Ent_RefreshB_140720100(u8 flag);
extern "C" s32 ViewmodelAttach_Eval_1405F0A60(ViewmodelAttach* self);
extern "C" float Proxy_GetRand_1406E76A0(void* ctx);
extern "C" void Proxy_SetValue_1406E7A50(void* self, float val);
extern "C" void StatueProp_GetBase_1405F1470(StatueProp* self);
extern "C" const s32* Ent_GetOrigin_14085F010(CachedOriginEnt* self);
extern "C" void Dropship_Base_1406085D0(void* self);
extern "C" void Ent_SetState_14089E300(void* self, bool a2, s32 a3);
extern "C" void Bounds_Draw_1406E8070(const Vec3* mins, const Vec3* maxs, u32 flags);
extern "C" u16 Model_FindByName_140771020(const char* funcName, const char* name);

// @decomp va=0x140912250 symbol=Vec4_CopyFromVec3_140912250 status=cleaned name=sub_140912250 subsys=client_entities
extern "C" DECOMP_NOINLINE Vec4* Vec4_CopyFromVec3_140912250(Vec4* dst, const Vec3* src)
{
    float x = src->x;
    float z = src->z;
    float y = src->y;
    dst->x = x;
    dst->y = y;
    dst->z = z;
    dst->w = 0.0f;
    return dst;
}

// @decomp va=0x140645c40 symbol=ScrubReader_Open_140645C40 status=cleaned name=sub_140645c40 subsys=client_entities
extern "C" DECOMP_NOINLINE void ScrubReader_Open_140645C40(ScrubReader* self)
{
    if (self->m_nState <= 1)
        Scrub_OpenFile_140645470("");
    else
        Scrub_OpenFile_140645470(self->m_pArg);
}

// @decomp va=0x1406cadc0 symbol=C_SpotlightEnd_vfunc7_1406CADC0 status=cleaned name=C_SpotlightEnd::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_SpotlightEnd_vfunc7_1406CADC0(void* self, s32 mode)
{
    if (mode == 1)
    {
        SpotlightOwner* owner = reinterpret_cast<SpotlightOwner*>(reinterpret_cast<u8*>(self) - 0x18);
        owner->vtbl->SetIntensity(owner, -1293.0f);
    }
}

// @decomp va=0x14083b680 symbol=StateObj_IsActive_14083B680 status=cleaned name=sub_14083b680 subsys=client_entities
extern "C" DECOMP_NOINLINE bool StateObj_IsActive_14083B680()
{
    GlobalVarsBase* globals = g_pGlobals_14171F448;
    if (globals && (globals->m_nGameState == 1 || globals->m_nGameState == 2))
        return true;
    return false;
}

// @decomp va=0x14066d600 symbol=EntryIndex_GetName_14066D600 status=cleaned name=sub_14066d600 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* EntryIndex_GetName_14066D600(EntryIndexHolder* self)
{
    if (g_pEntryTable_14CE14740)
        return EntryTable_GetName_14068DB80(self, self->m_nIndex);
    return "";
}

// @decomp va=0x140739290 symbol=C_PhysPropClientside_vfunc1_140739290 status=cleaned name=C_PhysPropClientside::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE float C_PhysPropClientside_vfunc1_140739290(u8* self)
{
    PhysTarget* target = reinterpret_cast<PhysPropOuter*>(self - 0xB90)->m_pTarget;
    if (target)
        return target->vtbl->GetValue(target);
    return 0.0f;
}

// @decomp va=0x14086e7d0 symbol=MaskHolder_HasBit_14086E7D0 status=cleaned name=sub_14086e7d0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool MaskHolder_HasBit_14086E7D0(MaskHolder* self, u32 mask)
{
    MaskBlock* blk = self->m_pOverride ? self->m_pOverride : &self->m_defaultBlock;
    return (blk->m_nMask & mask) != 0;
}

// @decomp va=0x14073b7c0 symbol=CEntityIDLightColorProxy_vfunc0_14073B7C0 status=cleaned name=CEntityIDLightColorProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CEntityIDLightColorProxy_vfunc0_14073B7C0(void* self, void* a2, void* a3)
{
    return Proxy_CheckKey_1406E7860(self, a2, a3, 3) != 0;
}

// @decomp va=0x140690d00 symbol=Client_ResetChain_140690D00 status=cleaned name=sub_140690d00 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_ResetChain_140690D00()
{
    g_pPreResetFn_14C1DF330();
    ResetSub_1403BA670();
    ResetMain_1405C7F10();
}

// @decomp va=0x140720530 symbol=Ent_RefreshAllTrue_140720530 status=cleaned name=sub_140720530 subsys=client_entities
extern "C" DECOMP_NOINLINE void Ent_RefreshAllTrue_140720530()
{
    Ent_RefreshA_1407203A0(1);
    Ent_RefreshB_140720100(1);
}

// @decomp va=0x140720550 symbol=Ent_RefreshAllFalse_140720550 status=cleaned name=sub_140720550 subsys=client_entities
extern "C" DECOMP_NOINLINE void Ent_RefreshAllFalse_140720550()
{
    Ent_RefreshA_1407203A0(0);
    Ent_RefreshB_140720100(0);
}

// @decomp va=0x1407392b0 symbol=C_PhysPropClientside_vfunc2_1407392B0 status=cleaned name=C_PhysPropClientside::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_PhysPropClientside_vfunc2_1407392B0(u8* self)
{
    PhysTarget* target = reinterpret_cast<PhysPropOuter*>(self - 0xB90)->m_pTarget;
    if (target)
        return target->vtbl->IsEnabled(target);
    return true;
}

// @decomp va=0x140626b90 symbol=C_ViewmodelAttachmentModel_vfunc249_140626B90 status=cleaned name=C_ViewmodelAttachmentModel::vfunc_249 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 C_ViewmodelAttachmentModel_vfunc249_140626B90(ViewmodelAttach* self)
{
    if (self->m_fFlags & 1)
        return ViewmodelAttach_Eval_1405F0A60(self);
    return 0;
}

// @decomp va=0x14073d2c0 symbol=CEntityRandomProxy_vfunc1_14073D2C0 status=cleaned name=CEntityRandomProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CEntityRandomProxy_vfunc1_14073D2C0(u8* self, ProxyArg* arg)
{
    if (!arg)
        return;
    ProxyNode* node = arg->vtbl->GetNode(arg);
    ProxyData* data = node->vtbl->GetData(node);
    float scale = data->m_flScale;
    float r = Proxy_GetRand_1406E76A0(self + 0x20);
    Proxy_SetValue_1406E7A50(self, r * scale);
}

// @decomp va=0x1408af320 symbol=Ent_GetSubByIndex_1408AF320 status=cleaned name=sub_1408af320 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ent_GetSubByIndex_1408AF320(s32 index)
{
    if (index < 1 || index > g_pGlobals_14171F448->maxClients)
        return nullptr;
    EntityBase* ent = reinterpret_cast<EntityBase*>(g_EntInfo_141F33F58[index].m_pEntity);
    if (!ent)
        return nullptr;
    void* outer = ent->vtbl->GetOuter(ent);
    if (outer)
        return static_cast<EntityBase*>(outer)->vtbl->GetSub(outer);
    return nullptr;
}

// @decomp va=0x1408d4d90 symbol=Player_CheckSlotMode_1408D4D90 status=cleaned name=sub_1408d4d90 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Player_CheckSlotMode_1408D4D90(PlayerEnt* self)
{
    if (self && self->vtbl->CheckActive(self))
    {
        s32 mode = g_pSlotTable_16570C5C0[self->m_nSlot].m_nMode;
        if (static_cast<u32>(mode - 9) <= 1)
            return true;
    }
    return false;
}

// @decomp va=0x1406485c0 symbol=C_StatueProp_vfunc43_1406485C0 status=cleaned name=C_StatueProp::vfunc_43 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_StatueProp_vfunc43_1406485C0(StatueProp* self)
{
    if (!reinterpret_cast<void*(*)(StatueProp*)>(StatueProp_GetBase_1405F1470)(self))
        return nullptr;
    if (self->m_bStateB != self->m_bStateA && g_pStatueConVar_141F334B8->m_nValue != 0)
        return nullptr;
    u8* ent = reinterpret_cast<u8*>(self) - 0x10;
    return ent ? (reinterpret_cast<u8*>(self) + 0x18) : nullptr;
}

// @decomp va=0x140871030 symbol=CachedOrigin_SetValid_140871030 status=cleaned name=sub_140871030 subsys=client_entities
extern "C" DECOMP_NOINLINE void CachedOrigin_SetValid_140871030(CachedOriginEnt* self, bool valid)
{
    if (self->m_bValid == static_cast<u8>(valid))
        return;
    if (valid)
    {
        self->m_bValid = 1;
        const s32* origin = Ent_GetOrigin_14085F010(self);
        self->m_origin[0] = origin[0];
        self->m_origin[1] = origin[1];
        self->m_origin[2] = origin[2];
    }
    else
    {
        self->m_bValid = 0;
    }
}

// @decomp va=0x14066d670 symbol=SpecOwner_MatchesCurrent_14066D670 status=cleaned name=sub_14066d670 subsys=client_entities
extern "C" DECOMP_NOINLINE bool SpecOwner_MatchesCurrent_14066D670(SpecOwner* self)
{
    SpecInfo* info = g_pEngineClient_14CE15040->vtbl->GetSpecInfo(g_pEngineClient_14CE15040);
    if (!info || !info->m_bActive || !info->m_nState)
        return false;
    return info->m_pTarget == self->m_pTarget;
}

// @decomp va=0x140625950 symbol=C_NPC_Dropship_vfunc7_140625950 status=cleaned name=C_NPC_Dropship::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_NPC_Dropship_vfunc7_140625950(u8* self)
{
    Dropship_Base_1406085D0(self);
    if (self[0xA0E])
        self[0x19D1] = 0;
    u8* outer = self - 0x18;
    Ent_SetState_14089E300(outer, true, 0);
    reinterpret_cast<SpotlightOwner*>(outer)->vtbl->SetIntensity(outer, -1293.0f);
}

// @decomp va=0x1406e8390 symbol=Bounds_DrawIfAllowed_1406E8390 status=cleaned name=sub_1406e8390 subsys=client_entities
extern "C" DECOMP_NOINLINE void Bounds_DrawIfAllowed_1406E8390(const BoundsBox* box)
{
    Vec3 maxs = box->m_vecMaxs;
    Vec3 mins = box->m_vecMins;
    if (g_nBoundsMode_14232F64C <= 1)
        Bounds_Draw_1406E8070(&mins, &maxs, box->m_nFlags);
}

// @decomp va=0x1407368d0 symbol=FlagTree_ClearBits_1407368D0 status=cleaned name=sub_1407368d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void FlagTree_ClearBits_1407368D0(FlagTreeNode* node, u32 bits)
{
    node->m_fFlags &= ~bits;
    for (FlagTreeNode* child = node->m_pFirstChild; child; child = child->m_pNext)
        FlagTree_ClearBits_1407368D0(child, bits);
}

// @decomp va=0x140736880 symbol=FlagTree_SetBits_140736880 status=cleaned name=sub_140736880 subsys=client_entities
extern "C" DECOMP_NOINLINE void FlagTree_SetBits_140736880(FlagTreeNode* node, u32 bits)
{
    node->m_fFlags |= bits;
    for (FlagTreeNode* child = node->m_pFirstChild; child; child = child->m_pNext)
        FlagTree_SetBits_140736880(child, bits);
}

// @decomp va=0x140771120 symbol=Model_IsResident_140771120 status=cleaned name=sub_140771120 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Model_IsResident_140771120(const char* name)
{
    u16 handle = Model_FindByName_140771020("StreamModelIsResident", name);
    if (handle != 0xFFFF && !g_pEngineClient_14CE15040->vtbl->IsModelResident(g_pEngineClient_14CE15040, handle))
        return false;
    return true;
}
