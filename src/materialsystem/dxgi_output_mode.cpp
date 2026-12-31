#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct OutputDesc
{
    u8 pad_00[0x40];
    s32 left;      // +0x40
    s32 top;       // +0x44
    s32 right;     // +0x48
    s32 bottom;    // +0x4c
    u8 pad_50[0x10];
};
static_assert(sizeof(OutputDesc) == 0x60, "OutputDesc");

struct IDXGIOutput
{
    struct Vtbl
    {
        void* pad_00[2];
        u32 (*Release)(IDXGIOutput*);                          // +0x10
        void* pad_18[4];
        s32 (*GetDesc)(IDXGIOutput*, OutputDesc* desc); // +0x38
    }* vtbl;
};

struct IDXGIAdapter
{
    struct Vtbl
    {
        void* pad_00[7];
        s32 (*EnumOutputs)(IDXGIAdapter*, u32 idx, IDXGIOutput** ppOut); // +0x38
    }* vtbl;
};

struct ModeOut
{
    s32 width;     // +0x00
    s32 height;    // +0x04
    u64 qword08;   // +0x08
    u32 dword10;   // +0x10
};

extern "C" IDXGIAdapter* g_dxgiAdapters_163F0EA30[];
extern "C" void* Clear_14119FFD0(void* dst, s32 val, size_t n);

union OutputModeStorage
{
    ModeOut* mode;
    IDXGIOutput* output;
};
}

// @decomp va=0x140401cd0 symbol=DXGI_GetAdapterOutputMode_140401CD0 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void DXGI_GetAdapterOutputMode_140401CD0(OutputModeStorage storage, s32 adapterIdx)
{
    auto* out = storage.mode;
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    storage.output = reinterpret_cast<IDXGIOutput*>(zero);
    auto* adapter = g_dxgiAdapters_163F0EA30[adapterIdx];
    const s32 hr = adapter->vtbl->EnumOutputs(adapter, 0, &storage.output);
    OutputDesc desc;
    if (hr != static_cast<s32>(0x887a0002u) && storage.output)
    {
        auto* selected = storage.output;
        selected->vtbl->GetDesc(selected, &desc);
        PointerOps::ThroughCarry(selected)->vtbl->Release(selected);
    }
    else
    {
        Clear_14119FFD0(&desc, 0, sizeof(desc));
    }
    out->width = desc.right - desc.left;
    const s32 height = desc.bottom - desc.top;
    out->qword08 = zero;
    out->dword10 = static_cast<u32>(zero);
    PointerOps::ThroughCarry(out)->height = height;
}
