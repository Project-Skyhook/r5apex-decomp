#include "tier0/platform.h"

extern "C" void sub_140464C60(const char* fmt, ...);
extern "C" void* sub_14047BDA0(void* table, const char* name);
extern "C" void sub_1408EB320(void* buf, const char* fmt, ...);
extern "C" u8 sub_141055630(void* vm, const char* fullPath, const char* relPath, int flag);

extern "C" u8 g_Global_14132A0A8[];
extern "C" void* g_Global_14D4EC358;
extern "C" u8 g_Global_1647CCF48[];
extern "C" int g_Global_14D4D96B8[];
extern "C" void* g_Global_1685AEA60[][1024];

struct ScriptPathBuf
{
    void* vtable;       // +0x00
    u8 flags;           // +0x08
    char text[263];     // +0x09..+0x10F
    u64 tail;           // +0x110
};

// @decomp va=0x1408b14b0 symbol=CSquirrelVM_PrecompileClientScripts status=cleaned name=CSquirrelVM::PrecompileClientScripts subsys=client_entities
extern "C" DECOMP_NOINLINE bool CSquirrelVM_PrecompileClientScripts(void* vm, int slot, const char* const* scriptPaths, int scriptCount)
{
    int* pCount = &g_Global_14D4D96B8[slot];
    ScriptPathBuf bufA;
    ScriptPathBuf bufB;
    if (scriptCount + *pCount > 1024)
    {
        sub_140464C60("Too many precompiled scripts; increase MAX_PRECOMPILED_SCRIPTS");
    }

    using PrecompileNotifyFn = void(__fastcall*)(void*, int, int);
    for (int i = 0; i < scriptCount; ++i)
    {
        (*reinterpret_cast<PrecompileNotifyFn*>(*reinterpret_cast<u8**>(g_Global_14D4EC358) + 0x58))(g_Global_14D4EC358, -1, 0);
        bufA.vtable = g_Global_14132A0A8;
        bufA.flags = 1;
        bufA.text[0] = 0;
        bufA.tail = 0;
        sub_1408EB320(&bufA, "scripts/vscripts/%s", scriptPaths[i]);
        if (!sub_141055630(vm, bufA.text, scriptPaths[i], 0))
        {
            const char* name = scriptPaths[i];
            void* handle = (name && *name) ? sub_14047BDA0(g_Global_1647CCF48, name) : nullptr;
            int n = *pCount;
            g_Global_1685AEA60[slot][n] = handle;
            *pCount = n + 1;
            return false;
        }
    }

    for (int i = 0; i < scriptCount; ++i)
    {
        (*reinterpret_cast<PrecompileNotifyFn*>(*reinterpret_cast<u8**>(g_Global_14D4EC358) + 0x58))(g_Global_14D4EC358, -1, 0);
        bufB.vtable = g_Global_14132A0A8;
        bufB.flags = 1;
        bufB.text[0] = 0;
        bufB.tail = 0;
        sub_1408EB320(&bufB, "scripts/vscripts/%s", scriptPaths[i]);
        bool ok = (bufB.text[0] != 0) ? (sub_141055630(vm, bufB.text, scriptPaths[i], 1) != 0) : false;
        const char* name = scriptPaths[i];
        void* handle = (name && *name) ? sub_14047BDA0(g_Global_1647CCF48, name) : nullptr;
        int n = *pCount;
        g_Global_1685AEA60[slot][n] = handle;
        *pCount = n + 1;
        if (!ok)
            return false;
    }

    return true;
}
