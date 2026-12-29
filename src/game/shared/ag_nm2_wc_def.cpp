// Shared script predicate invocation helper for entity pairs.
#include "tier0/platform.h"

struct ScriptVariant
{
    union
    {
        u64  val;
        bool bVal;
    };
    u16 pad08;
    u16 pad0a;
    u16 flags;  // +0x0c
    u16 type;   // +0x0e

    FORCEINLINE ScriptVariant() : bVal(false), flags(0), type(6) {}
    FORCEINLINE ScriptVariant(u64 v) : val(v), flags(0), type(0x23) {}
};
static_assert(sizeof(ScriptVariant) == 0x10, "ScriptVariant size");

struct SQHolder
{
    u8    pad00[0x08];
    void* vmWrap; // +0x08
};

extern "C" {
extern void*     g_ScriptFn_141725c58;
extern SQHolder* g_pScriptVM_14d4ea680;
u64  Ent_GetScriptInstance_140b5eb70(void* ent);
void Script_Call_141055bf0(void* vm, void* fn, ScriptVariant* args, s32 nargs, ScriptVariant* ret, void* nullPtr);
void SQ_ReleaseTable_140b34440(void* tbl, u64 val);
void Mem_Free_14117fcf0(u64 ptr, s32 sz);
}

// @decomp va=0x140fa1990 symbol=Script_CheckPair_140FA1990 status=cleaned name=sub_140fa1990 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Script_CheckPair_140FA1990(void* entA, void* entB)
{
    void* fn = g_ScriptFn_141725c58;
    if (!fn)
        return true;

    ScriptVariant ret;
    ret.bVal = false;
    u64 instB = Ent_GetScriptInstance_140b5eb70(entB);
    u64 instA = Ent_GetScriptInstance_140b5eb70(entA);

    ScriptVariant args[2];
    args[0].val = instA;
    args[0].flags = 0;
    args[0].type = 0x23;
    args[1].flags = 0;
    args[1].type = 0x23;
    args[1].val = instB;

    Script_Call_141055bf0(g_pScriptVM_14d4ea680, fn, args, 2, &ret, nullptr);

    bool result = false;
    u16 type = ret.type;
    u64 val = ret.val;
    if (type == 6)
    {
        result = ret.bVal;
    }
    else if (type == 0x23 && (*reinterpret_cast<u32*>(val) & 0x8000000u))
    {
        u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(g_pScriptVM_14d4ea680->vmWrap) + 0x60);
        SQ_ReleaseTable_140b34440(sub + 0x4050, val);
    }

    if (ret.flags & 1)
    {
        switch (static_cast<s16>(type))
        {
        case 0x22:
        case 0x29:
            Mem_Free_14117fcf0(val, 1);
            break;
        case 0x23:
            Mem_Free_14117fcf0(val, 8);
            break;
        }
    }
    return result;
}
