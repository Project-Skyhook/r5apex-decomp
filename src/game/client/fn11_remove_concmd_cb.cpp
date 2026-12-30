#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <string.h>

extern "C" __declspec(dllimport) u32 GetCurrentThreadId(void);
extern "C" void sub_1408DDB70(const char* fmt, ...);
extern "C" void sub_140B34440(void* table, void* obj);
extern "C" void sub_1410833A0(void* vm, const char* fmt, ...);
extern "C" void sub_14109AED0(void* vm, void* obj, void* outStrObj);
extern "C" void sub_14119FFD0(void* dst, int val, size_t size);

struct SQObj_140784730
{
    u32 type;
    u32 pad04;
    u8* ptr;
};

struct ConCmdCallback_140784730
{
    SQObj_140784730 func;
    void* cmd;
    ConCmdCallback_140784730* prev;
    ConCmdCallback_140784730* next;
};

struct SQVM_140784730
{
    u8 pad00[0x58];
    SQObj_140784730* stack;
    u8* sharedState;
};

struct ConCmd_140784730
{
    u8 pad00[0x40];
    void* callback;
    ConCmdCallback_140784730* listHead;
};

extern "C" u8 g_Global_1401B3280[];
extern "C" void* g_Global_14D40B348;
extern "C" u8 g_Global_168590E00[];
extern "C" u32 g_Global_168592DD4;
extern "C" ConCmdCallback_140784730* g_Global_16859AC20;

static inline bool SameSQObj_140784730(const SQObj_140784730& a, const SQObj_140784730& b)
{
    u32 t = a.type;
    u8* p = a.ptr;
    return (p == b.ptr && t == b.type && a.pad04 == b.pad04) ||
           (t == b.type && t == 0x8000100u && *(u64*)(p + 0x58) == *(u64*)(b.ptr + 0x58));
}

// @decomp va=0x140784730 symbol=Func_140784730 status=cleaned name=Script_RemoveConCommandCallback subsys=client_entities
extern "C" DECOMP_NOINLINE int Func_140784730(SQVM_140784730* vm)
{
    SQObj_140784730* arg1 = vm->stack + 1;
    SQObj_140784730 strObj;
    if (arg1->type != 0x8000010u)
    {
        strObj.type = 0x1000001u;
        strObj.pad04 = 0;
        strObj.ptr = 0;
        sub_14109AED0(vm, arg1, &strObj);
        sub_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", strObj.ptr + 0x40);
        if ((strObj.type & 0x8000000u) != 0)
        {
            if (--(*(u32*)(strObj.ptr + 8)) == 0)
            {
                ((void (*)(void*))(*(void***)strObj.ptr)[1])(strObj.ptr);
            }
        }
        sub_1408DDB70("Bad commandName parameter");
        return -1;
    }

    const char* cmdName = (const char*)(arg1->ptr + 0x40);
    SQObj_140784730 cbObj = vm->stack[2];
    void** cvarVtbl = *(void***)g_Global_14D40B348;
    ConCmd_140784730* cmd = (ConCmd_140784730*)((void* (*)(void*, const char*))cvarVtbl[0x90 / 8])(g_Global_14D40B348, cmdName);
    if (!cmd)
    {
        sub_1408DDB70("No ConCommand with name '%s' exists", cmdName);
        return -1;
    }

    ConCmdCallback_140784730* node = cmd->listHead;
    GetCurrentThreadId();
    while (node != 0)
    {
        if (SameSQObj_140784730(node->func, cbObj))
            break;
        node = node->next;
    }

    if (!node)
    {
        sub_1408DDB70("ConCommand '%s' does not has this callback registered", cmdName);
        return -1;
    }

    if (node->next != 0 || node->prev != 0 || cmd->listHead == node)
    {
        ConCmdCallback_140784730** pNext = &node->next;
        if (*pNext)
            (*pNext)->prev = node->prev;
        if (node->prev)
            node->prev->next = *pNext;
        if (cmd->listHead == node)
            cmd->listHead = *pNext;
        *pNext = 0;
        node->prev = 0;
    }

    if (!cmd->listHead)
        cmd->callback = g_Global_1401B3280;

    if ((node->func.type & 0x8000000u) != 0)
        sub_140B34440(vm->sharedState + 0x4050, node);

    memset(node, 0, sizeof(*node));

    if (g_Global_16859AC20 != node)
    {
        if (g_Global_16859AC20 != 0)
            g_Global_16859AC20->prev = node;
        node->next = g_Global_16859AC20;
        g_Global_16859AC20 = node;
    }

    sub_14119FFD0(g_Global_168590E00, 0, 0x78);
    g_Global_168592DD4 = 0;
    return 0;
}
