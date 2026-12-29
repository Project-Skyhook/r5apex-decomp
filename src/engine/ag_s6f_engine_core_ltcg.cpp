// @decomp-ltcg
// Source Engine: Engine core mutex-guarded global list insertion under LTCG.
#include "tier0/platform.h"

extern u8 g_ListMutex[];     // 0x15fa45c80
extern s32 g_ListNextId;     // 0x141716e18
extern u8 g_ListHead[];      // 0x14b377748
extern void* g_ListLastNode; // 0x14b377740
extern "C" s32 __fastcall Mtx_Lock(void* mtx);   // 0x141159080
extern "C" s32 __fastcall Mtx_Unlock(void* mtx); // 0x1411590e0
extern "C" void __fastcall Mtx_Throw(s32 err);   // 0x141158ba8

// Non-annotated helper mirroring the retail LTCG list-insert callee (0x1401f3d90) whose 2nd/4th args are dead.
static DECOMP_NOINLINE void* List_Insert_Stub(void* head, s32 unused1, s32 id, s32 unused2, void* val)
{
    (void)unused1;
    (void)unused2;
    reinterpret_cast<void**>(head)[id & 1] = val;
    return head;
}

// External anchor preventing LTCG from constant-propagating g_ListHead into List_Insert_Stub.
extern "C" __declspec(dllexport) void* __fastcall Keep_List_Insert_Ref(void* head, s32 id, void* val)
{
    return List_Insert_Stub(head, 0, id, 0, val);
}

// @decomp va=0x1401f0b20 symbol=GlobalList_PushLocked status=cleaned name=GlobalList_PushLocked subsys=engine_core
extern "C" __declspec(dllexport) DECOMP_NOINLINE void __fastcall GlobalList_PushLocked(void* val)
{
    s32 err = Mtx_Lock(g_ListMutex);
    if (err)
        Mtx_Throw(err);
    s32 id = g_ListNextId;
    g_ListNextId = id + 1;
    g_ListLastNode = List_Insert_Stub(g_ListHead, 0, id, 0, val);
    err = Mtx_Unlock(g_ListMutex);
    if (err)
        Mtx_Throw(err);
}
