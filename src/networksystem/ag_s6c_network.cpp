// Source Engine: Network list traversal, registry integer read, opcode
// dispatch loop, and reference-counted handle wrappers.
#include "tier0/platform.h"

extern "C" {
    __declspec(dllimport) void AcquireSRWLockExclusive(void* lock); // 0x1412969c0
    __declspec(dllimport) void ReleaseSRWLockExclusive(void* lock); // 0x1412969b0
    __declspec(dllimport) s32 RegQueryValueExA(
        void* hKey, const char* name, u32* reserved, u32* type, void* data, u32* size); // 0x141296060
}

extern u8 g_NetListLock;      // 0x16073acf8
extern void* g_RefMgr_32c520; // 0x14d40b378

struct NetListNode
{
    u8 pad00[0x48];
    NetListNode* next; // +0x48
};

struct NetListOwner
{
    u64 pad00;
    NetListNode* head; // +0x08
};

// @decomp va=0x1402cfab0 symbol=NetList_GetTail status=cleaned name=sub_1402cfab0 subsys=network
extern "C" DECOMP_NOINLINE NetListNode* NetList_GetTail(NetListOwner* self)
{
    AcquireSRWLockExclusive(&g_NetListLock);
    NetListNode* cur = self->head;
    if (cur)
    {
        while (cur->next)
            cur = cur->next;
    }
    ReleaseSRWLockExclusive(&g_NetListLock);
    return cur;
}

struct CRegistryObj
{
    u64 pad00;
    u8 valid;   // +0x08
    u8 pad09[0x07];
    void* hKey; // +0x10
};

// @decomp va=0x140336560 symbol=CRegistry_ReadInt status=cleaned name=CRegistry::ReadInt subsys=network
extern "C" DECOMP_NOINLINE s32 CRegistry_ReadInt(CRegistryObj* self, const char* key, s32 defaultVal)
{
    if (!self->valid)
        return defaultVal;
    s32 val;
    u32 type;
    u32 size = 4;
    if (RegQueryValueExA(self->hKey, key, nullptr, &type, &val, &size) != 0)
        return defaultVal;
    if (type != 4)
        return defaultVal;
    return val;
}

struct NetDispatchIter
{
    u8** streamPtr; // +0x00
    u64 pad08;
    u8* endBase;    // +0x10
};

struct NetDispatcher
{
    NetDispatchIter* iter; // +0x00
    u8 pad08[0x10];
    u8** curPtr;           // +0x18
};

extern void (*g_NetOpcodeTable[256])(NetDispatcher*, u32); // 0x141300a00

// @decomp va=0x1402f31d0 symbol=NetDispatcher_Run status=cleaned name=sub_1402f31d0 subsys=network
extern "C" DECOMP_NOINLINE void NetDispatcher_Run(NetDispatcher* self, s32 len)
{
    u8* end = self->iter->endBase + len;
    u8** cur = self->curPtr;
    do
    {
        u8 op = *(*cur)++;
        g_NetOpcodeTable[op](self, op);
    } while (*cur != end);
}

struct NetRefObj
{
    void* ptr; // +0x00
};

// @decomp va=0x14032c520 symbol=NetRef_Assign status=cleaned name=sub_14032c520 subsys=network
extern "C" DECOMP_NOINLINE void NetRef_Assign(NetRefObj* self, void* next)
{
    void* cur = self->ptr;
    if (cur == next)
        return;
    if (cur && g_RefMgr_32c520)
    {
        ((void (*)(void*, s32))(*(void***)cur)[0x78 / 8])(cur, -1);
        void* p = self->ptr;
        ((void (*)(void*))(*(void***)p)[0xf0 / 8])(p);
        self->ptr = nullptr;
    }
    self->ptr = next;
    if (next)
        ((void (*)(void*, s32))(*(void***)next)[0x70 / 8])(next, -1);
}

struct NetScopedRef
{
    void* ptr; // +0x00
    u8 flag;   // +0x08
};

// @decomp va=0x14032c4b0 symbol=NetScopedRef_Assign status=cleaned name=sub_14032c4b0 subsys=network
extern "C" DECOMP_NOINLINE void NetScopedRef_Assign(NetScopedRef* self, const NetScopedRef* other)
{
    void* cur = self->ptr;
    void* nxt = other->ptr;
    if (cur == nxt)
        return;
    if (cur && g_RefMgr_32c520)
    {
        if (!self->flag)
            ((void (*)(void*))(*(void***)cur)[0x68 / 8])(cur);
        self->ptr = nullptr;
        nxt = other->ptr;
    }
    self->ptr = nxt;
    if (nxt)
    {
        ((void (*)(void*))(*(void***)nxt)[0x60 / 8])(nxt);
        void* p = self->ptr;
        self->flag = ((bool (*)(void*))(*(void***)p)[0x160 / 8])(p);
    }
}

// @decomp va=0x14032c3c0 symbol=NetScopedRef_Create status=cleaned name=sub_14032c3c0 subsys=network
extern "C" DECOMP_NOINLINE void NetScopedRef_Create(NetScopedRef* self, void* arg1, s32 unused, void* arg3)
{
    (void)unused;
    void* cur = self->ptr;
    void* mgr = g_RefMgr_32c520;
    if (cur && mgr)
    {
        if (!self->flag)
        {
            ((void (*)(void*))(*(void***)cur)[0x68 / 8])(cur);
            mgr = g_RefMgr_32c520;
        }
        self->ptr = nullptr;
    }
    void* created = ((void* (*)(void*, void*, s32, void*))(*(void***)mgr)[0x328 / 8])(mgr, arg1, 0, arg3);
    self->ptr = created;
    self->flag = ((bool (*)(void*))(*(void***)created)[0x160 / 8])(created);
}
