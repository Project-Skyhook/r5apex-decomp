// Exact client entity helpers (wave 6H, batch 6).
#include "tier0/platform.h"
#include <stdarg.h>

namespace
{
struct EntInfo_e6 { u8* m_pEntity; s32 m_nSerial; u8 pad0C[0x14]; };

extern "C" {
    extern EntInfo_e6 g_EntList_e6[];
    bool sub_1407ce580(void* ctx, void* ent);

    void* sub_1401b5a00();
    int sub_1411abf48(u64 opts, char* buf, size_t count, const char* fmt, void* locale, va_list ap);

    void sub_14119ffd0(void* dst, s32 val, size_t len);
}

template <class T> static __forceinline T& F_e6(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<u8*>(p) + off); }

static __forceinline u8* ResolveH_e6(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfo_e6* info = &g_EntList_e6[h & 0xFFFFu];
    if (info->m_nSerial == static_cast<s32>(h >> 16))
        return info->m_pEntity;
    return nullptr;
}
} // namespace

// @decomp va=0x140867ba0 size=93 status=cleaned symbol=GetValidHandle_867ba0
extern "C" DECOMP_NOINLINE u8* GetValidHandle_867ba0(u8* self, u32 idx)
{
    u8* ent = ResolveH_e6(F_e6<u32>(self, 0x1704 + static_cast<u64>(idx) * 4));
    if (!sub_1407ce580(self + 0x16B0, ent))
        return nullptr;
    return ent;
}

// @decomp va=0x14074ea10 size=224 status=cleaned symbol=CMessageChars_vfunc_5
extern "C" DECOMP_NOINLINE s32 CMessageChars_vfunc_5(
    u8* self, f32 dur, s32 x, s32 y, s32 r, s32 g, s32 b, s32 a, s32 font, s32 mode, const char* fmt, ...)
{
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    u64* opts = static_cast<u64*>(sub_1401b5a00());
    sub_1411abf48(*opts | 1, buf, sizeof(buf), fmt, nullptr, args);
    va_end(args);
    buf[sizeof(buf) - 1] = '\0';

    void* panel = F_e6<void*>(self, 8);
    if (!panel)
        return y;
    using Fn = s32 (*)(void*, f32, ...);
    return reinterpret_cast<Fn>((*reinterpret_cast<void***>(panel))[0x778 / 8])(
        panel, dur, x, y, r, g, b, a, font, mode, buf);
}

// @decomp va=0x140806050 size=67 status=cleaned symbol=C_GameMovement_LevelInit
extern "C" DECOMP_NOINLINE void C_GameMovement_LevelInit(u8* self)
{
    self[0x620] = 0;
    F_e6<void*>(self, 0x08) = nullptr;
    sub_14119ffd0(self + 0x64, 0, 0x408);
    F_e6<u32>(self, 0x470) = 0;
    F_e6<u32>(self, 0x474) = 0;
    F_e6<u32>(self, 0x46C) = 0;
}
