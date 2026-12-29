#include "tier0/platform.h"
#include <intrin.h>

namespace W8LeafF
{

// --- 0x1404363f0 ---
struct FixedArray
{
    u32 freeHead;           // +0x00
    u32 pad04;              // +0x04
    u32 elemSize;           // +0x08
    u32 capacity;           // +0x0C
    u8* data;               // +0x10
    u32 pad14;              // +0x14 (8B aligned)
    u32 count;              // +0x18
};

// --- 0x1403e89d0 ---
struct Item38
{
    u8 pad00[0x38];
    u16 tag38;              // +0x38
    u8 pad3A[0x0A];
    int state44;            // +0x44
};

struct ItemList
{
    u8 pad00[0x58];
    Item38** ptrs58;        // +0x58
    u16 count60;            // +0x60
};

// --- 0x14041c120 ---
struct ParamInfo28
{
    u8 data[0x28];
};
static_assert(sizeof(ParamInfo28) == 0x28, "ParamInfo28 size");

extern "C" ParamInfo28 g_ShaderParamsA_14130af60[];
extern "C" ParamInfo28 g_ShaderParamsB_14d403230[];
extern "C" ParamInfo28 g_ShaderParamsC_14d4030a8[];

// --- 0x1403f3730 ---
struct Slot28
{
    struct { u8 pad[0x78]; int v78; }* p00;
    u64 pad08[2];
    struct { u8 pad[0x14]; int v14; }* p18;
    u64 pad20;
};
static_assert(sizeof(Slot28) == 0x28, "Slot28 size");

struct ClearSys
{
    u8 pad00[0x30];
    Slot28* slots30;        // +0x30
};
extern "C" ClearSys* g_pClearSys_14c1df458;

// --- 0x140443900 ---
struct TokenBuf
{
    u8 pad00[0x10];
    char text[1];           // +0x10
};

// --- 0x1403c65b0 & 0x1403c6500 ---
extern "C" void Fn_1403f9790();
extern "C" void Fn_1403f99e0();
extern "C" void Fn_1403f95f0();
extern "C" void Fn_1403f8bc0();
extern "C" void Fn_1403f9870();
extern "C" void Fn_1403f9a40();
extern "C" void Fn_1403f9a70();
extern "C" void Fn_1403f9aa0();
extern "C" void Fn_1403f7f00();
extern "C" void Fn_1403f8040();
extern "C" void Fn_1403f8110();
extern "C" void Fn_1403f8970();
extern "C" void Fn_1403f8990();
extern "C" void Fn_1403f8130();
extern "C" void Fn_1403f8270();

// --- 0x1403ea1a0 ---
struct Slot18
{
    int id;                 // +0x00
    u8 pad04[0x0C];
    int stamp10;            // +0x10
    u8 flag14;              // +0x14
    u8 pad15[3];
};
static_assert(sizeof(Slot18) == 0x18, "Slot18 size");

extern "C" int g_CurID_14171ac60;
extern "C" Slot18 g_Slots_1635a7850[4];
extern "C" int g_Stamp_1635a78f8;

// --- 0x1403d3690 ---
struct Ctx120
{
    u8 pad00[0x120];
    void* cur120;           // +0x120
    u16 w128;               // +0x128
    u8 pad12A[0x06];
    void* prev130;          // +0x130
    u16 prevW138;           // +0x138
};
extern "C" void* g_DefaultCtx_14c1df3a8;
extern "C" u8 g_TexReady_14d3f143c;
extern "C" void BindCtx_14040be10(void*);

// --- 0x1403c7280 ---
extern "C" u32 g_Flags_14c1db0a8;

// --- 0x140411200 ---
struct RTEntry
{
    u8 pad00[0x48];
    u8 mode48;              // +0x48
    u8 pad49[0x05];
    u16 bits4E;             // +0x4E
    u8 pad50[0x08];
};
static_assert(sizeof(RTEntry) == 0x58, "RTEntry size");
extern "C" s16 g_RTIndexBias_141322f68;
extern "C" RTEntry** g_RTTable_167200588;

// --- 0x1403d37d0 ---
struct StackNode
{
    u8 pad00[0x88];
    u16 tag;                // +0x88 (at r9 - 0x18 where r9 = base + (idx+1)*0xA0)
    u8 pad8A[0x16];
};
static_assert(sizeof(StackNode) == 0xA0, "StackNode size");

struct StackCtx
{
    u8 pad00[0x58];
    StackNode* nodes;       // +0x58
    u8 pad60[0x10];
    int top;                // +0x70
};
extern "C" u16 g_RTBase_141322df8;
extern "C" void CommitCtx_1403d3320(StackCtx*);

// --- 0x140442170 ---
struct HSlot20
{
    u64 key;                // +0x00
    u64 pad08;              // +0x08
    u64 val;                // +0x10
    u64 pad18;              // +0x18
};
static_assert(sizeof(HSlot20) == 0x20, "HSlot20 size");

struct HTable
{
    u8 pad00[0x1000];
    HSlot20 slots[0x40000];
};
extern "C" HTable g_Table_16723fb30;

// --- 0x14043e240 ---
struct BufReader
{
    u8 pad00[0x2A0];
    u64 pos2A0;             // +0x2A0
    u8 pad2A8[0x2B8];
    u64 avail560;           // +0x560
};

// --- 0x140444af0 ---
extern "C" void g_ErrCtx_141367ec0();
extern "C" void ReportPos_140437b60(void*, const char*, int, int);

// --- 0x1403d11f0 ---
extern "C" u8 g_RenderContextBase_141989be0[];
extern "C" u32 g_MaxLightSlot_141cfab80;
extern "C" void UpdateLight_1404097f0(void*, void*);

// --- 0x1403d0cf0 ---
extern "C" u32 g_DirtyMask_14198a154;
extern "C" int g_StackTops_14198a158[];
extern "C" u8 g_StackData_14198a170[];
extern "C" void CopyState_1404092d0(void*, void*);

// --- 0x1403d06b0 ---
extern "C" u8 g_ImageBase_140000000[];
extern "C" u32 g_CurSlot_1671fcff8;
extern "C" int g_SlotMap_1671fcfb8[];
extern "C" u32 g_Divisors_14d3fc4d0[];
extern "C" u8 g_DirtyA_14d3fc4e0[];
extern "C" u8 g_DirtyB_14d3fc4e4[];
extern "C" void SetDiv_140408d00(u32, void*);

} // namespace W8LeafF
using namespace W8LeafF;

// Scans a single '%' token or an ASCII alphanumeric identifier into out->text and returns its length.
// @decomp va=0x140443900 symbol=ScanTokenIdent_140443900 status=cleaned name=ScanTokenIdent subsys=rendering
extern "C" DECOMP_NOINLINE int ScanTokenIdent_140443900(TokenBuf* out, const char* src)
{
    int n = 0;
    if (*src == '%')
    {
        out->text[0] = '%';
        n = 1;
    }
    else
    {
        for (int i = 0; ; ++i)
        {
            char c = src[i];
            if (static_cast<u32>((c | 0x20) - 'a') >= 26u && static_cast<u32>(c - '0') >= 10u)
                break;
            out->text[i] = c;
            ++n;
        }
    }
    out->text[n] = 0;
    return n;
}

