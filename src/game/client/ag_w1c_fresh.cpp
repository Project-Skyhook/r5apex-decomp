// Client entities (< 200 B): entity state checks, panel teardown, lock notify, and pool slot allocator.
#include "tier0/platform.h"

namespace AgW1cFresh
{

struct EntStateVtbl
{
    u8 pad00[0x4d8];
    bool (*Check4D8)(void* self);
    u8 pad4E0[0xb8];
    bool (*Check598)(void* self);
};

struct LockObjVtbl
{
    void (*Unlock)(void* self, u32 token);
    u32 (*Lock)(void* self);
    u8 pad10[0x08];
    void (*Finish)(void* self, s32 a, s32 b);
};

struct LockObj
{
    LockObjVtbl* vtbl;
};

struct PanelVtbl
{
    u8 pad00[0x140];
    bool (*Check140)(void* self);
    u8 pad148[0xe8];
    void (*Action230)(void* self);
    u8 pad238[0x6a8];
    s32 (*HasKey)(void* self);
    s32 (*GetKey)(void* self, s32 a);
};

struct EngineVtbl360
{
    u8 pad00[0x130];
    s32 (*FindItem)(void* self, const char* name);
    u8 pad138[0x08];
    void (*RegisterItem)(void* self, s32 idx, const char* name, s32 flag, bool flag2);
    u8 pad148[0x58];
    s32 (*AllocItem)(void* self, s32 zero);
    u8 pad1A8[0x1b8];
    const char* (*GetName)(void* self, s32 id);
};

struct SqArg8EE
{
    u32 type;
    u32 pad04;
    u64 val;
};

struct SqVm8EE
{
    u8 pad00[0x4428];
    void* errorObj;
    u8 pad4430[0x08];
    s32 hasError;
};

struct SqState8EE
{
    u8 pad00[0x60];
    SqVm8EE* vm;
    u8 pad68[0x10];
    u32 top;
    u8 pad7C[0x0c];
    SqArg8EE* stack;
};

struct EngineObj360
{
    EngineVtbl360* vtbl;
};

struct RefObjVtbl
{
    u8 pad00[0x08];
    void (*Release)(void* self, s32 flags);
};

struct RefObj
{
    RefObjVtbl* vtbl;
};

extern "C"
{
    extern u8* g_Entities_16570C5C0;
    extern LockObj* g_Lock_14D415020;
    extern u8 g_FlagA_1423312E8;
    extern u8 g_FlagB_1423312F8;
    extern EngineObj360* g_Engine_14D415040;
    extern u8 g_SlotPoolBase_1685AE020[];
    extern const char* g_SlotNames_14131A440[];

    void Notify804C10_1409A7570(u8* self, const char* name);
    void ProcKey_140246150(s32 key);
    void Warning_1408DDB70(const char* fmt, ...);
    s32 SqGet_141064850(SqState8EE* s, s32 idx);
    void SqPushString_141061B50(SqState8EE* s, const char* str, s32 len);
    void SqHandleError_141055B50(void* errObj, SqState8EE* s);
}

} // namespace AgW1cFresh

using namespace AgW1cFresh;

// @decomp va=0x1408cee50 symbol=CheckEntStateF90_1408CEE50 status=cleaned name=sub_1408cee50 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckEntStateF90_1408CEE50(u8* self)
{
    EntStateVtbl* vt = *reinterpret_cast<EntStateVtbl**>(self);
    if (vt->Check4D8(self))
        return true;
    vt = *reinterpret_cast<EntStateVtbl**>(self);
    if (!vt->Check598(self))
        return false;
    s64 idx = *reinterpret_cast<s32*>(self + 0x1a34);
    s32 st = *reinterpret_cast<s32*>(g_Entities_16570C5C0 + idx * 0x1ac8 + 0xf90);
    switch (st)
    {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 15:
    case 16:
        return true;
    default:
        return false;
    }
}

// @decomp va=0x140804c10 symbol=LockAndNotify_140804C10 status=cleaned name=sub_140804c10 subsys=client_entities
extern "C" DECOMP_NOINLINE void LockAndNotify_140804C10(u8* self, const char* a, const char* b)
{
    if (a[0] == '\0' && b[0] == '\0')
        return;
    u32 tok = g_Lock_14D415020->vtbl->Lock(g_Lock_14D415020);
    if (a[0] != '\0' && (!g_FlagA_1423312E8 || g_FlagB_1423312F8))
        Notify804C10_1409A7570(self, a);
    g_Lock_14D415020->vtbl->Unlock(g_Lock_14D415020, tok);
    g_Lock_14D415020->vtbl->Finish(g_Lock_14D415020, 0, 1);
}

// @decomp va=0x14092def0 symbol=PanelReleaseByKey_14092DEF0 status=cleaned name=sub_14092def0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PanelReleaseByKey_14092DEF0(u8* self)
{
    if (!(*reinterpret_cast<PanelVtbl**>(self))->HasKey(self))
        return;
    s32 key = (*reinterpret_cast<PanelVtbl**>(self))->GetKey(self, 0);
    const char* name = g_Engine_14D415040->vtbl->GetName(g_Engine_14D415040, key);
    if (name[0] == '\0')
        return;
    ProcKey_140246150(key);
    RefObj** refs = reinterpret_cast<RefObj**>(self + 0x150);
    for (s32 i = 0; i < 2; ++i)
    {
        if (refs[i])
            refs[i]->vtbl->Release(refs[i], 2);
    }
}

// @decomp va=0x140888dd0 symbol=AllocSlotOrWarn_140888DD0 status=cleaned name=sub_140888dd0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 AllocSlotOrWarn_140888DD0(u8* pool, s32 slot, const char* name)
{
    s32* counts = reinterpret_cast<s32*>(pool + 0x14);
    s32* limits = reinterpret_cast<s32*>(pool);
    if (counts[slot] >= limits[slot])
    {
        s64 poolIdx = (pool - g_SlotPoolBase_1685AE020) / 0x20c;
        Warning_1408DDB70("Too many script networked %s in category \"%s\" (max %d, see console for list)", name, g_SlotNames_14131A440[poolIdx], limits[slot]);
        return -1;
    }
    return counts[slot]++;
}

// @decomp va=0x140937b30 symbol=PanelReleaseIfActive_140937B30 status=cleaned name=sub_140937b30 subsys=client_entities
extern "C" DECOMP_NOINLINE void PanelReleaseIfActive_140937B30(u8* self)
{
    if (!(*reinterpret_cast<PanelVtbl**>(self))->HasKey(self))
        return;
    if ((*reinterpret_cast<PanelVtbl**>(self))->Check140(self))
        (*reinterpret_cast<PanelVtbl**>(self))->Action230(self);
    RefObj** refs = reinterpret_cast<RefObj**>(self + 0x150);
    for (s32 i = 0; i < 2; ++i)
    {
        if (refs[i])
            refs[i]->vtbl->Release(refs[i], 2);
    }
}

// @decomp va=0x14092c820 symbol=FindOrRegisterItem_14092C820 status=cleaned name=sub_14092c820 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 FindOrRegisterItem_14092C820(void* unused, const char* name)
{
    (void)unused;
    s32 idx = g_Engine_14D415040->vtbl->FindItem(g_Engine_14D415040, name);
    if (idx != -1)
        return idx;
    idx = g_Engine_14D415040->vtbl->AllocItem(g_Engine_14D415040, 0);
    g_Engine_14D415040->vtbl->RegisterItem(g_Engine_14D415040, idx, name, 1, false);
    return idx;
}

// @decomp va=0x1408ee670 symbol=SqTableLookupString_1408EE670 status=cleaned name=sub_1408ee670 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SqTableLookupString_1408EE670(SqState8EE* s)
{
    s32 res;
    if (s->stack[s->top - 2].type != 0x0a000020u)
    {
        Warning_1408DDB70("First argument must be a table.");
        res = 0;
    }
    else if (SqGet_141064850(s, -2) < 0)
    {
        Warning_1408DDB70("Lookup failed.");
        res = 0;
    }
    else if (s->stack[s->top - 1].type != 0x08000010u)
    {
        Warning_1408DDB70("Expected a string as value for key.");
        res = 0;
    }
    else
    {
        SqPushString_141061B50(s, reinterpret_cast<const char*>(s->stack[s->top - 1].val + 0x40), -1);
        res = 1;
    }
    if (s->vm->hasError != 0)
    {
        SqHandleError_141055B50(s->vm->errorObj, s);
        return -1;
    }
    return res;
}
