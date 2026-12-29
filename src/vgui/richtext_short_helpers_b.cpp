// Short thread-safe vgui::RichText virtual dispatch helpers
#include "tier0/platform.h"
#include <intrin.h>
#include <cstddef>

namespace vgui
{
class RichTextThreadSafeLayout;
struct KeyValuesRT;
struct CriticalSection;
struct PackedColor { u32 rgba; };
}

using vgui::RichTextThreadSafeLayout;

extern "C" __declspec(dllimport) void EnterCriticalSection(vgui::CriticalSection*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(vgui::CriticalSection*);

namespace
{
struct LockedPanel
{
    RichTextThreadSafeLayout* panel;
    vgui::CriticalSection* mutex;

    FORCEINLINE explicit LockedPanel(RichTextThreadSafeLayout* self)
    {
        // Compute the enclosing panel from its mutex before entering the lock.
        // The unsigned intrinsics preserve both addresses during register allocation.
        constexpr size_t offset = 0x3c8;
        u64 address, owner;
        _addcarry_u64(0, reinterpret_cast<u64>(self), offset, &address);
        _subborrow_u64(0, address, offset, &owner);
        panel = reinterpret_cast<RichTextThreadSafeLayout*>(owner);
        mutex = reinterpret_cast<vgui::CriticalSection*>(address);
        EnterCriticalSection(mutex);
    }

    FORCEINLINE ~LockedPanel() { LeaveCriticalSection(mutex); }

    LockedPanel(const LockedPanel&) = delete;
    LockedPanel& operator=(const LockedPanel&) = delete;
};
}

extern "C" void RichTextCommon_1404DDB50(RichTextThreadSafeLayout*, int, int);

// @decomp va=0x1404e1040 symbol=RichTextThreadSafe_vfunc_107 status=cleaned name=vgui::RichTextThreadSafe::vfunc_107 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_107(RichTextThreadSafeLayout* self, int first, int second)
{
    LockedPanel lock(self);
    RichTextCommon_1404DDB50(lock.panel, first, second);
}

extern "C" void RichTextCommon_1404DAF90(RichTextThreadSafeLayout*, int, int);

// @decomp va=0x1404e12e0 symbol=RichTextThreadSafe_vfunc_11 status=cleaned name=vgui::RichTextThreadSafe::vfunc_11 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_11(RichTextThreadSafeLayout* self, int first, int second)
{
    LockedPanel lock(self);
    RichTextCommon_1404DAF90(lock.panel, first, second);
}

extern "C" void RichTextCommon_1404DC760(RichTextThreadSafeLayout*, void*, void*);

// @decomp va=0x1404e1610 symbol=RichTextThreadSafe_vfunc_290 status=cleaned name=vgui::RichTextThreadSafe::vfunc_290 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_290(RichTextThreadSafeLayout* self, void* first, void* second)
{
    LockedPanel lock(self);
    RichTextCommon_1404DC760(lock.panel, first, second);
}

extern "C" void RichTextCommon_1404DBB90(RichTextThreadSafeLayout*, int, int);

// @decomp va=0x1404e1740 symbol=RichTextThreadSafe_vfunc_294 status=cleaned name=vgui::RichTextThreadSafe::vfunc_294 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_294(RichTextThreadSafeLayout* self, int first, int second)
{
    LockedPanel lock(self);
    RichTextCommon_1404DBB90(lock.panel, first, second);
}

extern "C" void RichTextCommon_InsertChar(RichTextThreadSafeLayout*, wchar_t ch);

// @decomp va=0x1404e01f0 symbol=RichTextThreadSafe_vfunc_250 status=cleaned name=vgui::RichTextThreadSafe::vfunc_250 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_250(RichTextThreadSafeLayout* self, wchar_t ch)
{
    LockedPanel lock(self);
    RichTextCommon_InsertChar(lock.panel, ch);
}

extern "C" void RichTextCommon_SetVerticalScrollbar(RichTextThreadSafeLayout*, bool visible);

// @decomp va=0x1404e06e0 symbol=RichTextThreadSafe_vfunc_266 status=cleaned name=vgui::RichTextThreadSafe::vfunc_266 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_266(RichTextThreadSafeLayout* self, bool visible)
{
    LockedPanel lock(self);
    RichTextCommon_SetVerticalScrollbar(lock.panel, visible);
}

extern "C" void RichTextCommon_1404DC4D0(RichTextThreadSafeLayout*, float delay, float duration);

// @decomp va=0x1404e0820 symbol=RichTextThreadSafe_vfunc_270 status=cleaned name=vgui::RichTextThreadSafe::vfunc_270 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_270(RichTextThreadSafeLayout* self, float delay, float duration)
{
    LockedPanel lock(self);
    RichTextCommon_1404DC4D0(lock.panel, delay, duration);
}

extern "C" void Panel_1404C91E0(RichTextThreadSafeLayout*);

namespace
{
template<class T>
static FORCEINLINE T& Field(RichTextThreadSafeLayout* panel, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<u8*>(panel) + offset);
}

template<unsigned Offset, class... Args>
static FORCEINLINE void Dispatch(RichTextThreadSafeLayout* panel, Args... args)
{
    using Method = void (*)(RichTextThreadSafeLayout*, Args...);
    reinterpret_cast<Method>((*reinterpret_cast<void***>(panel))[Offset / 8])(panel, args...);
}
}

// @decomp va=0x1404e02e0 symbol=RichTextThreadSafe_vfunc_253 status=cleaned name=vgui::RichTextThreadSafe::vfunc_253 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_253(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    auto** methods = *reinterpret_cast<void***>(lock.panel);
    Field<int>(lock.panel, 0x304) = -1;
    using Repaint = void (*)(RichTextThreadSafeLayout*);
    reinterpret_cast<Repaint>(methods[5])(lock.panel);
}

// @decomp va=0x1404e0ec0 symbol=RichTextThreadSafe_vfunc_281 status=cleaned name=vgui::RichTextThreadSafe::vfunc_281 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_281(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    auto** methods = *reinterpret_cast<void***>(lock.panel);
    Field<u8>(lock.panel, 0x3a0) = 1;
    using Repaint = void (*)(RichTextThreadSafeLayout*);
    reinterpret_cast<Repaint>(methods[5])(lock.panel);
}

// @decomp va=0x1404e0ca0 symbol=RichTextThreadSafe_vfunc_139 status=cleaned name=vgui::RichTextThreadSafe::vfunc_139 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_139(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    Panel_1404C91E0(lock.panel);
    Dispatch<0x28>(lock.panel);
}

// @decomp va=0x1404e0e70 symbol=RichTextThreadSafe_vfunc_280 status=cleaned name=vgui::RichTextThreadSafe::vfunc_280 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_280(RichTextThreadSafeLayout* self, void* data)
{
    LockedPanel lock(self);
    Dispatch<0x778>(lock.panel, data);
}

// @decomp va=0x1404e0f50 symbol=RichTextThreadSafe_vfunc_113 status=cleaned name=vgui::RichTextThreadSafe::vfunc_113 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_113(RichTextThreadSafeLayout* self, int delta)
{
    LockedPanel lock(self);
    Dispatch<0x848>(lock.panel, delta * 3);
}

// @decomp va=0x1404e1340 symbol=RichTextThreadSafe_vfunc_103 status=cleaned name=vgui::RichTextThreadSafe::vfunc_103 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_103(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    Dispatch<0x28>(lock.panel);
}
