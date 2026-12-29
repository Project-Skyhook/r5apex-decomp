// @decomp-flags /fp:precise
// Server entity filters, pusher enumerators, debug overlays, and script random push.

#include "tier0/platform.h"

namespace AgW6AEntityHelpers
{
struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;             // +0x08
    u8 pad0c[0x4c];
    s16 m_edict;            // +0x58
};

struct EntInfo
{
    CBaseEntity* m_pEntity;
    u32 m_SerialNumber;
    u32 pad;
    u8 rest[0x20];
};

struct SQRefObj
{
    void** vtbl;
    u32 uiRef;
};

struct SQObject16
{
    u32 type;
    u32 pad04;
    union
    {
        s32 nVal;
        u64 uVal;
        SQRefObj* pObj;
    };
};

extern "C"
{
    extern EntInfo g_EntList_14241F1A8[];
    extern void* g_pRandomStream_14241D000;

    void VehiclePusherEnum_140E3EEB0(void* ctx, CBaseEntity* ent, void* extra);
    void PusherEnum_140DD8960(void* ctx, CBaseEntity* ent);
    s32 DebugOverlayBase_140CE5C70(u8* self);
    void V_snprintf_14047CBE0(char* buf, s64 size, const char* fmt, ...);
    void DrawOverlayText_140CE53E0(u8* self, s32 line, const char* text, float dur, s32 r, s32 g, s32 b, s32 a);
    bool SqGetEntity_1410586E0(u8* vm, u8** outEnt);
    void PushEnt_140B38440(u8* vm, u8* ent);
    void ThrowError_141055B50(void* stack, u8* vm);
}

static __forceinline CBaseEntity* ResolveEHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        EntInfo* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == (h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140cb4e60 symbol=CEntityFilter_Check_140CB4E60 status=cleaned name=sub_140cb4e60 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CEntityFilter_Check_140CB4E60(u8* self, CBaseEntity* ent)
{
    if (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(ent) + 0x5e0) & 0x1000u)
    {
        bool ok = reinterpret_cast<bool (*)(CBaseEntity*)>(ent->vftable[0x230 / 8])(ent);
        *reinterpret_cast<CBaseEntity**>(self + 8) = ok ? ent : nullptr;
        return false;
    }
    return true;
}

// @decomp va=0x140e3efd0 symbol=CVehiclePusherFinderEnum_vfunc_1_140E3EFD0 status=cleaned name=CVehiclePusherFinderEnum::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CVehiclePusherFinderEnum_vfunc_1_140E3EFD0(u8* self, CBaseEntity* handleHolder)
{
    CBaseEntity* ent = ResolveEHandle(handleHolder->m_hEnt);
    VehiclePusherEnum_140E3EEB0(*reinterpret_cast<void**>(self + 8), ent, self + 0x10);
}

// @decomp va=0x140dd8b90 symbol=CPusherFinderEnum_vfunc_1_140DD8B90 status=cleaned name=CPusherFinderEnum::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPusherFinderEnum_vfunc_1_140DD8B90(u8* self, CBaseEntity* handleHolder)
{
    CBaseEntity* ent = ResolveEHandle(handleHolder->m_hEnt);
    PusherEnum_140DD8960(*reinterpret_cast<void**>(self + 8), ent);
}

// @decomp va=0x140d2a5d0 symbol=CBaseEntity_FilterCheck_140D2A5D0 status=cleaned name=shared_vfunc_d2a5d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CBaseEntity_FilterCheck_140D2A5D0(u8* self, void* a, void* b, void* c, void* d)
{
    void* inner = *reinterpret_cast<void**>(self + 8);
    if (inner && reinterpret_cast<bool (*)(void*, void*, void*, void*, void*)>(
                     static_cast<void**>(*static_cast<void**>(inner))[0x20 / 8])(inner, a, b, c, d))
        return true;
    return false;
}

// @decomp va=0x140c45a70 symbol=SQVM_PushRandomInt_140C45A70 status=cleaned name=sub_140c45a70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQVM_PushRandomInt_140C45A70(u8* vm)
{
    SQObject16 obj;
    obj.type = 0x5000002u;
    obj.pad04 = 0;
    obj.uVal = 0;
    auto* rnd = reinterpret_cast<u8*>(&g_pRandomStream_14241D000);
    obj.nVal = (*reinterpret_cast<s32 (**)(u8*)>(*reinterpret_cast<u8**>(rnd) + 0x28))(rnd);
    s32 top = *reinterpret_cast<s32*>(vm + 0x78);
    *reinterpret_cast<s32*>(vm + 0x78) = top + 1;
    auto* slot = *reinterpret_cast<SQObject16**>(vm + 0x88) + static_cast<u32>(top);
    if (slot->type & 0x08000000u)
    {
        SQRefObj* old = slot->pObj;
        *slot = obj;
        if (--old->uiRef == 0)
            reinterpret_cast<void (*)(SQRefObj*)>(old->vtbl[1])(old);
        return 1;
    }
    *slot = obj;
    return 1;
}

// @decomp va=0x140d4d2b0 symbol=CBreakable_DrawDebugTextOverlays_140D4D2B0 status=cleaned name=CBreakable::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CBreakable_DrawDebugTextOverlays_140D4D2B0(u8* self)
{
    s32 line = DebugOverlayBase_140CE5C70(self);
    if (!(*reinterpret_cast<u8*>(self + 0x5e0) & 1))
        return line;
    char buf[0x200];
    if (*reinterpret_cast<s32*>(self + 0x488) != 0)
    {
        V_snprintf_14047CBE0(buf, sizeof(buf), "Health: %i", *reinterpret_cast<s32*>(self + 0x48c));
        DrawOverlayText_140CE53E0(self, line, buf, 0.0f, 0xff, 0xff, 0xff, 0xff);
        ++line;
    }
    const char* propData = *reinterpret_cast<const char**>(self + 0xbf8);
    if (propData)
    {
        V_snprintf_14047CBE0(buf, sizeof(buf), "Base PropData: %s", propData);
        DrawOverlayText_140CE53E0(self, line, buf, 0.0f, 0xff, 0xff, 0xff, 0xff);
        return line + 1;
    }
    return line;
}

// @decomp va=0x140e6d390 symbol=SQ_GetSubEnt67A0_140E6D390 status=cleaned name=sub_140e6d390 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetSubEnt67A0_140E6D390(u8* vm)
{
    u8* target;
    if (!SqGetEntity_1410586E0(vm, &target))
        return -1;
    u8* subEnt;
    if (target[0x67b8] != 0)
    {
        u32 h = *reinterpret_cast<u32*>(target + 0x67a0);
        if (h != 0xffffffffu)
        {
            EntInfo* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
            subEnt = (info->m_SerialNumber == (h >> 16)) ? reinterpret_cast<u8*>(info->m_pEntity) : nullptr;
        }
        else
        {
            subEnt = nullptr;
        }
    }
    else
    {
        subEnt = nullptr;
    }
    PushEnt_140B38440(vm, subEnt);
    u8* shared = *reinterpret_cast<u8**>(vm + 0x60);
    if (*reinterpret_cast<s32*>(shared + 0x4438) == 0)
        return 1;
    ThrowError_141055B50(*reinterpret_cast<void**>(shared + 0x4428), vm);
    return -1;
}

} // namespace AgW6AEntityHelpers
