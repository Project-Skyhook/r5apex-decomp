// Client entity medium clean batch 1 (Wave 8)
#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client mod assembly, ConCommand, Squirrel & slot helpers
// ---------------------------------------------------------------------------

struct MED1_Shared
{
    u8    pad_00[0x4428];
    void* m_pErr;
    u8    pad_4430[8];
    s32   m_nError;
};

#pragma pack(push, 4)
struct MED1_SQObj
{
    u32 _type;
    union
    {
        struct
        {
            u32 _pad04;
            union
            {
                s32   _i;
                float _f;
                u64   _u64;
                void* _p;
            };
        };
    };
};
#pragma pack(pop)
static_assert(sizeof(MED1_SQObj) == 0x10, "MED1_SQObj must be 16 bytes");

struct MED1_SQVM
{
    u8           pad_00[0x54];
    s32          m_nTop;       // +0x54
    MED1_SQObj*  m_pArgs;      // +0x58
    MED1_Shared* m_pShared;    // +0x60
    u8           pad_68[0x10];
    s32          m_nStackBase; // +0x78
    u8           pad_7c[0x0c];
    MED1_SQObj*  m_pStack;     // +0x88
};

struct MED1_ConCmd
{
    u8          pad_00[0x04];
    s32         m_nArgc;        // +0x04
    u8          pad_08[0x408];
    const char* m_ppArgv[1];    // +0x410
};

struct MED1_ModItem
{
    u8 pad_00[0x18];
    u8 m_bA;
    u8 m_bB;
    u8 pad_1a[6];
};
static_assert(sizeof(MED1_ModItem) == 0x20, "MED1_ModItem");

struct MED1_SlotEntry
{
    u16 m_nId;
    u16 m_nNext;
    u8  pad_04[0x14];
    u8  m_obj[0x28];
};
static_assert(sizeof(MED1_SlotEntry) == 0x40, "MED1_SlotEntry");

struct MED1_Pool
{
    u8              pad_00[0x08];
    MED1_SlotEntry* m_pMem;     // +0x08
    u16             m_nCap;     // +0x10
    u8              pad_12[0x0e];
    u32             m_nCount;   // +0x20
    u16             m_nFree;    // +0x24
    u16             m_nHigh;    // +0x26
};

struct MED1_OutPair
{
    u64 a;
    u64 b;
};

extern u64 g_nMed1ModItemCount;
extern MED1_ModItem g_Med1ModItems[];
extern u8 g_Med1ModTypes[];
extern u32 g_Med1BitMask[];
extern u64 g_nMed1BitCount;
extern const char g_szMed1Empty[];

extern "C" void MED1_Msg(const char* fmt, ...);
extern "C" bool MED1_DispatchMod(u16* pItem);
extern "C" void MED1_RegRandom(u64 hash, void* fn);
extern "C" void MED1_RandomCb(void);
extern "C" s32  MED1_Atoi(const char* s);
extern "C" u16* MED1_FindSlot(MED1_Pool* pPool, u16 idx);
extern "C" void MED1_DestroySlotObj(u8* pObj);
extern "C" u32* MED1_NewUserData(MED1_SQVM* v, u32 size);
extern "C" void MED1_SetReleaseHook(MED1_SQVM* v, s32 unused, u64 tag);
extern "C" void MED1_ReleaseHookCb(void);
extern "C" s64  MED1_CountUtf16(void* pStr, s16* pTerm);
extern "C" void MED1_SQ_788D60(MED1_SQObj* opt, const char* a, const char* b);
extern "C" void MED1_SQ_786B70(MED1_SQObj* opt, const char* a);
extern "C" void MED1_SQ_7FACC0(s32 a, float b, u8 c);
extern "C" void MED1_SQThrow(void* err, MED1_SQVM* v);

static __forceinline s32 MED1_FinishVoid(MED1_SQVM* v)
{
    MED1_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return 0;
    MED1_SQThrow(sh->m_pErr, v);
    return -1;
}


// @decomp va=0x1408b1980 symbol=MED1_8B1980 status=cleaned name=sub_1408b1980 subsys=client_entities
extern "C" DECOMP_NOINLINE void MED1_8B1980(u8* self)
{
    if (*(s32*)(self + 0x38) == 0)
    {
        u64 h = 0;
        const char* s = "SquirrelRandomInt";
        while (*s)
        {
            h = (h + (s64)*s) * 0x401;
            h ^= (h >> 6);
            ++s;
        }
        MED1_RegRandom(h, (void*)&MED1_RandomCb);
    }
    MED1_SQVM* v = *(MED1_SQVM**)(self + 8);
    *(void**)((u8*)v->m_pShared + 0x4390) = (void*)&MED1_RandomCb;
}







// @decomp va=0x1408492d0 symbol=MED1_8492D0 status=cleaned name=sub_1408492d0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 MED1_8492D0(MED1_SQVM* v)
{
    MED1_SQObj* args = v->m_pArgs;
    s32 rawB = args[3]._i;
    float f = (args[2]._type == 0x5000004u) ? args[2]._f : (float)args[2]._i;
    s32 i = (args[1]._type == 0x5000002u) ? args[1]._i : (s32)args[1]._f;
    MED1_SQ_7FACC0(i, f, rawB != 0);
    return MED1_FinishVoid(v);
}
