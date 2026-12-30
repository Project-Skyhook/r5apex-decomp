#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <intrin.h>

struct ServerEntInfoRaw
{
    void* m_pEntity;
    u32 m_serial;
    u8 pad0C[0x24];
};

extern "C" void sub_1408DDB70(const char* fmt, ...);
extern "C" void sub_140B4E7C0(void* pVM, int seq);
extern "C" void* sub_140B618B0(void* self);
extern "C" void sub_140B61AB0(void* self, const char* modelName);
extern "C" u8* sub_140DB61C0(void* pOwner, void* self);
extern "C" void sub_140FFCAD0(void* self);
extern "C" bool sub_140FF8F00(void* self, int seq);
extern "C" int sub_14101B080(void* self, int seq);

extern "C" u8 g_Global_14241F1A8[];
extern "C" u8* g_Global_14D4EC360;
extern "C" u8* g_Global_14D4EC368;

static inline u8* ResolveServerEntity(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    u64 idx = (u16)h;
    u64 off = (idx + idx * 2) * 16;
    return (*(u32*)(g_Global_14241F1A8 + off + 8) == (h >> 16)) ? *(u8**)(g_Global_14241F1A8 + off) : nullptr;
}

static inline void MarkEdictChanged(u8* self)
{
    s16 edict = *(s16*)(self + 0x58);
    if (edict != -1)
    {
        short* pFlags = (short*)(*(u8**)(g_Global_14D4EC368 + 0x78) + (s64)edict * 2 + 0x40);
        _InterlockedOr16(pFlags, 0x200);
    }
}

// Sets a server weapon's legendary model index and refreshes its worldmodel and viewmodel.
// @decomp va=0x141002300 symbol=Func_141002300 status=cleaned name=CWeaponX_SetLegendaryModelIndex subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_141002300(u8* self, int modelIndex)
{
    typedef void(__fastcall* ChangedFn)(void*, void*);
    typedef int(__fastcall* GetModelIdxFn)(void*, const char*);
    typedef const char* (__fastcall* GetModelNameFn)(void*, int);
    typedef bool(__fastcall* BoolFn)(void*);

    if (modelIndex >= 8)
    {
        sub_1408DDB70("Invalid legendary model index. Trying to set model index %d when max is %d.", modelIndex, 8);
        return;
    }

    u8* pSettings = *(u8**)(self + 0x15A8);
    if (*(int*)(self + 0x1324) != modelIndex)
    {
        void* pContainer = self + 0x1258;
        (*(ChangedFn**)pContainer)[0](pContainer, self + 0x1324);
        *(int*)(self + 0x1324) = modelIndex;
    }

    const char* worldModel = (const char*)(pSettings + 0x578A4 + ((s64)modelIndex << 8));
    int wmIdx = (*(GetModelIdxFn**)g_Global_14D4EC360)[2](g_Global_14D4EC360, worldModel);
    if (*(int*)(self + 0x1204) != wmIdx)
    {
        MarkEdictChanged(self);
        *(int*)(self + 0x1204) = wmIdx;
    }

    if (sub_140B618B0(self))
    {
        int savedSeq = 0;
        u8* pVM = nullptr;
        u8* pOwner = ResolveServerEntity(*(u32*)(self + 0x11F0));
        if (pOwner && (*(BoolFn**)pOwner)[0x2E8 / 8](pOwner))
        {
            pVM = sub_140DB61C0(pOwner, self);
            savedSeq = pVM ? *(int*)(pVM + 0xFE0) : 0;
        }

        int idx = *(int*)(self + 0x1324);
        u8* pCurSettings = *(u8**)(self + 0x15A8);
        const char* vmName;
        if (idx >= 0 && pCurSettings[0x570A4 + ((s64)idx << 8)] != '\0')
            vmName = (const char*)(pCurSettings + 0x570A4 + ((s64)idx << 8));
        else
            vmName = (const char*)(pCurSettings + 0x6F8 + *(u16*)(self + 0x2774));
        sub_140B61AB0(self, vmName);
        sub_140FFCAD0(self);

        int curSeq = *(int*)(self + 0x121C);
        int mappedSeq = sub_14101B080(self, curSeq);
        if (mappedSeq == curSeq || !sub_140FF8F00(self, mappedSeq))
            sub_140FF8F00(self, curSeq);

        if (pVM && savedSeq)
            sub_140B4E7C0(pVM, savedSeq);
    }
    else
    {
        int curWmIdx = *(int*)(self + 0x1204);
        u8* pCurWm = *(u8**)(self + 0x15A8);
        const char* name;
        if (curWmIdx > 0)
            name = (*(GetModelNameFn**)g_Global_14D4EC360)[0x20 / 8](g_Global_14D4EC360, curWmIdx);
        else
            name = (const char*)(pCurWm + 0x6F8 + *(u16*)(self + 0x2776));
        sub_140B61AB0(self, name);
    }
}
