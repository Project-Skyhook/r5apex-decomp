#include <string.h>
#include "tier0/platform.h"

namespace ClientEntityScript
{
struct CVar { u8 pad00[0x6c]; s32 nValue; };
struct ScriptVM { u8 pad00[0x28]; u64 counter; };
struct RandomStream { struct Vtbl { void* pad0[3]; s32 (*RandomInt)(RandomStream*, s32 lo, s32 hi); }* vtbl; };
struct ScriptEnt
{
    struct Vtbl
    {
        void* pad0[16];
        void* (*GetScriptDescriptor)(ScriptEnt*); // +0x80
        void* pad1[121];
        const char* (*GetClassName)(ScriptEnt*);  // +0x450
    }* vtbl;
    u8 pad08[0x30];
    s32 entIdx;             // +0x38
    u8 pad3c[0x44];
    void* scriptObj;        // +0x80
    const char* scriptKey;  // +0x88
    u8 bScripted;           // +0x90
    u8 pad91[0x490];
    char targetName[64];    // +0x521
};
extern "C" CVar* g_pCVarUniqueKey_1422E5758;
extern "C" ScriptVM* g_pScriptVM_14D4D9700;
extern "C" RandomStream* g_Random_14D415020;
extern "C" s32 Script_GetSeed_140466C70();
extern "C" s32 Q_snprintf_14047CBE0(char* dst, s32 size, const char* fmt, ...);
extern "C" void Error_140464C60(const char* msg, ...);
extern "C" const char* StringPool_Alloc_14047BDA0(void* pool, const char* str);
extern "C" u8 g_stringPool_1647CCF48[];
extern "C" void* Script_RegisterEnt_141056680(ScriptVM* vm, void* descriptor, void* ent, u32 type);

static FORCEINLINE const char* GenerateKey(ScriptEnt* self)
{
    char buf[1024];
    if (g_pCVarUniqueKey_1422E5758->nValue)
    {
        const char* name = self->targetName;
        if (!name)
            name = self->vtbl->GetClassName(self);
        ScriptVM* vm = g_pScriptVM_14D4D9700;
        size_t len = strlen(name);
        if (static_cast<s64>(len) + 41 <= 1024)
        {
            u64 id = vm->counter++;
            s32 seed = Script_GetSeed_140466C70();
            s32 rnd = g_Random_14D415020->vtbl->RandomInt(g_Random_14D415020, 0, 0xfff);
            Q_snprintf_14047CBE0(buf, 1024, "%x%x%llx_%s", rnd, seed, id, name);
        }
        else
        {
            Error_140464C60("GenerateUniqueKey: buffer too small");
            return nullptr;
        }
    }
    else
    {
        Q_snprintf_14047CBE0(buf, 1024, "_%d_cl_entityScriptId", self->entIdx);
    }
    if (buf[0])
        return StringPool_Alloc_14047BDA0(g_stringPool_1647CCF48, buf);
    else
        return nullptr;
}

}
using namespace ClientEntityScript;

// @decomp va=0x1407d91b0 symbol=Ent_BindScriptObject_1407D91B0 status=cleaned name=Ent_BindScriptObject subsys=animation
extern "C" DECOMP_NOINLINE void Ent_BindScriptObject_1407D91B0(ScriptEnt* self)
{
    if (!self->bScripted)
        return;
    if (!self->scriptKey)
        self->scriptKey = GenerateKey(self);
    void* descriptor = self->vtbl->GetScriptDescriptor(self);
    self->scriptObj = Script_RegisterEnt_141056680(g_pScriptVM_14D4D9700, descriptor, self, 0xa400000u);
}
