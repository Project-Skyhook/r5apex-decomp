// Scoped entity state/flag wrapper around dispatch call.
#include "tier0/platform.h"
#include <intrin.h>

struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[1];
};

struct NetGlobals
{
    u8 pad_00[0x78];
    DirtyTable* m_pDirtyTbl;
};

extern "C" NetGlobals* g_pNetGlobals_14D4EC368;

struct ScopedEntVTable
{
    u8 pad_00[0x6f8];
    void (*OnFlagChange)(struct ScopedEnt*, u32* pField);
};

struct NetFlagsVar
{
    u32 m_Value;

    FORCEINLINE void Set(u32 val);
};

struct ScopedEnt
{
    ScopedEntVTable* vtbl;  // +0x00
    u8 pad_08[0x58 - 0x08];
    s16 m_nDirtyIdx;        // +0x58
    u8 pad_5a[0x234 - 0x5a];
    NetFlagsVar m_fFlags;   // +0x234
    u8 pad_238[0x65f0 - 0x238];
    s32 m_nState;           // +0x65f0
};

FORCEINLINE void NetFlagsVar::Set(u32 val)
{
    if (m_Value != val)
    {
        ScopedEnt* outer = reinterpret_cast<ScopedEnt*>(reinterpret_cast<u8*>(this) - 0x234);
        outer->vtbl->OnFlagChange(outer, &m_Value);
        m_Value = val;
    }
}

struct ScopedOwner
{
    u8 pad_00[0x08];
    ScopedEnt* m_pEnt;      // +0x08
    u8 pad_10[0x478 - 0x10];
    void* m_pData;          // +0x478
};

struct DispatchCtx
{
    u8 data[0x60];
};

extern "C" void ScopedDispatch_Init_140BAE8A0(ScopedEnt* ent, void* data, DispatchCtx* outCtx);
extern "C" void ScopedDispatch_Run_140BB20C0(DispatchCtx* ctx, void* a2, void* a3, void* a4);

static FORCEINLINE void SetEntState(ScopedEnt* ent, s32 state)
{
    if (ent->m_nState != state)
    {
        s16 idx = ent->m_nDirtyIdx;
        if (idx != -1)
            _InterlockedOr16(&g_pNetGlobals_14D4EC368->m_pDirtyTbl->m_Flags[idx], 0x200);
        ent->m_nState = state;
    }
}

static FORCEINLINE void SetEntFlags(NetFlagsVar* flags, u32 val)
{
    flags->Set(val);
}

// @decomp va=0x140b88de0 symbol=ScopedOwner_Dispatch_140B88DE0 status=cleaned name=ScopedOwner_Dispatch subsys=particles
extern "C" DECOMP_NOINLINE void ScopedOwner_Dispatch_140B88DE0(ScopedOwner* self, void* a2, void* a3, void* a4)
{
    ScopedEnt* ent = self->m_pEnt;
    s32 oldState = ent->m_nState;
    SetEntState(ent, 2);

    NetFlagsVar* flagVar = &self->m_pEnt->m_fFlags;
    u32 oldFlags = flagVar->m_Value;
    bool hadFlag = (oldFlags & 2u) != 0;
    flagVar->Set(oldFlags | 2u);

    DispatchCtx ctx;
    ScopedDispatch_Init_140BAE8A0(self->m_pEnt, self->m_pData, &ctx);
    ScopedDispatch_Run_140BB20C0(&ctx, a2, a3, a4);

    if (!hadFlag)
    {
        NetFlagsVar* fv = &self->m_pEnt->m_fFlags;
        fv->Set(fv->m_Value & ~2u);
    }

    SetEntState(self->m_pEnt, oldState);
}
