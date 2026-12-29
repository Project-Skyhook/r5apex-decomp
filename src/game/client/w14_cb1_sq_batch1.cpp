#include "tier0/platform.h"

namespace W14CB1SqBatch1
{

struct SQVMShared
{
    u8    pad_00[0x4428];
    void* m_pErrCtx;
    u8    pad_4430[0x08];
    s32   m_nErrFlag;
};

struct SQObject
{
    s32 type;
    s32 pad;
    union
    {
        u64   raw;
        s32   i;
        f32   f;
        void* p;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10");

struct SQState
{
    u8          pad_00[0x58];
    SQObject*   m_pArgs;
    SQVMShared* m_pShared;
};

extern "C"
{
    extern u8 g_typeTag_141F30CF0[];

    void sub_141055b50(void* errCtx, SQState* s);
    void* sub_141056980(SQState* s, SQObject* obj, void* tag);
    void sub_1408ddb70(const char* msg);
    void sub_1406ee190(void* ent);
}

static FORCEINLINE s32 RetZero(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag == 0)
        return 0;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

// @decomp va=0x1407aff70 symbol=SQ_ModelFX_DisableAllGroups_1407AFF70 status=matched name=sub_1407aff70 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ModelFX_DisableAllGroups_1407AFF70(SQState* s)
{
    SQObject obj = s->m_pArgs[1];
    u8* ent = reinterpret_cast<u8*>(sub_141056980(s, &obj, g_typeTag_141F30CF0));
    if (!ent)
        sub_1408ddb70("ModelFX_DisableAllGroups: null entity");
    else if (!*reinterpret_cast<void**>(ent + 0x448))
        sub_1408ddb70("ModelFX_DisableAllGroups: entity has no model FX");
    else
        sub_1406ee190(ent);
    return RetZero(s);
}

} // namespace W14CB1SqBatch1
