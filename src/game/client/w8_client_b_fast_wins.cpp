#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client fast leaf, heap, and Squirrel binding helpers
// ---------------------------------------------------------------------------

// ---- Entity slot / bitfield / local-player helpers ----

struct FW_CEntInfo
{
    void* m_pEntity;    // +0x00
    int m_SerialNumber; // +0x08
    int m_pad0c;
    u8 pad_10[0x10];
};

struct FW_CBaseHandle
{
    u16 m_Index;
    u16 m_Serial;
};

extern FW_CEntInfo g_FWEntList[];
extern FW_CBaseHandle g_FWLocalPlayer;


// @decomp va=0x14087a350 symbol=Client_GetSlotBufferInfo status=cleaned name=Client_GetSlotBufferInfo subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_GetSlotBufferInfo(u8* self, int slot, void** ppBuf, int* pVal)
{
    typedef bool (__fastcall* Fn520)(void*);
    if ((*(Fn520*)(*(u8**)self + 0x520))(self) && (u32)slot <= 12)
    {
        int off;
        switch (slot)
        {
        case 1:  off = 0xc1c; break;
        case 2:  off = 0xc5c; break;
        case 3:  off = 0xc9c; break;
        case 4:  off = 0xcdc; break;
        case 5:  off = 0xd1c; break;
        case 6:  off = 0xd5c; break;
        case 7:  off = 0xd9c; break;
        case 8:  off = 0xddc; break;
        case 9:  off = 0xe1c; break;
        case 10: off = 0xe5c; break;
        case 11: off = 0xe9c; break;
        case 12: off = 0xedc; break;
        default: off = 0xbdc; break;
        }
        *ppBuf = self + off;
        *pVal = *(int*)(self + (size_t)slot * 4 + 0xf1c);
    }
}


// ---- Heap & Median-3 helpers (0x14091d000..0x14091d190) ----

struct FW_HeapState
{
    u8 pad_00[0x12df0];
    u16 weights[1]; // +0x12df0
};

struct FW_SortItem16
{
    u32 f0;   // +0x00
    u32 key2; // +0x04
    u32 f8;   // +0x08
    s32 key1; // +0x0c
}; // sizeof = 0x10

extern FW_HeapState g_FWHeapState;

static __forceinline bool FW_ItemLess(const FW_SortItem16& a, const FW_SortItem16& b)
{
    if (a.key1 < b.key1)
        return true;
    if (a.key1 != b.key1)
        return false;
    return a.key2 > b.key2;
}



// @decomp va=0x14091d190 symbol=Heap_Med3_SortItem16 status=cleaned name=Heap_Med3_SortItem16 subsys=client_entities
extern "C" DECOMP_NOINLINE void Heap_Med3_SortItem16(FW_SortItem16* first, FW_SortItem16* mid, FW_SortItem16* last)
{
    if (FW_ItemLess(*mid, *first))
    {
        FW_SortItem16 t = *mid;
        *mid = *first;
        *first = t;
    }
    if (FW_ItemLess(*last, *mid))
    {
        FW_SortItem16 t = *last;
        *last = *mid;
        *mid = t;
        if (FW_ItemLess(*mid, *first))
        {
            FW_SortItem16 t2 = *mid;
            *mid = *first;
            *first = t2;
        }
    }
}

// ---- Ring buffer slot allocator (0x140889c50) ----

struct FW_NetVarEntRef
{
    int m_nEntityIdx; // +0x00
    int m_nSlots[32]; // +0x04 (pairs: entIdx, varIdx)
    int m_nCount;     // +0x84
}; // sizeof = 0x88

extern int g_FWNextNetVarSlot;
extern FW_NetVarEntRef g_FWNetVarRefs[];
extern "C" void FW_Error(const char* fmt, ...);


// ---- Squirrel bool bindings (0x1407b0fe0, 0x1408f8780) ----

struct FW_SQObj
{
    u32 _type;
    u32 _pad;
    union
    {
        int _integer;
        float _float;
        u64 _raw;
    };
}; // sizeof = 0x10
static_assert(sizeof(FW_SQObj) == 0x10, "FW_SQObj must be 16 bytes");

struct FW_SQShared
{
    u8 pad_0000[0x4428];
    void* _lasterror; // +0x4428
    u8 pad_4430[8];
    int _hasError;    // +0x4438
};

struct FW_SQVM
{
    u8 pad_00[0x58];
    FW_SQObj* _stack;     // +0x58
    FW_SQShared* _shared; // +0x60
};

struct FW_ICVar
{
    virtual void v0() = 0;
    u8 pad_08[0x78];
    virtual void* FindVar(const char* name) = 0; // +0x80 (placeholder)
};

struct FW_ConVarBase
{
    u8 pad_00[0x40];
    int m_nVal; // placeholder
};

extern void* g_pFWCVar;
extern u8 g_FWDefaultConVar[];
extern u8 g_FWDefaultConVarInner[];
extern bool g_bFWCVarWarned;

extern "C" void FW_sq_pushbool(FW_SQVM* v, u32 val);
extern "C" void FW_SQVM_ThrowError(void* err, FW_SQVM* v);

