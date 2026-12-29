// Client entity exact-matched netvar and emitter constructor helpers (wave 6H).
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct NetVarEntry
{
    u8 pad00[0x0C];
    s32 m_nType;
    s32 m_nOffset;
    u8 pad14[0x24];
};
static_assert(sizeof(NetVarEntry) == 0x38, "NetVarEntry stride");

struct EntInfo
{
    u8* m_pEntity;
    s32 m_nSerial;
    u8 pad0C[0x14];
};

extern "C" {
    bool sub_14088adf0(const char* name, s32* outIdx);
    void sub_1408ddb70(const char* fmt, ...);
    extern NetVarEntry g_NetVars_88b[];
    extern void* g_pNetVarMgr_88b;
    extern EntInfo g_EntList_88b[];

    extern void* g_vt_CSimpleEmitter;
    void sub_14072c850(void* p);
    void* sub_14072c760();
    void sub_14072f250(void* mgr, void* sub, void* self);
}

template <class T>
static __forceinline T& FieldRef(void* p, size_t off)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + off);
}
} // namespace

// @decomp va=0x14088b040 size=164 status=cleaned symbol=GetNetVarEntity_88b040
extern "C" DECOMP_NOINLINE u8* GetNetVarEntity_88b040(const char* name)
{
    s32 idx;
    if (!sub_14088adf0(name, &idx))
        return nullptr;
    u8* res = nullptr;
    if (g_NetVars_88b[idx].m_nType != 7)
    {
        sub_1408ddb70("Network var \"%s\" is not an entity", name);
    }
    else
    {
        using GetHandleFn = u32* (__fastcall*)(void*, s32*, s32);
        u32* ph = (*reinterpret_cast<GetHandleFn**>(g_pNetVarMgr_88b))[0x768 / 8](
            g_pNetVarMgr_88b, &idx, g_NetVars_88b[idx].m_nOffset);
        if (*ph != 0xFFFFFFFFu)
        {
            EntInfo* info = &g_EntList_88b[*ph & 0xFFFFu];
            if (info->m_nSerial == static_cast<s32>(*ph >> 16))
                res = info->m_pEntity;
        }
    }
    return res;
}

// @decomp va=0x140736a10 size=103 status=cleaned symbol=CSimpleEmitter_ctor
extern "C" DECOMP_NOINLINE u8* CSimpleEmitter_ctor(u8* self)
{
    FieldRef<void*>(self, 0) = &g_vt_CSimpleEmitter;
    sub_14072c850(self + 0x10);
    FieldRef<const char*>(self, 0x08) = "CSimpleEmitter";
    _ReadWriteBarrier();
    FieldRef<u64>(self, 0x140) = 0;
    FieldRef<u32>(self, 0x148) = 0;
    _ReadWriteBarrier();
    FieldRef<u64>(self, 0x14C) = 2;
    sub_14072f250(sub_14072c760(), self + 0x10, self);
    return self;
}
