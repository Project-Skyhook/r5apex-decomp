// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct ConVar
{
    byte pad[0x68];
    float number;
    int value;
};
extern "C"
{
extern byte __ImageBase[];
extern Object* Context_14D3F7F10;
extern Object* Materials_14D40B378;
extern u32 Query_14D3FD060;
extern const u64 Capacity_14130A138, Capacity_14130A0C8;
extern u64 Available_14D3FC4D0[2];
extern u32 Ring_1671FCFB4, Frame_14D3FC840;
extern u64 Cursor_14D3FC5C0, Size_14D3FC5D0, Flags_14D3FC5D8;
extern u32 Stride_14D3FC5C8, Slot_14D3FC5CC;
extern void* Vertex_14D3FC5E8;
extern void* Index_14D3FC5F0;
extern byte Map_14198BAF0[2][0x14000], Lookup_1419B3AF0[0xa000];
extern u32 Count_141AADAF0, Limits_141AADAF4[2];
extern byte Reset_141AADAFC;
extern ConVar* Setting_141F03458;
extern ConVar* Setting_141F031D8;
extern ConVar* Setting_141989B88;
extern ConVar* Setting_141989A38;
extern ConVar* Setting_141F03278;
extern ConVar* Setting_141F033B8;
extern u32 Dirty_141989D64, Options_141989FD8;
extern u32 Bits_141989FDC;
extern u32 Flags_1635A651C;
extern bool Enable_14172DCCC;
extern float Value_141989E90, Value_14198A014, Value_141989FD4;
void* Fill_14119FFD0(void*, int, size_t);
void Update_14040BDB0();
}
template<class T> static FORCEINLINE void Set(T& value, T next)
{
    if (next != value)
    {
        value = next;
        Dirty_141989D64 |= 4;
    }
}
}

// @decomp va=0x1404093f0 symbol=RingFrame_1404093F0 status=cleaned name=RingFrame subsys=rendering
extern "C" DECOMP_NOINLINE void RingFrame_1404093F0(u32 frame)
{
    auto** queries = reinterpret_cast<void**>(__ImageBase + 0xd3fc848);
    Call<0xd8, void>(Context_14D3F7F10, queries[Query_14D3FD060]);
    Available_14D3FC4D0[0] = Capacity_14130A138;
    Available_14D3FC4D0[1] = Capacity_14130A0C8;
    Ring_1671FCFB4 = (Ring_1671FCFB4 - 1) & 1;
    Frame_14D3FC840 = frame;
    Size_14D3FC5D0 = 0;
    Cursor_14D3FC5C0 = 0;
    Vertex_14D3FC5E8 = reinterpret_cast<void**>(__ImageBase + 0x271fc880)[Ring_1671FCFB4];
    Index_14D3FC5F0 = reinterpret_cast<void**>(__ImageBase + 0x271fc890)[Ring_1671FCFB4];
    Stride_14D3FC5C8 = 0;
    Slot_14D3FC5CC = 2;
    Flags_14D3FC5D8 = 0;

    Fill_14119FFD0(Map_14198BAF0[frame & 1], 0xffff, 0x14000);
    Fill_14119FFD0(Lookup_1419B3AF0, 255, sizeof(Lookup_1419B3AF0));
    Count_141AADAF0 = 0;
    Limits_141AADAF4[0] = Limits_141AADAF4[1] = ~0u;
    Reset_141AADAFC = 1;

    Set(Value_141989E90, Setting_141F03458->number);
    u32 flags = (Setting_141989B88->value ? 2 : 0) |
                (Setting_141F031D8->value ? 4 : 0) |
                (Setting_141989A38->value ? 1 : 0);
    Set(Options_141989FD8, flags);
    u32 dynamic = !Setting_141989A38->value && (Flags_1635A651C & 0x400000);
    if (dynamic != (Bits_141989FDC & 1))
    {
        Bits_141989FDC = (Bits_141989FDC & ~1u) | dynamic;
        Dirty_141989D64 |= 4;
    }
    u32 display = (Call<0x180, byte*>(Materials_14D40B378)[0x15] & 3) && Enable_14172DCCC;
    if (display != ((Bits_141989FDC >> 1) & 1))
    {
        Bits_141989FDC = (Bits_141989FDC & ~2u) | (display << 1);
        Dirty_141989D64 |= 4;
    }
    Set(Value_14198A014, Setting_141F03278->number);
    Set(Value_141989FD4, Setting_141F033B8->number);
    Update_14040BDB0();
}
