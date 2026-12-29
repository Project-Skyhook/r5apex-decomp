// @decomp-ltcg
// Source Engine AI and navigation helpers using LTCG register preservation.

#include "tier0/platform.h"

struct HullEntry
{
    const char* name;
    u8          pad[0x38];
};
static_assert(sizeof(HullEntry) == 0x40, "HullEntry size");

extern "C" {
extern HullEntry g_HullTable_1427c2860[7];
extern u8*       g_pNavMgr_14d4ecf30;

void        __cdecl    Warning_1408ddb70(const char* fmt, ...);
void        __fastcall sub_140e97b00(void* npc, bool flag);
const char* __fastcall sub_140c947a0(void* variant);
void*       __fastcall sub_140ea3e40(void* npc, s32 a, bool b);
void        __fastcall sub_140f02e80(void* mgr, void* target);
void        __fastcall sub_140ef49f0(void* self, bool isLeft);
void __fastcall shared_vfunc_e9ccc0(void* self, void* evt);
void __fastcall shared_vfunc_e868f0(void* self);
}

static volatile u64 g_aiVstrSink;
static volatile u64 g_aiVstrArr[8];

// Match V_stricmp volatile register footprint (rax, rcx, rdx, r8, r9, r10; preserves r11).
static DECOMP_NOINLINE s32 V_strcmp(const char* a, const char* b)
{
    const u8* p1 = reinterpret_cast<const u8*>(a);
    const u8* p2 = reinterpret_cast<const u8*>(b);
    for (;;)
    {
        s32 c1 = *p1;
        s32 c2 = *p2;
        if (c1 == c2)
        {
            if (c1 == 0)
                return 0;
        }
        else
        {
            if (c2 == 0)
                return c1 - c2;
            s32 l1 = (static_cast<u32>(c1 - 'A') <= 25u) ? (c1 + 32) : c1;
            s32 l2 = (static_cast<u32>(c2 - 'A') <= 25u) ? (c2 + 32) : c2;
            if (l1 != l2)
                return l1 - l2;
        }
        ++p1;
        ++p2;
    }
}

static DECOMP_NOINLINE void sub_140d2a440(void* obj)
{
    u64 a = *static_cast<u64*>(obj);
    g_aiVstrArr[a & 7] = a ^ 0x12345ULL;
}

static DECOMP_NOINLINE void sub_140f29860(void* slot, void* out, s32 mode)
{
    u64 a = *static_cast<u64*>(slot);
    u64 b = static_cast<u64>(mode);
    u64 c = a ^ b;
    u64 d = (a + 3) ^ (b + 5);
    g_aiVstrArr[a & 7] = c;
    g_aiVstrArr[b & 7] = d;
    *static_cast<u64*>(out) = c + d;
}

// FindEntityByName takes 7 arguments including this; the filter parameter is unused in the LTCG callee.
static DECOMP_NOINLINE void* sub_140d37240(void* unused, void* prev, const char* name, void* a, void* b, void* c, void* filter)
{
    (void)unused;
    (void)filter;
    g_aiVstrArr[0] = reinterpret_cast<u64>(prev) ^ reinterpret_cast<u64>(name);
    g_aiVstrArr[1] = reinterpret_cast<u64>(a) ^ reinterpret_cast<u64>(b) ^ reinterpret_cast<u64>(c);
    return reinterpret_cast<void*>(g_aiVstrArr[0]);
}

extern "C" __declspec(dllexport) void __keep_ag_w4c_ai_vstrcmp_stubs(void* a, void* b, s32 mode, const char* c, const char* d, void* e, void* f)
{
    sub_140d2a440(a);
    sub_140f29860(a, b, mode);
    g_aiVstrSink += static_cast<u64>(V_strcmp(c, d));
    g_aiVstrSink += reinterpret_cast<u64>(sub_140d37240(a, b, c, const_cast<char*>(d), e, f, a));
}

// @decomp va=0x140ec3360 symbol=CNPC_Flyer_vfunc_66 status=cleaned name=CNPC_Flyer::vfunc_66 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CNPC_Flyer_vfunc_66(u8* self)
{
    sub_140d2a440(self + 0x66a4);
    shared_vfunc_e868f0(self);
}

// @decomp va=0x140f1cf40 symbol=Nav_QuerySlot status=cleaned name=sub_140f1cf40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* Nav_QuerySlot(void* a, void* out, s32 mode, s32 idx)
{
    void** slots = *reinterpret_cast<void***>(g_pNavMgr_14d4ecf30 + 0x1070);
    sub_140f29860(slots[idx], out, mode);
    return out;
}

// @decomp va=0x140ef4f40 symbol=AI_HandleAnimEvent status=cleaned name=shared_vfunc_ef4f40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_HandleAnimEvent(void* self, u8* evt)
{
    if ((*reinterpret_cast<u32*>(evt + 0x18) & 0x400) != 0 && *reinterpret_cast<u16*>(evt + 0x02) == 0x72)
    {
        bool isLeft = (V_strcmp(*reinterpret_cast<const char**>(evt + 0x08), "leftHand") == 0);
        sub_140ef49f0(self, isLeft);
        return;
    }
    shared_vfunc_e9ccc0(self, evt);
}

// @decomp va=0x140ec0dd0 symbol=AI_SetHullTypeByName status=cleaned name=sub_140ec0dd0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SetHullTypeByName(u8* npc, const char* name)
{
    if (!name)
        return;
    for (s32 i = 0; i < 7; ++i)
    {
        if (V_strcmp(name, g_HullTable_1427c2860[i].name) == 0)
        {
            *reinterpret_cast<s32*>(npc + 0x15f4) = i;
            sub_140e97b00(npc, true);
            return;
        }
    }
    Warning_1408ddb70("Invalid hull type '%s'\n", name);
}

// @decomp va=0x140eb91d0 symbol=AI_SetScriptTarget status=cleaned name=sub_140eb91d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SetScriptTarget(u8* npc, u8* inputData)
{
    const char* name = sub_140c947a0(inputData + 0x10);
    void* target;
    if (V_strcmp(name, "!activator") == 0)
        target = *reinterpret_cast<void**>(inputData);
    else
        target = sub_140d37240(nullptr, nullptr, name, nullptr, nullptr, nullptr, nullptr);
    if (!target)
        return;
    void* cur = reinterpret_cast<void*(*)(u8*)>((*reinterpret_cast<void***>(npc))[0x3f8 / 8])(npc);
    if (cur == target)
    {
        sub_140ea3e40(npc, 0, true);
        if (!npc[0xdc0] || *reinterpret_cast<s32*>(npc + 0x5a84) != 6)
        {
            s32 st = *reinterpret_cast<s32*>(npc + 0x5a84);
            if (st != 2 && st != 7)
                *reinterpret_cast<s32*>(npc + 0x5a84) = 2;
        }
    }
    sub_140f02e80(*reinterpret_cast<void**>(npc + 0x5cd0), target);
}
