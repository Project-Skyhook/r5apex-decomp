// Client entity exact-matched message dispatch and entity constructor helpers (wave 6H).
#include "tier0/platform.h"
#include <stdarg.h>

namespace
{
extern "C" {
    void* sub_1406928a0(void* self);
    extern void* g_vt_696_0;
    extern void* g_vt_696_10;
    extern void* g_vt_696_18;
    extern void* g_vt_696_20;
    extern void* g_vt_696_28;
}

template <class T>
static __forceinline T& FieldRef(void* p, size_t off)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + off);
}
} // namespace

// @decomp va=0x14074eba0 size=107 status=cleaned symbol=CMessageChars_vfunc_3
extern "C" DECOMP_NOINLINE void CMessageChars_vfunc_3(
    void* self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    using Fn = void (*)(void*, f32, ...);
    reinterpret_cast<Fn>((*reinterpret_cast<void***>(self))[0x28 / 8])(
        self, 0.0f, a1, a2, a3, a4, a5, a6, a7, a8, fmt, args);
    va_end(args);
}

// @decomp va=0x1406961d0 size=96 status=cleaned symbol=InitEnt_6961d0
extern "C" DECOMP_NOINLINE u8* InitEnt_6961d0(u8* self)
{
    sub_1406928a0(self);
    FieldRef<u32>(self, 0x13D0) = 4;
    FieldRef<void*>(self, 0x00) = &g_vt_696_0;
    FieldRef<void*>(self, 0x10) = &g_vt_696_10;
    FieldRef<void*>(self, 0x18) = &g_vt_696_18;
    FieldRef<void*>(self, 0x20) = &g_vt_696_20;
    FieldRef<void*>(self, 0x28) = &g_vt_696_28;
    FieldRef<u32>(self, 0x13C8) = 0;
    FieldRef<u32>(self, 0x13CC) = 0;
    return self;
}
