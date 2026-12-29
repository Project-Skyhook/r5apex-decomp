// @decomp-ltcg
// Applies client damage hit feedback to the active weapon and its owning player UI panels.
#include "tier0/platform.h"

namespace
{
struct EventRecord
{
    u8 pad_00[0x7C];
    int m_nDamage7C; // +0x7C
    int m_nDamage80; // +0x80
};

struct CClientEntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    u8 pad[0x14];
};

struct CStringInfo
{
    u8 pad_00[0x1E8];
    const char* m_pszName;
    u8 pad_1F0[0x10];
    u64 m_nLen;
};

struct C_SubObj
{
    struct VTable
    {
        void* pad0[0x550 / 8];
        void (*NotifyHit)(C_SubObj*);
    }* vtable;
};

struct C_OwnerEnt
{
    struct VTable
    {
        void* pad0[0x4B8 / 8];
        bool (*IsSpecial)(C_OwnerEnt*);
        void* pad1[(0x550 - 0x4C0) / 8];
        u8* (*GetPlayerData)(C_OwnerEnt*);
    }* vtable;
};

struct C_Target
{
    u8 pad_00[0x1300];
    u32 m_hOwner;        // +0x1300
    u8 pad_1304[0x16BC];
    u32 m_nSlot;         // +0x29C0
    u8 pad_29C4[0xBC];
    u8* m_pAttachUI;     // +0x2A80
};

struct C_TargetHolder
{
    struct VTable
    {
        void* pad0[0x608 / 8];
        C_Target* (*GetTarget)(C_TargetHolder*);
    }* vtable;
};
} // namespace

extern "C" CClientEntInfo g_Global_141F33F58[];
extern "C" const char g_Global_141324120[];

extern "C" int sub_14066D190(u8* playerData);
extern "C" C_SubObj* sub_14066CF20(u8* playerData);
extern "C" CStringInfo* sub_140B1AFC0_Real(int idx);

static DECOMP_NOINLINE CStringInfo* sub_140B1AFC0(void*, int idx)
{
    return sub_140B1AFC0_Real(idx);
}
extern "C" void sub_1409049E0_Real(void* ui, const char* text, bool flag, bool a6);

static DECOMP_NOINLINE void sub_1409049E0(void* ui, const char* text, bool flag, u64, u64, bool a6)
{
    sub_1409049E0_Real(ui, text, flag, a6);
}
extern "C" __declspec(dllexport) void Keep_9049E0(void* u, const char* t, bool f, u64 a4, u64 a5, bool a6)
{
    sub_1409049E0(u, t, f, a4, a5, a6);
}

static FORCEINLINE u8* LookupEnt(const u32& handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const CClientEntInfo* info = &g_Global_141F33F58[handle & 0xFFFF];
    if (info->m_SerialNumber != static_cast<int>(handle >> 16))
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x1409ffd00 symbol=Func_1409FFD00 status=cleaned name=sub_1409ffd00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_1409FFD00(EventRecord* rec, C_TargetHolder* holder)
{
    C_Target* target = holder->vtable->GetTarget(holder);
    C_OwnerEnt* owner = reinterpret_cast<C_OwnerEnt*>(LookupEnt(target->m_hOwner));
    if (!owner || !owner->vtable->IsSpecial(owner))
        return;

    u8* playerData = owner->vtable->GetPlayerData(owner);
    if (sub_14066D190(playerData) == 5)
    {
        C_SubObj* sub = sub_14066CF20(playerData);
        if (sub)
            sub->vtable->NotifyHit(sub);
    }

    u32 slot = target->m_nSlot;
    u8* slotEnt = nullptr;
    if (slot < 3)
    {
        slotEnt = LookupEnt(reinterpret_cast<u32*>(playerData + 0x2848)[slot]);
    }

    if (target->m_pAttachUI && rec->m_nDamage7C > 0)
    {
        CStringInfo* info = sub_140B1AFC0(nullptr, rec->m_nDamage7C);
        const char* text = g_Global_141324120;
        if (info->m_nLen)
            text = info->m_pszName;
        sub_1409049E0(target->m_pAttachUI + 0x820, text, true, 0, 0, true);
    }

    if (slotEnt && rec->m_nDamage80 > 0)
    {
        CStringInfo* info = sub_140B1AFC0(nullptr, rec->m_nDamage80);
        const char* text = g_Global_141324120;
        if (info->m_nLen)
            text = info->m_pszName;
        sub_1409049E0(slotEnt + 0x820, text, true, 0, 0, true);
    }
}
