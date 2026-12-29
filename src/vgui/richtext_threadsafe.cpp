// Thread-safe vgui::RichText virtual dispatch forwarders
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

extern "C" void RichTextCommon_1404DB0D0(vgui::RichTextThreadSafeLayout* self, const char* text); // 0x1404db0d0

// @decomp va=0x1404dfe30 symbol=RichTextThreadSafe_vfunc_240 status=cleaned name=vgui::RichTextThreadSafe::vfunc_240 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_240(RichTextThreadSafeLayout* self, const char* text)
{
    LockedPanel lock(self);
    RichTextCommon_1404DB0D0(lock.panel, text);
}

extern "C" void RichTextCommon_1404DB1A0(vgui::RichTextThreadSafeLayout* self, const wchar_t* text); // 0x1404db1a0

// @decomp va=0x1404dfe80 symbol=RichTextThreadSafe_vfunc_239 status=cleaned name=vgui::RichTextThreadSafe::vfunc_239 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_239(RichTextThreadSafeLayout* self, const wchar_t* text)
{
    LockedPanel lock(self);
    RichTextCommon_1404DB1A0(lock.panel, text);
}

extern "C" void RichTextCommon_1404DEDE0(vgui::RichTextThreadSafeLayout* self, int limit); // 0x1404dede0

// @decomp va=0x1404dffb0 symbol=RichTextThreadSafe_vfunc_243 status=cleaned name=vgui::RichTextThreadSafe::vfunc_243 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_243(RichTextThreadSafeLayout* self, int limit)
{
    LockedPanel lock(self);
    RichTextCommon_1404DEDE0(lock.panel, limit);
}

extern "C" void RichTextCommon_1404DE700(vgui::RichTextThreadSafeLayout* self, const char* text); // 0x1404de700

// @decomp va=0x1404e0240 symbol=RichTextThreadSafe_vfunc_252 status=cleaned name=vgui::RichTextThreadSafe::vfunc_252 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_252(RichTextThreadSafeLayout* self, const char* text)
{
    LockedPanel lock(self);
    RichTextCommon_1404DE700(lock.panel, text);
}

extern "C" void RichTextCommon_InsertString(vgui::RichTextThreadSafeLayout* self, const char* text); // 0x1404de820

// @decomp va=0x1404e0290 symbol=RichTextThreadSafe_vfunc_251 status=cleaned name=vgui::RichTextThreadSafe::vfunc_251 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_251(RichTextThreadSafeLayout* self, const char* text)
{
    LockedPanel lock(self);
    RichTextCommon_InsertString(lock.panel, text);
}

extern "C" void RichTextCommon_1404DEA90(vgui::RichTextThreadSafeLayout* self); // 0x1404dea90

// @decomp va=0x1404e0410 symbol=RichTextThreadSafe_vfunc_257 status=cleaned name=vgui::RichTextThreadSafe::vfunc_257 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_257(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DEA90(lock.panel);
}

extern "C" void RichTextCommon_GotoTextEndScroll(vgui::RichTextThreadSafeLayout* self); // 0x1404de3e0

// @decomp va=0x1404e05a0 symbol=RichTextThreadSafe_vfunc_262 status=cleaned name=vgui::RichTextThreadSafe::vfunc_262 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_262(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_GotoTextEndScroll(lock.panel);
}

extern "C" void RichTextCommon_1404DE440(vgui::RichTextThreadSafeLayout* self); // 0x1404de440

// @decomp va=0x1404e05e0 symbol=RichTextThreadSafe_vfunc_263 status=cleaned name=vgui::RichTextThreadSafe::vfunc_263 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_263(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DE440(lock.panel);
}

extern "C" void RichTextCommon_1404DE4B0(vgui::RichTextThreadSafeLayout* self); // 0x1404de4b0

// @decomp va=0x1404e0620 symbol=RichTextThreadSafe_vfunc_264 status=cleaned name=vgui::RichTextThreadSafe::vfunc_264 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_264(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DE4B0(lock.panel);
}

extern "C" void RichTextCommon_1404DC460(vgui::RichTextThreadSafeLayout* self, u32 color); // 0x1404dc460

// @decomp va=0x1404e0780 symbol=RichTextThreadSafe_vfunc_268 status=cleaned name=vgui::RichTextThreadSafe::vfunc_268 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_268(RichTextThreadSafeLayout* self, vgui::PackedColor color)
{
    LockedPanel lock(self);
    RichTextCommon_1404DC460(lock.panel, color.rgba);
}

extern "C" void RichTextCommon_1404DC6E0(vgui::RichTextThreadSafeLayout* self, int indent); // 0x1404dc6e0

// @decomp va=0x1404e07d0 symbol=RichTextThreadSafe_vfunc_269 status=cleaned name=vgui::RichTextThreadSafe::vfunc_269 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_269(RichTextThreadSafeLayout* self, int indent)
{
    LockedPanel lock(self);
    RichTextCommon_1404DC6E0(lock.panel, indent);
}

extern "C" void RichTextCommon_1404DF690(vgui::RichTextThreadSafeLayout* self); // 0x1404df690

// @decomp va=0x1404e08f0 symbol=RichTextThreadSafe_vfunc_272 status=cleaned name=vgui::RichTextThreadSafe::vfunc_272 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_272(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DF690(lock.panel);
}

extern "C" void RichTextCommon_1404DAC80(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings); // 0x1404dac80

// @decomp va=0x1404e0cf0 symbol=RichTextThreadSafe_vfunc_94 status=cleaned name=vgui::RichTextThreadSafe::vfunc_94 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_94(RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings)
{
    LockedPanel lock(self);
    RichTextCommon_1404DAC80(lock.panel, settings);
}

extern "C" void RichTextCommon_1404DBDC0(vgui::RichTextThreadSafeLayout* self); // 0x1404dbdc0

// @decomp va=0x1404e0d40 symbol=RichTextThreadSafe_vfunc_135 status=cleaned name=vgui::RichTextThreadSafe::vfunc_135 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_135(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DBDC0(lock.panel);
}

extern "C" void RichTextCommon_1404DF1E0(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings); // 0x1404df1e0

// @decomp va=0x1404e0d80 symbol=RichTextThreadSafe_vfunc_95 status=cleaned name=vgui::RichTextThreadSafe::vfunc_95 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_95(RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings)
{
    LockedPanel lock(self);
    RichTextCommon_1404DF1E0(lock.panel, settings);
}

extern "C" void RichTextCommon_1404DF590(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings); // 0x1404df590

// @decomp va=0x1404e0dd0 symbol=RichTextThreadSafe_vfunc_96 status=cleaned name=vgui::RichTextThreadSafe::vfunc_96 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_96(RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings)
{
    LockedPanel lock(self);
    RichTextCommon_1404DF590(lock.panel, settings);
}

extern "C" void RichTextCommon_1404DAE40(vgui::RichTextThreadSafeLayout* self); // 0x1404dae40

// @decomp va=0x1404e0f10 symbol=RichTextThreadSafe_vfunc_104 status=cleaned name=vgui::RichTextThreadSafe::vfunc_104 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_104(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DAE40(lock.panel);
}

extern "C" void RichTextCommon_1404DDF10(vgui::RichTextThreadSafeLayout* self, int code); // 0x1404ddf10

// @decomp va=0x1404e0fa0 symbol=RichTextThreadSafe_vfunc_129 status=cleaned name=vgui::RichTextThreadSafe::vfunc_129 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_129(RichTextThreadSafeLayout* self, int code)
{
    LockedPanel lock(self);
    RichTextCommon_1404DDF10(lock.panel, code);
}

extern "C" void RichTextCommon_1404DEFE0(vgui::RichTextThreadSafeLayout* self, int index); // 0x1404defe0

// @decomp va=0x1404e0ff0 symbol=RichTextThreadSafe_vfunc_282 status=cleaned name=vgui::RichTextThreadSafe::vfunc_282 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_282(RichTextThreadSafeLayout* self, int index)
{
    LockedPanel lock(self);
    RichTextCommon_1404DEFE0(lock.panel, index);
}

extern "C" void RichTextCommon_1404DDC10(vgui::RichTextThreadSafeLayout* self, int code); // 0x1404ddc10

// @decomp va=0x1404e10a0 symbol=RichTextThreadSafe_vfunc_110 status=cleaned name=vgui::RichTextThreadSafe::vfunc_110 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_110(RichTextThreadSafeLayout* self, int code)
{
    LockedPanel lock(self);
    RichTextCommon_1404DDC10(lock.panel, code);
}

extern "C" void RichTextCommon_1404DDDB0(vgui::RichTextThreadSafeLayout* self, int code); // 0x1404dddb0

// @decomp va=0x1404e10f0 symbol=RichTextThreadSafe_vfunc_111 status=cleaned name=vgui::RichTextThreadSafe::vfunc_111 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_111(RichTextThreadSafeLayout* self, int code)
{
    LockedPanel lock(self);
    RichTextCommon_1404DDDB0(lock.panel, code);
}

extern "C" void RichTextCommon_1404DE220(vgui::RichTextThreadSafeLayout* self); // 0x1404de220

// @decomp va=0x1404e1400 symbol=RichTextThreadSafe_vfunc_284 status=cleaned name=vgui::RichTextThreadSafe::vfunc_284 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_284(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DE220(lock.panel);
}

extern "C" void RichTextCommon_1404DE2E0(vgui::RichTextThreadSafeLayout* self); // 0x1404de2e0

// @decomp va=0x1404e1440 symbol=RichTextThreadSafe_vfunc_285 status=cleaned name=vgui::RichTextThreadSafe::vfunc_285 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_285(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DE2E0(lock.panel);
}

extern "C" void RichTextCommon_1404DE520(vgui::RichTextThreadSafeLayout* self); // 0x1404de520

// @decomp va=0x1404e1480 symbol=RichTextThreadSafe_vfunc_286 status=cleaned name=vgui::RichTextThreadSafe::vfunc_286 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_286(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DE520(lock.panel);
}

extern "C" void RichTextCommon_1404DC2F0(vgui::RichTextThreadSafeLayout* self, int offset); // 0x1404dc2f0

// @decomp va=0x1404e1670 symbol=RichTextThreadSafe_vfunc_291 status=cleaned name=vgui::RichTextThreadSafe::vfunc_291 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_291(RichTextThreadSafeLayout* self, int offset)
{
    LockedPanel lock(self);
    RichTextCommon_1404DC2F0(lock.panel, offset);
}

extern "C" void RichTextCommon_1404DD620(vgui::RichTextThreadSafeLayout* self); // 0x1404dd620

// @decomp va=0x1404e16c0 symbol=RichTextThreadSafe_vfunc_292 status=cleaned name=vgui::RichTextThreadSafe::vfunc_292 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_292(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DD620(lock.panel);
}

extern "C" void RichTextCommon_1404DE900(vgui::RichTextThreadSafeLayout* self); // 0x1404de900

// @decomp va=0x1404e1700 symbol=RichTextThreadSafe_vfunc_293 status=cleaned name=vgui::RichTextThreadSafe::vfunc_293 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_293(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DE900(lock.panel);
}

extern "C" void RichTextCommon_1404DD990(vgui::RichTextThreadSafeLayout* self); // 0x1404dd990

// @decomp va=0x1404e18d0 symbol=RichTextThreadSafe_vfunc_298 status=cleaned name=vgui::RichTextThreadSafe::vfunc_298 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_298(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DD990(lock.panel);
}

extern "C" void RichTextCommon_1404DF790(vgui::RichTextThreadSafeLayout* self); // 0x1404df790

// @decomp va=0x1404e1910 symbol=RichTextThreadSafe_vfunc_299 status=cleaned name=vgui::RichTextThreadSafe::vfunc_299 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_299(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DF790(lock.panel);
}

extern "C" void RichTextCommon_1404DCFA0(vgui::RichTextThreadSafeLayout* self); // 0x1404dcfa0

// @decomp va=0x1404e1950 symbol=RichTextThreadSafe_vfunc_300 status=cleaned name=vgui::RichTextThreadSafe::vfunc_300 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_vfunc_300(RichTextThreadSafeLayout* self)
{
    LockedPanel lock(self);
    RichTextCommon_1404DCFA0(lock.panel);
}
