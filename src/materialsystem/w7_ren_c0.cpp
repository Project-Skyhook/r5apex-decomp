#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace RenderIceDecrypt
{

struct InterfaceSlotTable
{
    void* slots[16];
};

extern "C" void* g_Iface_0;
extern "C" void* g_Iface_1;
extern "C" void* g_Iface_2;
extern "C" void* g_Iface_3;
extern "C" void* g_Iface_4;
extern "C" void* g_Iface_5;
extern "C" void* g_Iface_6;
extern "C" void* g_Iface_7;
extern "C" void* g_Iface_8;
extern "C" void* g_Iface_9;
extern "C" void* g_Iface_10;
extern "C" void* g_Iface_11;
extern "C" void* g_Iface_12;
extern "C" void* g_Iface_13;
extern "C" void* g_Iface_14;
extern "C" void* g_Iface_15;

struct ViewState
{
    u8 data[0x8C]; // 0x00..0x8C
    int x;         // 0x8C
    int y;         // 0x90
    int w;         // 0x94
    int h;         // 0x98
    u32 pad9C;     // 0x9C
}; // 0xA0 bytes

struct ViewStack
{
    ViewState* memory; // 0x00 (this+0x58)
    u8 pad08[0x10];
    int count;         // 0x18 (this+0x70)
};

struct RenderCtx62
{
    u8 pad0[0x58];
    ViewStack stack;   // 0x58
};

extern "C" void PushViewState_1403D4C30(ViewStack* stack, const ViewState* state);

struct Mat4x4
{
    __m128 row[4];
};

struct Mat3x4
{
    __m128 row[3];
};

extern "C" u32 g_DirtyFlags_14198a154;
extern "C" u32 g_CurIdx_14198a158;
extern "C" Mat4x4 g_CurMats_14198a170[];
extern "C" u32 g_PrevIdx_14198a15c;
extern "C" Mat4x4 g_PrevMats_14198ad70[];
extern "C" __m128 g_Row3Const_141312c80;
extern "C" Mat3x4 g_HistMats_1419bdaf0[2][0x2800];
extern "C" u64 g_FrameCounter_14d3fc7f0;

struct IceSubkey
{
    u32 k[3];
};

struct IceKey
{
    u32 pad0;
    int rounds;
    IceSubkey* keys;
};

extern "C" u32 g_IceSBox_167210bf0[4][1024];

} // namespace RenderIceDecrypt
using namespace RenderIceDecrypt;

static FORCEINLINE u32 IceRoundF(u32 p, const IceSubkey* sk)
{
    u32 tl = ((p >> 16) & 0x3FFu) | (((p >> 14) | (p << 18)) & 0xFFC00u);
    u32 tr = (p & 0x3FFu) | ((p << 2) & 0xFFC00u);
    u32 al = sk->k[2] & (tl ^ tr);
    u32 ar = al ^ tr;
    al ^= tl;
    al ^= sk->k[0];
    ar ^= sk->k[1];
    return g_IceSBox_167210bf0[0][al >> 10]
         | g_IceSBox_167210bf0[1][al & 0x3FFu]
         | g_IceSBox_167210bf0[2][ar >> 10]
         | g_IceSBox_167210bf0[3][ar & 0x3FFu];
}

// Decrypts a single 64-bit block using the ICE Feistel cipher in reverse round order.
// @decomp va=0x14042a080 symbol=IceKey_Decrypt status=cleaned name=IceKey::decrypt subsys=rendering
extern "C" DECOMP_NOINLINE void IceKey_Decrypt(const IceKey* key, const u8* ctext, u8* ptext)
{
    u32 l = (static_cast<u32>(ctext[0]) << 24)
          | (static_cast<u32>(ctext[1]) << 16)
          | (static_cast<u32>(ctext[2]) << 8)
          | static_cast<u32>(ctext[3]);
    u32 r = (static_cast<u32>(ctext[4]) << 24)
          | (static_cast<u32>(ctext[5]) << 16)
          | (static_cast<u32>(ctext[6]) << 8)
          | static_cast<u32>(ctext[7]);
    for (int i = key->rounds - 1; i > 0; i -= 2)
    {
        l ^= IceRoundF(r, &key->keys[i]);
        r ^= IceRoundF(l, &key->keys[i - 1]);
    }
    for (int i = 0; i < 4; ++i)
    {
        ptext[3 - i] = static_cast<u8>(r & 0xFFu);
        ptext[7 - i] = static_cast<u8>(l & 0xFFu);
        r >>= 8;
        l >>= 8;
    }
}
