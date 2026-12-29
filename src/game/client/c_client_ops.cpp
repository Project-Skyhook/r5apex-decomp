// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from c_client_ops.cpp ---
namespace ag_u0 {
// Client entity helpers (table element lookup and pending mask flush).

namespace AgNm1Client
{
struct Sub80Vtbl
{
    void* m_pad00[0x58 / 8];
    void* (*GetData)(void* self);
};

struct Sub80
{
    Sub80Vtbl* vtbl;
};

struct CacheHeader
{
    u8 m_pad00[0xB4];
    s32 m_nTableOffA; // +0xB4
};

struct CacheObj
{
    u8 m_pad00[0x08];
    CacheHeader* m_pHdr; // +0x08
};

struct LazyEnt
{
    u8 m_pad00[0x10];
    Sub80 m_sub;        // +0x10
    u8 m_pad18[0x10C8];
    CacheObj* m_pCache; // +0x10E0
};

struct TableElem2C
{
    s32 m_nKey;
    s32 m_nVal;
    u8 m_pad[0x24];
};
} // namespace AgNm1Client

extern "C" void LazyEnt_InitCache_1407CA870(AgNm1Client::LazyEnt* self);

extern "C" u64 g_u71C_164713298;
extern "C" u8 g_b71C_164714892;
extern "C" u32 g_n71CMaskA_164713270;
extern "C" u32 g_n71CMaskB_164713274;
extern "C" u32 g_n71CSize_164714898;
extern "C" u8 g_Buf71C_164713340[];
extern "C" void (*g_p71CFlush_14D410A60)();
extern "C" void Func71C_Pre_14071CBA0();
extern "C" void Func71C_Bit_14071E460(u8 bit);
extern "C" void Func71C_Zero_14045BF20(u32 size, s32 val, u64 off);
extern "C" void Func71C_Flush_1407A1E20(void* buf);

// @decomp va=0x1405fa1c0 symbol=LazyEnt_GetTableVal_1405FA1C0 status=cleaned name=sub_1405fa1c0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 LazyEnt_GetTableVal_1405FA1C0(AgNm1Client::LazyEnt* self, s32 idx)
{
    if (idx != -1)
    {
        if (!self->m_pCache && self->m_sub.vtbl->GetData(&self->m_sub))
            LazyEnt_InitCache_1407CA870(self);
        if (idx >= 0)
        {
            u8* hdr = reinterpret_cast<u8*>(self->m_pCache->m_pHdr);
            u8* tbl = hdr + self->m_pCache->m_pHdr->m_nTableOffA;
            if (idx < *reinterpret_cast<s32*>(tbl + 4))
            {
                s64 elemOff = static_cast<s64>(idx) * sizeof(AgNm1Client::TableElem2C);
                return *reinterpret_cast<s32*>(
                    reinterpret_cast<u8*>(elemOff + *reinterpret_cast<s32*>(tbl + 8)) +
                    reinterpret_cast<uintptr_t>(tbl) + 4);
            }
        }
    }
    return 0;
}

// @decomp va=0x14071cc60 symbol=Sys71C_Flush_14071CC60 status=cleaned name=sub_14071cc60 subsys=client_entities
extern "C" DECOMP_NOINLINE void Sys71C_Flush_14071CC60()
{
    g_u71C_164713298 = 0;
    Func71C_Pre_14071CBA0();
    if (g_b71C_164714892)
    {
        u32 mask = g_n71CMaskB_164713274 & ~g_n71CMaskA_164713270;
        unsigned long lo, hi;
        _BitScanForward(&lo, mask);
        _BitScanReverse(&hi, mask);
        for (u32 i = lo; i != hi + 1; ++i)
            Func71C_Bit_14071E460(static_cast<u8>(i));
    }
    Func71C_Zero_14045BF20(g_n71CSize_164714898, 0, g_u71C_164713298);
    g_n71CSize_164714898 = 0x3000;
    Func71C_Flush_1407A1E20(g_Buf71C_164713340);
    g_p71CFlush_14D410A60();
    g_u71C_164713298 = 0xFFFFFFFFFFFFFFFFull;
}
} // namespace ag_u0

// --- Merged from c_client_ops_10.cpp ---
namespace ag_u1 {
// CBitmapButton::PaintBackground state image selection.

namespace BitmapButtonPaintImpl
{
struct ImageSlot
{
    u8 m_pad00[0x58];
};

struct CBitmapButtonVtbl
{
    u64 (*GetVPanel)(void* self);
    u8 m_pad08[0x1F0];
    bool (*IsEnabled)(void* self);
    u8 m_pad200[0x6D0];
    bool (*IsArmed)(void* self);
    bool (*IsDepressed)(void* self);
};

struct CBitmapButton
{
    CBitmapButtonVtbl* vtbl;
    u8 m_pad08[0x460];
    ImageSlot m_Slots[4]; // +0x468 (stride 0x58)
    u8 m_bHasSlot[4];     // +0x5C8
};

extern "C" void DrawImageSlot_140748860(ImageSlot* slot, u64 vpanel, float x, float y);
extern "C" void Panel_PaintBackground_1404980F0(CBitmapButton* self);
} // namespace BitmapButtonPaintImpl

using namespace BitmapButtonPaintImpl;

// @decomp va=0x1407481e0 symbol=BitmapButton_PaintBackground_1407481E0 status=cleaned name=CBitmapButton::vfunc_135 subsys=client_entities
extern "C" DECOMP_NOINLINE void BitmapButton_PaintBackground_1407481E0(CBitmapButton* self)
{
    s64 idx;
    if (self->vtbl->IsArmed(self))
    {
        idx = self->vtbl->IsDepressed(self) ? 2 : 1;
    }
    else
    {
        idx = 0;
        if (!self->vtbl->IsEnabled(self))
            idx = 3;
    }

    if (self->m_bHasSlot[idx])
        DrawImageSlot_140748860(&self->m_Slots[idx], self->vtbl->GetVPanel(self), 0.0f, 1.0f);

    Panel_PaintBackground_1404980F0(self);
}
} // namespace ag_u1

// --- Merged from c_client_ops_11.cpp ---
namespace ag_u2 {
// Bitmap image slot paint helper resolving panel size when provided.

namespace BitmapDrawSlotImpl
{
struct IPanelVtbl
{
    u8 m_pad00[0x60];
    void (*GetSize)(void* self, u64 vpanel, s32* w, s32* h);
};

struct IPanel
{
    IPanelVtbl* vtbl;
};

struct ImageSlot
{
    u8 m_pad00[0x28];
    s32 m_nX;     // +0x28
    s32 m_nY;     // +0x2C
    s32 m_nWide;  // +0x30
    s32 m_nTall;  // +0x34
};

extern "C" IPanel* g_pVGuiPanel_14D40B358;
extern "C" void DrawImageRect_140748560(
    ImageSlot* slot, s32 x, s32 y, s32 w, s32 h, float u, float v);
} // namespace BitmapDrawSlotImpl

using namespace BitmapDrawSlotImpl;

// @decomp va=0x140748860 symbol=BitmapImageSlot_Paint_140748860 status=cleaned name=sub_140748860 subsys=client_entities
extern "C" DECOMP_NOINLINE void BitmapImageSlot_Paint_140748860(
    ImageSlot* self, u64 vpanel, float u, float v)
{
    s32 wide, tall;
    if (vpanel)
    {
        g_pVGuiPanel_14D40B358->vtbl->GetSize(g_pVGuiPanel_14D40B358, vpanel, &wide, &tall);
    }
    else
    {
        wide = self->m_nWide;
        tall = self->m_nTall;
    }

    DrawImageRect_140748560(self, self->m_nX, self->m_nY, wide, tall, u, v);
}
} // namespace ag_u2

// --- Merged from c_client_ops_12.cpp ---
namespace ag_u3 {
// Collects array entities matching collision bitmask filter.

namespace CollectArray8AF7D0Impl
{
struct C_BaseEntity
{
    u8 m_pad00[0x58];
    u8 m_nFlags58;      // +0x58
    u8 m_pad59[0x98F];
    u64 m_nCollideBits; // +0x9E8
};

struct EntityArray
{
    C_BaseEntity** m_pData; // +0x00
    u8 m_pad08[0x10];
    s32 m_nSize;            // +0x18
};

extern "C" EntityArray g_EntityArray_14231EB30;
} // namespace CollectArray8AF7D0Impl

using namespace CollectArray8AF7D0Impl;

// @decomp va=0x1408af7d0 symbol=CollectArrayEntitiesByMask_1408AF7D0 status=cleaned name=sub_1408af7d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CollectArrayEntitiesByMask_1408AF7D0(
    C_BaseEntity** out, s32* outCount, s32 maxCount, u64 mask)
{
    s32 count = g_EntityArray_14231EB30.m_nSize;
    C_BaseEntity** data = (count > 0) ? g_EntityArray_14231EB30.m_pData : nullptr;
    s32 remain = maxCount - *outCount;
    s32 limit = (count < remain) ? count : remain;

    for (s32 i = 0; i < limit; ++i)
    {
        C_BaseEntity* ent = data[i];
        if ((ent->m_nFlags58 & 1) == 0 && (ent->m_nCollideBits & mask) != 0)
        {
            s32 n = *outCount;
            out[n] = ent;
            *outCount = n + 1;
        }
    }
}
} // namespace ag_u3

// --- Merged from c_client_ops_13.cpp ---
namespace ag_u4 {
// Computes entity forward vector from computed or cached angles.

namespace EntityForwardVecImpl
{
struct Vector3
{
    float x, y, z;
};

struct C_BaseEntityVtbl
{
    u8 m_pad00[0x4B8];
    bool (*HasCustomAngles)(void* self);
};

struct C_BaseEntity
{
    C_BaseEntityVtbl* vtbl;
    u8 m_pad08[0x1EB4];
    Vector3 m_vecCachedAngles; // +0x1EBC
    u8 m_pad1EC8[0x1BCA];
    u8 m_bFlag3A92;            // +0x3A92
    u8 m_bFlag3A93;            // +0x3A93
};

extern "C" void Entity_ComputeAngles_140856C10(C_BaseEntity* self, Vector3* outAngles);
extern "C" void AngleVectors_14042C150(const Vector3* angles, Vector3* outForward);
} // namespace EntityForwardVecImpl

using namespace EntityForwardVecImpl;

// @decomp va=0x140858e70 symbol=Entity_GetForwardVec_140858E70 status=cleaned name=sub_140858e70 subsys=client_entities
extern "C" DECOMP_NOINLINE Vector3* Entity_GetForwardVec_140858E70(C_BaseEntity* self, Vector3* outForward)
{
    Vector3 angles;
    if (self && self->vtbl->HasCustomAngles(self) && self->m_bFlag3A92 &&
        self->vtbl->HasCustomAngles(self) && self->m_bFlag3A93)
    {
        Entity_ComputeAngles_140856C10(self, &angles);
    }
    else
    {
        angles = self->m_vecCachedAngles;
    }

    AngleVectors_14042C150(&angles, outForward);
    return outForward;
}
} // namespace ag_u4

// --- Merged from c_client_ops_14.cpp ---
namespace ag_u5 {
// Client entities: entity right/up basis vector helpers from entity angles.

namespace EntityTransformVec
{
struct Vector3
{
    float x;
    float y;
    float z;
};

struct C_BaseEntityVtbl
{
    u8 m_pad00[0x4B8];
    bool (*IsPlayer)(void* self);
};

struct C_BaseEntity
{
    C_BaseEntityVtbl* vtbl;
    u8 m_pad08[0x1EB4];
    Vector3 m_vecAngles; // +0x1EBC
    u8 m_pad1EC8[0x1BCA];
    bool m_bFlag3A92;    // +0x3A92
    bool m_bFlag3A93;    // +0x3A93
};

extern "C" void Entity_GetAngles_140856C10(C_BaseEntity* self, Vector3* outAngles);
extern "C" void AngleVectors_14042C3A0(const Vector3* angles, Vector3* forward, Vector3* right, Vector3* up);

template<bool WantUp>
static DECOMP_FORCEINLINE Vector3* GetBasisVector(C_BaseEntity* self, Vector3* out)
{
    Vector3 angles;
    if (self && self->vtbl->IsPlayer(self) && self->m_bFlag3A92 &&
        self->vtbl->IsPlayer(self) && self->m_bFlag3A93)
    {
        Entity_GetAngles_140856C10(self, &angles);
    }
    else
    {
        angles = self->m_vecAngles;
    }

    if (WantUp)
        AngleVectors_14042C3A0(&angles, nullptr, nullptr, out);
    else
        AngleVectors_14042C3A0(&angles, nullptr, out, nullptr);
    return out;
}
} // namespace EntityTransformVec

using namespace EntityTransformVec;

// @decomp va=0x140858f00 symbol=Entity_GetRightVector_140858F00 status=cleaned name=C_BaseEntity::GetRightVector_140858F00 subsys=client_entities
extern "C" DECOMP_NOINLINE Vector3* Entity_GetRightVector_140858F00(C_BaseEntity* self, Vector3* out)
{
    return GetBasisVector<false>(self, out);
}

// @decomp va=0x140858f90 symbol=Entity_GetUpVector_140858F90 status=cleaned name=C_BaseEntity::GetUpVector_140858F90 subsys=client_entities
extern "C" DECOMP_NOINLINE Vector3* Entity_GetUpVector_140858F90(C_BaseEntity* self, Vector3* out)
{
    return GetBasisVector<true>(self, out);
}
} // namespace ag_u5

// --- Merged from c_client_ops_15.cpp ---
namespace ag_u6 {
// BaseModUI::FlyoutMenu::OnCommand forwarding.

namespace FlyoutMenu101Impl
{
struct TargetVtbl
{
    u8 m_pad00[0x328];
    void (*OnCommand)(void* self, const char* cmd);
};

struct Target
{
    TargetVtbl* vtbl;
};

struct OwnerVtbl
{
    u8 m_pad00[0x170];
    Target* (*GetTarget)(void* self);
    u8 m_pad178[0x1B0];
    void (*OnCommand)(void* self, const char* cmd);
};

struct Owner
{
    OwnerVtbl* vtbl;
};

struct FlyoutMenu
{
    u8 m_pad00[0x2D8];
    Owner* m_pOwner; // +0x2D8
    u8 m_pad2E0[0x22C];
    u8 m_bDirect;    // +0x50C
};

extern "C" s32 g_nMenuAction_14D410874;
extern "C" void FlyoutMenu_Close_14093BD40(FlyoutMenu* self, Owner* owner);
extern "C" void Panel_OnCommand_1404C9400(FlyoutMenu* self, const char* cmd);
} // namespace FlyoutMenu101Impl

using namespace FlyoutMenu101Impl;

// @decomp va=0x14093da10 symbol=FlyoutMenu_OnCommand_14093DA10 status=cleaned name=BaseModUI::FlyoutMenu::vfunc_101 subsys=client_entities
extern "C" DECOMP_NOINLINE void FlyoutMenu_OnCommand_14093DA10(FlyoutMenu* self, const char* cmd)
{
    Owner* owner = self->m_pOwner;
    if (owner)
    {
        g_nMenuAction_14D410874 = 2;
        FlyoutMenu_Close_14093BD40(self, owner);

        if (self->m_bDirect)
        {
            self->m_pOwner->vtbl->OnCommand(self->m_pOwner, cmd);
        }
        else if (self->m_pOwner->vtbl->GetTarget(self->m_pOwner))
        {
            Target* target = self->m_pOwner->vtbl->GetTarget(self->m_pOwner);
            target->vtbl->OnCommand(target, cmd);
        }
    }
    else
    {
        Panel_OnCommand_1404C9400(self, cmd);
    }
}
} // namespace ag_u6

// --- Merged from c_client_ops_16.cpp ---
namespace ag_u7 {
// FreefallTraceFilter_Client::ShouldHitEntity implementation.

namespace FreefallTraceFilterImpl
{
struct C_BaseEntityVtbl
{
    u8 m_pad00[0x4B8];
    bool (*IsPlayer)(void* self);
};

struct C_BaseEntity
{
    C_BaseEntityVtbl* vtbl;
};

struct IHandleEntityVtbl
{
    u8 m_pad00[0x30];
    C_BaseEntity* (*GetBaseEntity)(void* self);
};

struct IHandleEntity
{
    IHandleEntityVtbl* vtbl;
};

struct FreefallTraceFilter
{
    u8 m_pad00[0xD0];
    void* m_pOwner; // +0xD0
};

extern "C" bool Entity_ShouldIgnore_140824810(void* owner, C_BaseEntity* ent);
extern "C" bool ConeFilter_ShouldHitEntity_1408AE210(FreefallTraceFilter* self, IHandleEntity* ent, s32 mask);
} // namespace FreefallTraceFilterImpl

using namespace FreefallTraceFilterImpl;

// @decomp va=0x140871fd0 symbol=FreefallTraceFilter_ShouldHitEntity_140871FD0 status=cleaned name=FreefallTraceFilter_Client::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool FreefallTraceFilter_ShouldHitEntity_140871FD0(
    FreefallTraceFilter* self, IHandleEntity* handleEnt, s32 contentsMask)
{
    C_BaseEntity* ent = handleEnt->vtbl->GetBaseEntity(handleEnt);
    if (!ent || !ent->vtbl->IsPlayer(ent))
    {
        C_BaseEntity* ent2 = handleEnt->vtbl->GetBaseEntity(handleEnt);
        if (!ent2 || Entity_ShouldIgnore_140824810(self->m_pOwner, ent2))
            return ConeFilter_ShouldHitEntity_1408AE210(self, handleEnt, contentsMask);
    }
    return false;
}
} // namespace ag_u7

// --- Merged from c_client_ops_17.cpp ---
namespace ag_u8 {
// GridButton::vfunc_288 visual state refresh.

namespace GridButton288Impl
{
struct GridButtonVtbl
{
    u8 m_pad00[0x140];
    bool (*IsFunc140)(void* self);
    u8 m_pad148[0xB0];
    bool (*IsEnabled)(void* self);
    u8 m_pad200[0x6F0];
    void (*SetSelected)(void* self, bool selected);
    u8 m_pad8F8[0xB0];
    void (*SetPartVisible)(void* self, s32 part, bool visible);
};

struct GridButton
{
    GridButtonVtbl* vtbl;
    u8 m_pad08[0x774];
    u8 m_bCheckFlag; // +0x77C
};
} // namespace GridButton288Impl

using namespace GridButton288Impl;

// @decomp va=0x14092ee60 symbol=GridButton_UpdateState_14092EE60 status=cleaned name=GridButton::vfunc_288 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButton_UpdateState_14092EE60(GridButton* self)
{
    if (self->m_bCheckFlag && self->vtbl->IsFunc140(self))
        return;

    if (self->vtbl->IsEnabled(self))
    {
        self->vtbl->SetPartVisible(self, 1, true);
        self->vtbl->SetPartVisible(self, 3, false);
        self->vtbl->SetPartVisible(self, 2, false);
    }
    else
    {
        self->vtbl->SetPartVisible(self, 1, false);
        self->vtbl->SetPartVisible(self, 3, false);
        self->vtbl->SetPartVisible(self, 2, true);
    }
    self->vtbl->SetSelected(self, false);
}
} // namespace ag_u8

// --- Merged from c_client_ops_18.cpp ---
namespace ag_u9 {
// CHudCloseCaption::TryLoadSubtitlesPak loader.

namespace HudCloseCaptionPakImpl
{
struct CHudCloseCaption
{
    u8 m_pad00[0x2CC];
    s32 m_nPakHandle;  // +0x2CC
    u64 m_nReserved;   // +0x2D0
    void* m_pPakData;  // +0x2D8
};

extern "C" u8 g_PakSystem_14171C180;
extern "C" void FormatPath_140709320(char* out, const char* fmt, const char* lang);
extern "C" void FormatPakName_1407094F0(char* out, const char* fmt, const char* lang);
extern "C" s32 LoadRPak_140441C60(const char* pakName, void* pakSys, s32 priority, s32 flags);
extern "C" void* LoadSubtitlesAligned_14046CD60(const char* path);
extern "C" void* LoadSubtitlesUnaligned_14046CD70(const char* path);
} // namespace HudCloseCaptionPakImpl

using namespace HudCloseCaptionPakImpl;

// @decomp va=0x1406f9cc0 symbol=HudCloseCaption_TryLoadSubtitlesPak_1406F9CC0 status=cleaned name=CHudCloseCaption::TryLoadSubtitlesPak subsys=client_entities
extern "C" DECOMP_NOINLINE void HudCloseCaption_TryLoadSubtitlesPak_1406F9CC0(
    CHudCloseCaption* self, const char* lang, bool highPriority)
{
    char fullPath[80];
    char pakName[64];

    FormatPath_140709320(fullPath, "subtitles/subtitles_%s.rpak", lang);
    FormatPakName_1407094F0(pakName, "subtitles_%s.rpak", lang);

    self->m_nPakHandle = LoadRPak_140441C60(pakName, &g_PakSystem_14171C180, (highPriority ? 2 : 0) + 3, 0);
    self->m_nReserved = 0;

    using LoadFn = void* (*)(const char*);
    LoadFn fn = ((reinterpret_cast<uintptr_t>(fullPath) & 3) != 0)
        ? &LoadSubtitlesUnaligned_14046CD70
        : &LoadSubtitlesAligned_14046CD60;
    self->m_pPakData = fn(fullPath);
}
} // namespace ag_u9

// --- Merged from c_client_ops_19.cpp ---
namespace ag_u10 {
// CLoadingDiscPanel::SetText label update.

namespace LoadingDiscSetTextImpl
{
struct ILocalizeVtbl
{
    u8 m_pad00[0x58];
    const void* (*Find)(void* self, const char* token);
};

struct ILocalize
{
    ILocalizeVtbl* vtbl;
};

struct LabelVtbl
{
    u8 m_pad00[0x28];
    void (*InvalidateLayout)(void* self);
    u8 m_pad30[0x210];
    void (*SetBounds)(void* self, s32 x, s32 y);
    u8 m_pad248[0x5B8];
    void (*SizeToContents)(void* self, u16 len);
    u8 m_pad808[0x78];
    s32 (*SetTextW)(void* self, const void* text);
    s32 (*SetTextA)(void* self, const char* text);
};

struct Label
{
    LabelVtbl* vtbl;
    u8 m_pad08[0x280];
    void* m_pTextImage;  // +0x288
    u8 m_pad290[0x69];
    u8 m_bFlag2F9;       // +0x2F9
    u8 m_bFlag2FA;       // +0x2FA
    u8 m_bFlag2FB;       // +0x2FB
    u8 m_bFlag2FC;       // +0x2FC
};

struct CLoadingDiscPanel
{
    u8 m_pad00[0x2D0];
    Label* m_pLabel; // +0x2D0
};

extern "C" ILocalize* g_pLocalize_14D40B388;
extern "C" void TextImage_Resize_1404FEE10(void* img, const char* text, s32 a, s32 b);
} // namespace LoadingDiscSetTextImpl

using namespace LoadingDiscSetTextImpl;

// @decomp va=0x14074dbb0 symbol=LoadingDiscPanel_SetText_14074DBB0 status=cleaned name=CLoadingDiscPanel::vfunc_264 subsys=client_entities
extern "C" DECOMP_NOINLINE void LoadingDiscPanel_SetText_14074DBB0(CLoadingDiscPanel* self, const char* text)
{
    Label* label = self->m_pLabel;
    TextImage_Resize_1404FEE10(label->m_pTextImage, text, 0, 0);

    LabelVtbl* vtbl = label->vtbl;
    s32 len;
    if (text[0] == '#')
        len = vtbl->SetTextW(label, g_pLocalize_14D40B388->vtbl->Find(g_pLocalize_14D40B388, text));
    else
        len = vtbl->SetTextA(label, text);

    vtbl->SizeToContents(label, static_cast<u16>(len));
    label->m_bFlag2FA = label->m_bFlag2F9;
    label->m_bFlag2FC = label->m_bFlag2FB;
    label->vtbl->SetBounds(label, 0, 0);
    label->vtbl->InvalidateLayout(label);
}
} // namespace ag_u10

// --- Merged from c_client_ops_2.cpp ---
namespace ag_u11 {
// CConVarMaterialProxy::Init and OnBind.

namespace ConVarMaterialProxy
{
struct KeyValues;

struct ConVar
{
    u8 m_pad00[0x68];
    float m_flValue;     // +0x68
    s32 m_nValue;        // +0x6c
};

struct ConVarRef
{
    void* m_pParent;     // +0x00
    ConVar* m_pConVar;   // +0x08
};

struct IMaterialVtbl
{
    u8 m_pad00[0x148];
    void (*SetMaterialVarFlag)(void* self, s32 flag, bool on);
    u8 m_pad150[0x1d0];
    s16 (*FindVar)(void* self, const char* name, void* outFound, s32 defaultType, s32 flag, void* outResult);
    u8 m_pad328[0x88];
    void (*SetVarInt)(void* self, u32 varIndex, s32 val);
    void (*SetVarFloat)(void* self, u32 varIndex, float val);
    void* m_pad3c0;
    void (*SetVarVec2)(void* self, u32 varIndex, float x, float y);
    void* m_pad3d0;
    void (*SetVarVec3)(void* self, u32 varIndex, float x, float y, float z);
    void* m_pad3e0;
    void (*SetVarVec4)(void* self, u32 varIndex, float x, float y, float z, float w);
};

struct IMaterial
{
    IMaterialVtbl* vtbl;
};

struct CConVarMaterialProxy
{
    void* vtbl;              // +0x00
    IMaterial* m_pMaterial;  // +0x08
    u16 m_nResultVar;        // +0x10
    u16 m_pad12;
    s32 m_nResultType;       // +0x14
    ConVarRef m_ConVar;      // +0x18
};

struct VarInfo
{
    s32 a, b, c, d, e;
};

extern "C" const char* KV_GetString_140474AE0(KeyValues* kv, const char* key, const char* defaultValue);
extern "C" s32 V_stricmp_140466D30(const char* a, const char* b);
extern "C" void InitConVarRef_140925080(ConVarRef* ref, const char* name);
extern "C" void* g_InvalidConVar_1423323C0;
extern "C" s32 g_nSplitScreenSlot_14D4DCF8C;
} // namespace ConVarMaterialProxy

using namespace ConVarMaterialProxy;

// @decomp va=0x1405d7140 symbol=ConVarMaterialProxy_Init_1405D7140 status=cleaned name=CConVarMaterialProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool ConVarMaterialProxy_Init_1405D7140(CConVarMaterialProxy* self, IMaterial* mat, KeyValues* kv)
{
    const char* varName = KV_GetString_140474AE0(kv, "resultVar", "");
    if (!varName)
        return false;

    VarInfo info;
    info.a = 0;
    info.b = 1;
    info.c = 2;
    info.d = 3;
    info.e = 4;
    s16 varIndex = mat->vtbl->FindVar(mat, varName, &info, 5, 0, &self->m_nResultType);
    self->m_nResultVar = static_cast<u16>(varIndex);
    if (varIndex == -1)
        return false;

    if (V_stricmp_140466D30(varName, "$alpha") == 0)
        mat->vtbl->SetMaterialVarFlag(mat, 8, true);

    const char* convarName = KV_GetString_140474AE0(kv, "convar", "");
    if (!convarName)
        return false;

    InitConVarRef_140925080(&self->m_ConVar, convarName);
    if (self->m_ConVar.m_pParent == &g_InvalidConVar_1423323C0)
        return false;

    self->m_pMaterial = mat;
    return true;
}

// @decomp va=0x1405d7250 symbol=ConVarMaterialProxy_OnBind_1405D7250 status=cleaned name=CConVarMaterialProxy::OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void ConVarMaterialProxy_OnBind_1405D7250(CConVarMaterialProxy* self)
{
    switch (self->m_nResultType)
    {
    case 0:
    {
        ConVar* cv = (&self->m_ConVar.m_pConVar)[static_cast<s64>(g_nSplitScreenSlot_14D4DCF8C) * 2];
        self->m_pMaterial->vtbl->SetVarInt(self->m_pMaterial, self->m_nResultVar, cv->m_nValue);
        break;
    }
    case 1:
    {
        ConVar* cv = (&self->m_ConVar.m_pConVar)[static_cast<s64>(g_nSplitScreenSlot_14D4DCF8C) * 2];
        self->m_pMaterial->vtbl->SetVarFloat(self->m_pMaterial, self->m_nResultVar, cv->m_flValue);
        break;
    }
    case 2:
    {
        ConVar* cv = (&self->m_ConVar.m_pConVar)[static_cast<s64>(g_nSplitScreenSlot_14D4DCF8C) * 2];
        float v = cv->m_flValue;
        self->m_pMaterial->vtbl->SetVarVec2(self->m_pMaterial, self->m_nResultVar, v, v);
        break;
    }
    case 3:
    {
        ConVar* cv = (&self->m_ConVar.m_pConVar)[static_cast<s64>(g_nSplitScreenSlot_14D4DCF8C) * 2];
        float v = cv->m_flValue;
        self->m_pMaterial->vtbl->SetVarVec3(self->m_pMaterial, self->m_nResultVar, v, v, v);
        break;
    }
    case 4:
    {
        ConVar* cv = (&self->m_ConVar.m_pConVar)[static_cast<s64>(g_nSplitScreenSlot_14D4DCF8C) * 2];
        float v = cv->m_flValue;
        self->m_pMaterial->vtbl->SetVarVec4(self->m_pMaterial, self->m_nResultVar, v, v, v, v);
        break;
    }
    }
}
} // namespace ag_u11

// --- Merged from c_client_ops_20.cpp ---
namespace ag_u12 {
// CModelRenderSystem::vfunc_5 reloads default cubemap texture.

namespace ModelRender5Impl
{
struct ITextureVtbl
{
    u8 m_pad00[0x70];
    void (*IncrementReferenceCount)(void* self, s32 tag);
    void (*DecrementReferenceCount)(void* self, s32 tag);
    u8 m_pad80[0x70];
    void (*Release)(void* self);
};

struct ITexture
{
    ITextureVtbl* vtbl;
};

struct IMaterialSystemVtbl
{
    u8 m_pad00[0x370];
    ITexture* (*FindTexture)(void* self, const char* name, s32 group, s32 arg3, bool arg4, s32 flags);
};

struct IMaterialSystem
{
    IMaterialSystemVtbl* vtbl;
};

struct CModelRenderSystem
{
    u8 m_pad00[0x88];
    ITexture* m_pCubemap; // +0x88
};

extern "C" IMaterialSystem* g_pMaterialSystem_14D40B378;
} // namespace ModelRender5Impl

using namespace ModelRender5Impl;

// @decomp va=0x140728960 symbol=ModelRenderSystem_Vfunc5_140728960 status=cleaned name=CModelRenderSystem::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void ModelRenderSystem_Vfunc5_140728960(CModelRenderSystem* self)
{
    ITexture* oldTex = self->m_pCubemap;
    IMaterialSystem* matSys = g_pMaterialSystem_14D40B378;
    if (oldTex && matSys)
    {
        oldTex->vtbl->DecrementReferenceCount(oldTex, -1);
        self->m_pCubemap->vtbl->Release(self->m_pCubemap);
        matSys = g_pMaterialSystem_14D40B378;
        self->m_pCubemap = nullptr;
    }

    ITexture* newTex = matSys->vtbl->FindTexture(matSys, "engine/defaultcubemap", 12, 0, false, 0x4000000);
    self->m_pCubemap = newTex;
    if (newTex)
        newTex->vtbl->IncrementReferenceCount(newTex, -1);
}
} // namespace ag_u12

// --- Merged from c_client_ops_21.cpp ---
namespace ag_u13 {
// CNumericCounterAtlasFrameProxy Init and OnBind routines.

namespace NumericCounterAtlasFrameProxyImpl
{
struct KeyValues;

struct ProxyInput
{
    u8 m_pad00[0x18];
};

struct CNumericCounterAtlasFrameProxy
{
    void* vtbl;              // +0x00
    ProxyInput m_Value;      // +0x08
    ProxyInput m_DigitIndex; // +0x20
    ProxyInput m_ResultVar;  // +0x38
};

extern "C" bool ProxyInput_Init_1406E74C0(
    ProxyInput* input, void* mat, KeyValues* kv, const char* keyName, bool allowConst, float defVal);
extern "C" float ProxyInput_GetFloat_1406E76A0(ProxyInput* input);
extern "C" void ProxyInput_SetFloat_1406E7720(ProxyInput* input, float val);
} // namespace NumericCounterAtlasFrameProxyImpl

using namespace NumericCounterAtlasFrameProxyImpl;

// @decomp va=0x14073a680 symbol=NumericCounterAtlasFrameProxy_Init_14073A680 status=cleaned name=CNumericCounterAtlasFrameProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool NumericCounterAtlasFrameProxy_Init_14073A680(
    CNumericCounterAtlasFrameProxy* self, void* mat, KeyValues* kv)
{
    if (!ProxyInput_Init_1406E74C0(&self->m_Value, mat, kv, "value", true, 0.0f))
        return false;
    if (!ProxyInput_Init_1406E74C0(&self->m_DigitIndex, mat, kv, "digitIndex", true, 0.0f))
        return false;
    if (!ProxyInput_Init_1406E74C0(&self->m_ResultVar, mat, kv, "resultAtlasFrameIndexVar", false, 0.0f))
        return false;
    return true;
}

// @decomp va=0x14073a730 symbol=NumericCounterAtlasFrameProxy_OnBind_14073A730 status=cleaned name=CNumericCounterAtlasFrameProxy::OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void NumericCounterAtlasFrameProxy_OnBind_14073A730(CNumericCounterAtlasFrameProxy* self)
{
    s32 value = static_cast<s32>(ProxyInput_GetFloat_1406E76A0(&self->m_Value));
    s32 digitIndex = static_cast<s32>(ProxyInput_GetFloat_1406E76A0(&self->m_DigitIndex));

    s32 divisor = 1;
    for (s32 i = 0; i < digitIndex; ++i)
        divisor *= 10;

    s32 frame;
    if (value < divisor && digitIndex > 0)
        frame = 0;
    else
        frame = (value / divisor) % 10 + 1;

    ProxyInput_SetFloat_1406E7720(&self->m_ResultVar, static_cast<float>(frame));
}
} // namespace ag_u13

// --- Merged from c_client_ops_22.cpp ---
namespace ag_u14 {
// CPhysicsSystem::vfunc_7 releases active physics environment and clears state.

namespace PhysicsSys7Impl
{
struct IPhysicsVtbl
{
    u8 m_pad00[0x48];
    void (*DestroyEnvironment)(void* self, void* env);
    u8 m_pad50[0x10];
    void (*Reset)(void* self);
};

struct IPhysics
{
    IPhysicsVtbl* vtbl;
};

extern "C" IPhysics* g_pPhysics_14D4D96E8;
extern "C" void* g_pPhysEnv_14D4D96F0;
extern "C" s32 g_nPhysState_1422DC040;
extern "C" u32 g_nPhysHandle_16571040C;
extern "C" u8 g_bPhysFlag_14D4DD016;
extern "C" void* g_pPhysCache_1417242E8;
extern "C" u8 g_PhysBuffer_165710480[0x800];

extern "C" void PhysHandle_Release_14045BF20(u32 handle, s64 arg1, s64 arg2);
extern "C" void PhysSubsys_Shutdown_140A88000();
extern "C" void PhysCache_Clear_140A844A0(void* cache);
extern "C" void* memset(void* dst, s32 val, size_t n);
} // namespace PhysicsSys7Impl

using namespace PhysicsSys7Impl;

// @decomp va=0x1407377a0 symbol=PhysicsSystem_Shutdown_1407377A0 status=cleaned name=CPhysicsSystem::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void PhysicsSystem_Shutdown_1407377A0()
{
    g_nPhysState_1422DC040 = 0;
    g_pPhysics_14D4D96E8->vtbl->DestroyEnvironment(g_pPhysics_14D4D96E8, g_pPhysEnv_14D4D96F0);
    g_pPhysEnv_14D4D96F0 = nullptr;
    g_pPhysics_14D4D96E8->vtbl->Reset(g_pPhysics_14D4D96E8);

    if (g_nPhysHandle_16571040C)
    {
        PhysHandle_Release_14045BF20(g_nPhysHandle_16571040C, 0, -1);
        g_nPhysHandle_16571040C = 0;
    }

    g_bPhysFlag_14D4DD016 = 0;
    PhysSubsys_Shutdown_140A88000();
    PhysCache_Clear_140A844A0(g_pPhysCache_1417242E8);
    memset(g_PhysBuffer_165710480, 0, sizeof(g_PhysBuffer_165710480));
}
} // namespace ag_u14

// --- Merged from c_client_ops_23.cpp ---
namespace ag_u15 {
// C_PingTraceFilter::ShouldHitEntity implementation.

namespace PingTraceFilterImpl
{
struct C_BaseEntityVtbl
{
    u8 m_pad00[0x2C0];
    s32 (*GetTeamNumber)(void* self);
};

struct C_BaseEntity
{
    C_BaseEntityVtbl* vtbl;
};

struct IHandleEntityVtbl
{
    u8 m_pad00[0x30];
    C_BaseEntity* (*GetBaseEntity)(void* self);
};

struct IHandleEntity
{
    IHandleEntityVtbl* vtbl;
    s32 m_nEntIndex; // +0x08
};

struct IEntityListVtbl
{
    u8 m_pad00[0x28];
    IHandleEntity* (*GetHandleEntity)(void* self, const s32* index);
};

struct IEntityList
{
    IEntityListVtbl* vtbl;
};

struct C_PingTraceFilter
{
    u8 m_pad00[0x10];
    void* m_pInnerFilter;  // +0x10
    void* m_pPassEntity;   // +0x18
    s32 m_nCollisionGroup; // +0x20
    u8 m_pad24[0x04];
    s32 m_nTeam;           // +0x28
};

extern "C" IEntityList g_EntityList_1421B3FA8;
extern "C" bool BaseTraceFilter_ShouldHit_1408ADFF0(
    IHandleEntity* ent, void* inner, void* passEnt, s32 mask, s32 colGroup);
extern "C" bool TeamIsFriendly_14082D9C0(s32 teamA, s32 teamB);
} // namespace PingTraceFilterImpl

using namespace PingTraceFilterImpl;

// @decomp va=0x1408b5fb0 symbol=PingTraceFilter_ShouldHitEntity_1408B5FB0 status=cleaned name=C_PingTraceFilter::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool PingTraceFilter_ShouldHitEntity_1408B5FB0(
    C_PingTraceFilter* self, IHandleEntity* handleEnt, s32 contentsMask)
{
    if (!BaseTraceFilter_ShouldHit_1408ADFF0(handleEnt, self->m_pInnerFilter, self->m_pPassEntity, contentsMask, self->m_nCollisionGroup))
        return false;

    s32 idx = handleEnt->m_nEntIndex;
    IHandleEntity* found = g_EntityList_1421B3FA8.vtbl->GetHandleEntity(&g_EntityList_1421B3FA8, &idx);
    C_BaseEntity* ent = found ? found->vtbl->GetBaseEntity(found) : nullptr;
    s32 team = ent->vtbl->GetTeamNumber(ent);
    return !TeamIsFriendly_14082D9C0(team, self->m_nTeam);
}
} // namespace ag_u15

// --- Merged from c_client_ops_24.cpp ---
namespace ag_u16 {
// Looks up a settings asset handle in the open-addressed hash table.

namespace SettingsAsset8B37E0Impl
{
struct SettingsRecord
{
    u8 m_pad00[0x20];
    s32 m_nId; // +0x20
};

struct HashSlot
{
    u64 m_nKey;              // +0x00
    u64 m_pad08;
    SettingsRecord* m_pRec;  // +0x10
    u64 m_pad18;
};

struct SettingsHashTable
{
    u8 m_pad00[0x1000];
    HashSlot m_Slots[0x40000]; // +0x1000
};

extern "C" SettingsHashTable g_SettingsTable_16723FB30;
extern "C" u64 Settings_HashAssetName_140FB3590(const char* name);
extern "C" void ScriptError_1408DDB70(const char* fmt, const char* name);
} // namespace SettingsAsset8B37E0Impl

using namespace SettingsAsset8B37E0Impl;

static DECOMP_FORCEINLINE SettingsRecord* FindSettingsRecord(u64 key)
{
    u32 idx = static_cast<u32>(key) & 0x3FFFFu;
    for (;;)
    {
        u64 slotKey = g_SettingsTable_16723FB30.m_Slots[idx].m_nKey;
        if (slotKey == key)
            return g_SettingsTable_16723FB30.m_Slots[idx].m_pRec;
        if (!slotKey)
            return nullptr;
        idx = (idx + 1u) & 0x3FFFFu;
    }
}

// @decomp va=0x1408b37e0 symbol=Settings_GetAssetId_1408B37E0 status=cleaned name=sub_1408b37e0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Settings_GetAssetId_1408B37E0(const char* name)
{
    u64 key = Settings_HashAssetName_140FB3590(name);
    if (!key)
    {
        ScriptError_1408DDB70("Invalid settings asset \"%s\" (note: must be $\"settings/something.rpak\")", name);
        return -1;
    }

    return FindSettingsRecord(key)->m_nId;
}
} // namespace ag_u16

// --- Merged from c_client_ops_25.cpp ---
namespace ag_u17 {
// shared_vfunc_5ec2d0 ensures studio header is loaded and updates animation state.

namespace Shared5EC2D0Impl
{
struct IClientModelVtbl
{
    u8 m_pad00[0x58];
    void* (*GetModel)(void* self);
};

struct IClientModel
{
    IClientModelVtbl* vtbl;
};

struct C_BaseEntityVtbl
{
    u8 m_pad00[0x798];
    void (*ApplyHdr)(void* self, void* hdr, s32 seq, float cycle);
};

struct C_BaseEntity
{
    C_BaseEntityVtbl* vtbl;     // +0x00
    u8 m_pad08[0x08];
    IClientModel* m_pModel;     // +0x10
    u8 m_pad18[0xAC];
    float m_flCycle;            // +0xC4
    u8 m_padC8[0xAF8];
    u8 m_AnimSub[0x36C];        // +0xBC0
    s32 m_nSequence;            // +0xF2C
    u8 m_padF30[0x1B0];
    void* m_pStudioHdr;         // +0x10E0
};

extern "C" void Entity_LoadStudioHdr_1407CA870(C_BaseEntity* self);
extern "C" void Entity_StepAnim_1407C9A70(C_BaseEntity* self, s32 flag);
extern "C" void Entity_UpdateBones_1407CC1C0(C_BaseEntity* self);
extern "C" void Entity_PostAnim_1407CDBA0(C_BaseEntity* self);
extern "C" void AnimSub_Finalize_140898F30(void* animSub);
} // namespace Shared5EC2D0Impl

using namespace Shared5EC2D0Impl;

// @decomp va=0x1405ec2d0 symbol=Entity_UpdateAnim_1405EC2D0 status=cleaned name=shared_vfunc_5ec2d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Entity_UpdateAnim_1405EC2D0(C_BaseEntity* self)
{
    s32 seq = self->m_nSequence;
    float cycle = self->m_flCycle;
    if (!self->m_pStudioHdr)
    {
        IClientModel* mdl = reinterpret_cast<IClientModel*>(&self->m_pModel);
        if (mdl->vtbl->GetModel(mdl))
            Entity_LoadStudioHdr_1407CA870(self);
    }

    self->vtbl->ApplyHdr(self, self->m_pStudioHdr, seq, cycle);
    Entity_StepAnim_1407C9A70(self, 0);
    Entity_UpdateBones_1407CC1C0(self);
    Entity_PostAnim_1407CDBA0(self);
    AnimSub_Finalize_140898F30(self->m_AnimSub);
}
} // namespace ag_u17

// --- Merged from c_client_ops_26.cpp ---
namespace ag_u18 {
// Retrieves an entity attachment world-space transform matrix.

namespace Shared5EECD0Impl
{
struct Matrix3x4
{
    float m[3][4];
};

struct IClientModelVtbl
{
    u8 m_pad00[0x800];
    bool (*SetupBones)(void* self);
};

struct IClientModel
{
    IClientModelVtbl* vtbl;
};

struct AttachmentData
{
    Matrix3x4 m_Matrix; // +0x00 (0x30 bytes)
    u8 m_pad30[0x20];   // total 0x50 bytes
};

struct C_BaseEntity
{
    u8 m_pad00[0x1088];
    AttachmentData* m_pAttachments; // +0x1088
    u8 m_pad1090[0x10];
    s32 m_nAttachmentCount;         // +0x10A0
};

} // namespace Shared5EECD0Impl

using namespace Shared5EECD0Impl;

// @decomp va=0x1405eecd0 symbol=Entity_GetAttachmentMatrix_1405EECD0 status=cleaned name=shared_vfunc_5eecd0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Entity_GetAttachmentMatrix_1405EECD0(
    C_BaseEntity* self, s32 attachment, Matrix3x4* outMatrix)
{
    if (attachment < 1 || attachment > self->m_nAttachmentCount)
        return false;

    IClientModel* mdl = reinterpret_cast<IClientModel*>(reinterpret_cast<u8*>(self) - 0x10);
    if (!mdl->vtbl->SetupBones(mdl))
        return false;

    *outMatrix = self->m_pAttachments[attachment - 1].m_Matrix;
    return true;
}
} // namespace ag_u18

// --- Merged from c_client_ops_27.cpp ---
namespace ag_u19 {
// Sets a networked symbol index field with client prediction validation.

namespace Shared5F9E40Impl
{
struct CGlobalVars
{
    u8 m_pad00[0x34];
    s32 m_nMaxClients; // +0x34
};

struct C_BaseEntity
{
    u8 m_pad00[0x520];
    u8 m_bFlag520;     // +0x520
    u8 m_pad521[0x2DB];
    u8 m_bPredictable; // +0x7FC
    u8 m_pad7FD[0x64F];
    u16 m_nSymbol;     // +0xE4C
};

extern "C" CGlobalVars* g_pGlobals_14D4D9700;
extern "C" u8 g_bInPrediction_1423312E8;
extern "C" void ScriptError_1408DDB70(const char* msg);
extern "C" void Entity_OnSymbolChanged_14061A4D0(C_BaseEntity* self);
extern "C" u16 HashStringAligned_14046CD60(const char* str);
extern "C" u16 HashStringUnaligned_14046CD70(const char* str);
} // namespace Shared5F9E40Impl

using namespace Shared5F9E40Impl;

// @decomp va=0x1405f9e40 symbol=Entity_SetSymbolField_1405F9E40 status=cleaned name=sub_1405f9e40 subsys=client_entities
extern "C" DECOMP_NOINLINE void Entity_SetSymbolField_1405F9E40(C_BaseEntity* self, const char* str)
{
    if (g_pGlobals_14D4D9700->m_nMaxClients > 0)
    {
        if (self->m_bPredictable)
        {
            if (!g_bInPrediction_1423312E8)
            {
                ScriptError_1408DDB70("This field may be set on the client only in prediction.");
                return;
            }
        }
        else if (!self->m_bFlag520)
        {
            ScriptError_1408DDB70(
                "This is a non-predicted server entity. This field may be set on the client only on predicted entities, in prediction.");
            return;
        }
    }

    u16 (*hashFn)(const char*) = ((reinterpret_cast<uintptr_t>(str) & 3u) != 0)
        ? &HashStringUnaligned_14046CD70
        : &HashStringAligned_14046CD60;
    u16 sym = hashFn(str);
    if (self->m_nSymbol != sym)
    {
        self->m_nSymbol = sym;
        Entity_OnSymbolChanged_14061A4D0(self);
    }
}
} // namespace ag_u19
