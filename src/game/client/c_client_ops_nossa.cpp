// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/script_instance.h"

// --- Merged from c_client_ops_nossa.cpp ---
namespace ag_u0 {
// Client entities (no SSA optimizer): shared client CreateMove entry point
// and legacy particle effect binding transform builder.

namespace AgW1bClientNoSSA
{

struct EntityHandle
{
    union
    {
        u32 raw;
        struct
        {
            u16 index;
            u16 serial;
        };
    };
};

struct EntHandleEntry
{
    u8* ptr;
    s32 serial;
    u8 pad[20];
};

struct Globals
{
    u8 pad[0x10];
    float m_flCurTime;
};

struct Matrix3x4
{
    union
    {
        float rows[3][4];
        u64 pairs[6];
    };
};

struct Vector
{
    float x, y, z;
};

struct BeamSubVtbl
{
    u8 pad[0x38];
    const Vector* (*GetOrigin)(void*);
};

struct BeamSub
{
    BeamSubVtbl* vtbl;
};

struct BeamObj
{
    u8 pad[0x90];
    BeamSub* sub;
};

extern "C"
{
    extern volatile EntityHandle g_GlobalHandle_141732B04;
    extern EntHandleEntry g_EntHandles_141F33F58[];
    extern u8 g_MoveFlag_14D40B3FB;
    extern float g_MoveCurTime_14D40BAD0;
    extern Globals* g_pGlobals_14171F448;
    extern Matrix3x4 g_BeamMat_16A2B5CB0;

    bool CreateMove_1406716A0(void* ent, float dt, void* cmd);
}

static __forceinline u8* LookupLocalB()
{
    u32 h = g_GlobalHandle_141732B04.raw;
    if (h != 0xffffffffu)
    {
        EntHandleEntry* e = &g_EntHandles_141F33F58[static_cast<u16>(h)];
        if (e->serial == g_GlobalHandle_141732B04.serial)
            return e->ptr;
    }
    return nullptr;
}

} // namespace AgW1bClientNoSSA

using namespace AgW1bClientNoSSA;

// @decomp va=0x1405ccde0 symbol=ClientModeShared_CreateMove_1405CCDE0 status=cleaned name=ClientModeShared::CreateMove subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientModeShared_CreateMove_1405CCDE0(void*, float dt, void* cmd)
{
    g_MoveFlag_14D40B3FB = 1;
    g_MoveCurTime_14D40BAD0 = g_pGlobals_14171F448->m_flCurTime;
    u8* ent = LookupLocalB();
    if (ent)
        return CreateMove_1406716A0(ent, dt, cmd);
    return true;
}

// @decomp va=0x14072cb50 symbol=CLegacyParticleEffectBinding_vfunc24_14072CB50 status=cleaned name=CLegacyParticleEffectBinding::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE Matrix3x4* CLegacyParticleEffectBinding_vfunc24_14072CB50(BeamObj* self)
{
    Matrix3x4& m = g_BeamMat_16A2B5CB0;
    m.pairs[0] = 0;
    m.pairs[2] = 0;
    m.pairs[5] = 0;
    m.rows[0][0] = 1.0f;
    m.rows[1][1] = 1.0f;
    m.rows[2][2] = 1.0f;
    m.pairs[1] = 0;
    m.pairs[3] = 0;
    m.pairs[4] = 0;
    const Vector* origin = self->sub->vtbl->GetOrigin(self->sub);
    m.rows[0][3] = origin->x;
    m.rows[1][3] = origin->y;
    m.rows[2][3] = origin->z;
    return &m;
}
} // namespace ag_u0

// --- Merged from c_client_ops_nossa_2.cpp ---
namespace ag_u1 {
// Client entities (< 200 B): override table integer getters indexed by mode.

namespace AgW1cNoSSA
{

struct OverrideEntry
{
    s32 val0;
    s32 val1;
    u8 pad08[0x10];
};

struct TargetOwnerVtbl
{
    u8 pad00[0x4b8];
    bool (*IsLocal)(void* self);
};

struct TargetPlayer
{
    TargetOwnerVtbl* vtbl;
    u8 pad08[0x986];
    u8 dirty;
    u8 pad98F[0x2641];
    u32 hTarget;
    u8 pad2FD4[0xabf];
    u8 flagB;
};

struct PackedHandle20
{
    u8 pad00[0x20];
    u32 hPacked;
};

extern "C" u8 __ImageBase;
extern "C" void ThunkTarget_1405CC6F0(u8* self, void* a, void* b);
extern "C" void Player_NotifyTarget_14066CFF0(TargetPlayer* player);

} // namespace AgW1cNoSSA

using namespace AgW1cNoSSA;

// @decomp va=0x1406ce200 symbol=GetOverrideVal0_1406CE200 status=cleaned name=sub_1406ce200 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 GetOverrideVal0_1406CE200(u8* self)
{
    s64 mode = *reinterpret_cast<s32*>(self + 0xa14);
    if (static_cast<u32>(mode) <= 3 && reinterpret_cast<const u8*>(&__ImageBase + 0x28590b18)[mode])
        return reinterpret_cast<const OverrideEntry*>(&__ImageBase + 0x281a0f30)[mode].val0;
    return *reinterpret_cast<s32*>(self + 0xa00);
}

// @decomp va=0x1406ce230 symbol=GetOverrideVal1_1406CE230 status=cleaned name=sub_1406ce230 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 GetOverrideVal1_1406CE230(u8* self)
{
    s64 mode = *reinterpret_cast<s32*>(self + 0xa14);
    if (static_cast<u32>(mode) <= 3 && reinterpret_cast<const u8*>(&__ImageBase + 0x28590b18)[mode])
        return reinterpret_cast<const OverrideEntry*>(&__ImageBase + 0x281a0f30)[mode].val1;
    return *reinterpret_cast<s32*>(self + 0xa04);
}

// @decomp va=0x140715c30 symbol=Shared_Vfunc_140715C30 status=cleaned name=shared_vfunc_715c30 subsys=client_entities
extern "C" DECOMP_NOINLINE void Shared_Vfunc_140715C30(u8* self, void* a, void* b)
{
    if (!(self - 0x10))
        self = nullptr;
    ThunkTarget_1405CC6F0(self, a, b);
}

// @decomp va=0x1406787f0 symbol=Player_SetTargetFromPacked_1406787F0 status=cleaned name=sub_1406787f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Player_SetTargetFromPacked_1406787F0(PackedHandle20* src, TargetPlayer* player)
{
    u32 raw = src->hPacked;
    u32 unpacked;
    if (raw == 0xffffffu)
        unpacked = 0xffffffffu;
    else
        unpacked = (raw & 0x3fffu) | ((raw * 4) & 0xffff0000u);
    if (unpacked == player->hTarget)
        return;
    u32 lo = (unpacked == 0xffffffffu) ? 0xffffu : (unpacked & 0xffffu);
    player->hTarget = lo | (unpacked & 0xffff0000u);
    if (player->vtbl->IsLocal(player) && player->flagB)
    {
        Player_NotifyTarget_14066CFF0(player);
        player->dirty = 1;
    }
}
} // namespace ag_u1

// --- Merged from c_client_ops_nossa_3.cpp ---
namespace ag_u2 {
// Client entities (< 200 B): sort comparator matched under /d2SSAOptimizer-.

namespace AgW1dNossa
{

struct SortEntry
{
    s32 a;
    s32 b;
    s16 c;
    u16 d;
    u8 pad0C[0x54];
    u64 e;
    u8 pad68[0x3f];
    u8 flags;
};

} // namespace AgW1dNossa

using namespace AgW1dNossa;

// @decomp va=0x1407291e0 symbol=CompareSortEntries_1407291E0 status=cleaned name=sub_1407291e0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CompareSortEntries_1407291E0(const SortEntry* lhs, const SortEntry* rhs)
{
    u32 lf = lhs->flags;
    u32 rf = rhs->flags;
    if ((lf ^ rf) & 1)
        return !(lf & 1);
    if (lhs->c != rhs->c)
        return lhs->c > rhs->c;
    if (lhs->d != rhs->d)
        return lhs->d > rhs->d;
    if (lhs->e != rhs->e)
        return lhs->e > rhs->e;
    if (lhs->a != rhs->a)
        return lhs->a > rhs->a;
    return lhs->b > rhs->b;
}
} // namespace ag_u2

// --- Merged from c_client_ops_nossa_4.cpp ---
namespace ag_u3 {
// Client entity helpers compiled with SSA optimizer disabled.

namespace
{
struct CVarInt_s1
{
    u8 pad00[0x6C];
    s32 m_nValue;
};

struct Entry_912a40_s1
{
    u8 pad00[0x0C];
    u8 m_bActive;
    u8 pad0D[0x0F];
    u32 m_nFlags;
};
static_assert(sizeof(Entry_912a40_s1) == 0x20, "Entry_912a40 size");

extern "C" {
    extern CVarInt_s1* g_pCVar_912a40_s1;
    extern u32 g_nCount_912a40_s1;
    extern Entry_912a40_s1* g_pEntries_912a40_s1;
    extern u32* g_pRefs_912a40_s1;
}
} // namespace

// @decomp va=0x140912a40 size=105 status=cleaned symbol=MarkStaleEntries_912a40
extern "C" DECOMP_NOINLINE void MarkStaleEntries_912a40()
{
    u32 count = g_nCount_912a40_s1;
    s32 maxAge = g_pCVar_912a40_s1->m_nValue;
    if (maxAge < 0)
        maxAge = 0;
    if (count == 0)
        return;
    Entry_912a40_s1* entry = g_pEntries_912a40_s1;
    u32* ref = g_pRefs_912a40_s1;
    for (u32 i = 0; i < count; ++i, ++entry, ++ref)
    {
        if (entry->m_bActive && (*ref - (entry->m_nFlags & 0xFFu)) > static_cast<u32>(maxAge))
            entry->m_nFlags |= 0x80000000u;
        else
            entry->m_nFlags &= 0x7FFFFFFFu;
    }
}
} // namespace ag_u3

// --- Merged from c_client_ops_nossa_5.cpp ---
namespace ag_u4 {
// Client entity player string getter.

using namespace ScriptBinding;

namespace AgW6kPlayerStr
{
using Entity = u8;
struct Entry { Entity* entity; u32 serial; u8 reserved[20]; };
struct Handle { union { u32 raw; struct { u16 index, serial; }; }; };

extern "C"
{
    extern Entry g_entries_141f33f58[];
    extern Handle g_handle_141732b04;
    extern void* g_pMgr_14d414740;
    extern const char g_empty_141324120[];

    void SQ_PushString_141061a50(VM*, const char*, int);
    const char* GetPlayerString_14068db80(VM*, int);
}

static FORCEINLINE Entity* CurrentPlayer()
{
    u32 raw = g_handle_141732b04.raw;
    if (raw != 0xffffffff)
    {
        Entry& slot = g_entries_141f33f58[u16(raw)];
        if (slot.serial == static_cast<volatile u16&>(g_handle_141732b04.serial))
            return slot.entity;
    }
    return nullptr;
}
} // namespace AgW6kPlayerStr

using namespace AgW6kPlayerStr;

// @decomp va=0x1407aa680 symbol=sub_1407aa680 status=cleaned name=sub_1407aa680 subsys=client_entities
extern "C" DECOMP_NOINLINE int sub_1407aa680(VM* vm)
{
    Entity* player = CurrentPlayer();
    const char* name = (player && g_pMgr_14d414740)
        ? GetPlayerString_14068db80(vm, *reinterpret_cast<int*>(player + 0x38))
        : g_empty_141324120;
    SQ_PushString_141061a50(vm, name, -1);
    return Finish(vm, 1);
}
} // namespace ag_u4
