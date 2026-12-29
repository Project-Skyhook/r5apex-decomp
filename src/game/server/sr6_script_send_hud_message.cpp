#include "tier0/platform.h"

struct SQObject
{
    u32 _type;
    u32 _pad;
    u64 _val;
};

struct SQVMContext
{
    u8 pad_00[17448];
    void* m_pErrorHandler; // 0x4428
    u8 pad_4430[8];
    s32 m_bHasError;       // 0x4438
};

struct SQVM
{
    u8 pad_00[88];
    SQObject* m_pStack;    // 0x58
    SQVMContext* m_pCtx;   // 0x60
};

class CBaseEntity
{
public:
    FORCEINLINE bool IsPlayer()
    {
        using Fn = bool (*)(CBaseEntity*);
        return (*reinterpret_cast<Fn**>(this))[744 / 8](this);
    }
};

extern "C" void SQVM_ScriptError_1408DDB70(const char* fmt, ...);
extern "C" s32 SendHudMessageInternal_140E45D90(SQVM* v, CBaseEntity* ent, u32 startArg);
extern "C" void SQVM_HandleError_141055B50(void* handler, SQVM* v);
extern "C" CBaseEntity* SQVM_GetEntityFromObj_141056980(SQVM* v, SQObject* obj, void* entClass);

extern "C" u8 g_Global_1423A29D0[];

// @decomp va=0x140e5e070 symbol=Script_SendHudMessage_140E5E070 status=cleaned name=Script_SendHudMessage subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 Script_SendHudMessage_140E5E070(SQVM* v)
{
    SQObject* args = v->m_pStack;
    CBaseEntity* ent;
    s32 ret;

    if (args[1]._type != 0x1000001u)
    {
        SQObject param = args[1];
        ent = SQVM_GetEntityFromObj_141056980(v, &param, g_Global_1423A29D0);
        if (!ent)
        {
            SQVM_ScriptError_1408DDB70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
            ret = 0;
            goto check_error;
        }
        if (!ent->IsPlayer())
        {
            SQVM_ScriptError_1408DDB70("Target ent must be a player.");
            ret = 0;
            goto check_error;
        }
        if (!ent->IsPlayer())
            ent = nullptr;
    }
    else
    {
        ent = nullptr;
    }
    ret = SendHudMessageInternal_140E45D90(v, ent, 3u);

check_error:
    SQVMContext* vmCtx = v->m_pCtx;
    if (vmCtx->m_bHasError)
    {
        SQVM_HandleError_141055B50(vmCtx->m_pErrorHandler, v);
        return -1;
    }
    return static_cast<u32>(ret);
}
