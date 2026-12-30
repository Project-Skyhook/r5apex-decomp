// IceKey cipher schedule/decrypt, path normalization, and async file open helpers.

#include "tier0/platform.h"

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);

#include <cstring>
#include <intrin.h>

// --- rend2_icekey ---
namespace IceCipherKey
{

struct IceKeySubkey { unsigned int val[3]; };

struct IceKey
{
    int _size;
    int _rounds;
    IceKeySubkey* _keysched;
};

// Expands 8 consecutive ICE cipher round subkeys from key bits using the rotation table.
// @decomp va=0x14042a280 symbol=IceKey_scheduleBuild_14042A280 status=cleaned name=IceKey::scheduleBuild subsys=rendering
extern "C" void IceKey_scheduleBuild_14042A280(IceKey* self, unsigned short* kb, int n, const int* keyrot)
{
    for (int i = 0; i < 8; ++i)
    {
        int kr = keyrot[i];
        IceKeySubkey* isk = &self->_keysched[n + i];
        for (int j = 0; j < 3; ++j)
            isk->val[j] = 0;

        for (int j = 0; j < 15; ++j)
        {
            unsigned int* curr_sk = &isk->val[j % 3];
            for (int k = 0; k < 4; ++k)
            {
                unsigned short* curr_kb = &kb[(kr + k) & 3];
                unsigned int bit = *curr_kb & 1;
                *curr_sk = (*curr_sk << 1) | bit;
                *curr_kb = (*curr_kb >> 1) | ((bit ^ 1) << 15);
            }
        }
    }
}

static __forceinline unsigned int IceGfMult(unsigned int a, unsigned int b, unsigned int m)
{
    unsigned int res = 0;
    while (b)
    {
        if (b & 1)
            res ^= a;
        a <<= 1;
        b >>= 1;
        if (a >= 256)
            a ^= m;
    }
    return res;
}

// Computes b^7 in GF(2^8) modulo irreducible polynomial m for ICE S-box construction.
// @decomp va=0x140429de0 symbol=IceKey_gf_exp7_140429DE0 status=cleaned name=IceKey_GfExp7 subsys=rendering
extern "C" unsigned int IceKey_gf_exp7_140429DE0(unsigned int b, unsigned int m)
{
    if (b == 0)
        return 0;
    unsigned int x = IceGfMult(b, b, m);
    x = IceGfMult(b, x, m);
    x = IceGfMult(x, x, m);
    return IceGfMult(b, x, m);
}

} // namespace IceCipherKey

// --- rend2_pure_batch2 ---
namespace AsyncFileOpen
{

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(
    const char* name, u32 access, u32 share, void* sec, u32 disp, u32 flags, void* tmpl);
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* file, s64* outSize);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" u32 RFixedArray_FindSlot_1404363F0(void* arr);

struct AsyncFileEntry
{
    u32 id;
    u32 inUse;
    void* handle;
};

extern "C" u8 g_FileArrayCS_16721D220[40];
extern "C" u8 g_FileArray_16721D200[32];
extern "C" AsyncFileEntry g_FileEntries_167215200[];

// Opens a file for overlapped reads, reserves a slot under CS, optionally queries its size, and stores the handle.
// @decomp va=0x140439300 symbol=FS_OpenAsyncHandle_140439300 status=cleaned name=FS_OpenAsyncHandle subsys=rendering
extern "C" u32 FS_OpenAsyncHandle_140439300(const char* path, int unusedFlags, s64* outSize)
{
    (void)unusedFlags;
    void* handle = CreateFileA(path, 0x80000000u, 5u, nullptr, 3u, 0x40000000u, nullptr);
    if (handle == reinterpret_cast<void*>(-1))
        return 0xFFFFFFFFu;

    AcquireSRWLockExclusive(g_FileArrayCS_16721D220);
    u32 slot = RFixedArray_FindSlot_1404363F0(g_FileArray_16721D200);
    ReleaseSRWLockExclusive(g_FileArrayCS_16721D220);

    if (outSize)
    {
        s64 sz;
        if (GetFileSizeEx(handle, &sz))
            *outSize = sz;
        else
            *outSize = 0;
    }

    AsyncFileEntry* entry = &g_FileEntries_167215200[slot & 0x3FFu];
    entry->id = slot;
    entry->handle = handle;
    entry->inUse = 1;
    return slot;
}

} // namespace AsyncFileOpen

// --- rend2_utf8_utils ---
namespace PathNormalize
{

extern "C" char g_PathBuf_16A184820[];

// Normalizes g_PathBuf in place: converts slashes to '\', collapses duplicates, and resolves ".." segments.
// @decomp va=0x140436280 symbol=NormalizePathGlobal_140436280 status=cleaned name=NormalizePathGlobal subsys=rendering
extern "C" char* NormalizePathGlobal_140436280()
{
    size_t out = 0;
    size_t in = 0;
    while (g_PathBuf_16A184820[in])
    {
        char c = g_PathBuf_16A184820[in];
        if (c == '\\' || c == '/')
        {
            if (g_PathBuf_16A184820[in + 1] == '.' && g_PathBuf_16A184820[in + 2] == '.' &&
                (g_PathBuf_16A184820[in + 3] == '\\' || g_PathBuf_16A184820[in + 3] == '/' || g_PathBuf_16A184820[in + 3] == '\0'))
            {
                if (out == 0)
                {
                    g_PathBuf_16A184820[0] = '\0';
                    return nullptr;
                }
                do
                {
                    --out;
                } while (out != 0 && g_PathBuf_16A184820[out] != '\\');
                in += 2;
            }
            else
            {
                g_PathBuf_16A184820[out++] = '\\';
                if (in != 0)
                {
                    while (g_PathBuf_16A184820[in + 1] == '\\' || g_PathBuf_16A184820[in + 1] == '/')
                        ++in;
                }
            }
        }
        else
        {
            g_PathBuf_16A184820[out++] = c;
        }
        ++in;
    }
    g_PathBuf_16A184820[out] = '\0';
    return g_PathBuf_16A184820;
}

} // namespace PathNormalize

// --- ren_c0 ---
namespace detail_ren_c0
{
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

extern "C" u32 g_IceSBox_167210BC0[4][1024];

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
    return g_IceSBox_167210BC0[0][al >> 10]
         | g_IceSBox_167210BC0[1][al & 0x3FFu]
         | g_IceSBox_167210BC0[2][ar >> 10]
         | g_IceSBox_167210BC0[3][ar & 0x3FFu];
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
} // namespace detail_ren_c0

