// Source Engine: Particle effect handle command queue dispatch helpers.
#include "tier0/platform.h"
#include <windows.h>

struct EffectVec3
{
    f32 x, y, z;
};

struct EffectEntity
{
    u8 pad00[8];
    s32 entIndex; // +0x08
};

struct EffectInstance
{
    u8 pad00[0x7a0];
};

struct EffectSlot
{
    s32 handle;          // +0x00
    u8 pad04[4];
    u8 flag8;            // +0x08
    u8 flag9;            // +0x09
    u8 pad0A[0x16];
    EffectInstance* inst;// +0x20
};

struct EffectCmd
{
    s32 handle;          // +0x00
    s32 type;            // +0x04
    s32 entIndex;        // +0x08
    u32 pad0C;
    union {
        s32 i10;
        f32 f10;
        struct {
            u8 b10;
            u8 b11;
        };
    };                   // +0x10
    union {
        u8 b14;
        f32 f14;
    };                   // +0x14
    union {
        s32 i18;
        f32 f18;
    };                   // +0x18
    f32 f1c;             // +0x1c
    s32 attachType;      // +0x20
    s32 attachment;      // +0x24
    u8 pad28[0x18];
};
static_assert(sizeof(EffectCmd) == 0x40, "EffectCmd size");

struct EffectConVar
{
    u8 pad00[0x6c];
    s32 intVal; // +0x6c
};

extern CRITICAL_SECTION g_EffectLock;     // 0x16432bfc8
extern EffectSlot g_EffectSlots[0x4b0];   // 0x1647ccfd0
extern s32 g_EffectCmdCount;              // 0x1647c4f30
extern EffectCmd g_EffectCmdQueue[0x200]; // 0x1647c4f38
extern u8 g_EffectDeferred;               // 0x16432aac4
extern EffectConVar* g_EffectConVar;      // 0x1422e44c8

extern "C" {
    void Effect_FlushCmdQueue();                                                    // 0x1407fb960
    void Effect_Warn(const char* fmt, ...);                                         // 0x1408ddb70
    void Effect_ApplyCmd2(s32 handle, u8 a, u8 b);                                  // 0x1407fa2b0
    void Effect_ApplyCmd6_Immediate(s32 handle);                                    // 0x1407fadd0
    void Effect_SetFloatParam(EffectInstance* inst, f32 val);                       // 0x140b158f0
    void Effect_SetFadeParam(EffectInstance* inst, f32 val, u8 flag);               // 0x140b1c6f0
    void Effect_SetControlPoint(EffectInstance* inst, s32 idx, const EffectVec3* p);// 0x1405a8b20
    void Effect_ApplyCmd8(s32 handle, s32 idx, const EffectVec3* pos);              // 0x1407fb280
    void Effect_ApplyCmd9(s32 handle, s32 idx, const EffectEntity* ent);            // 0x1407fb410
}

// @decomp va=0x1407fae30 symbol=Effect_QueueStop status=cleaned name=sub_1407fae30 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueStop(s32 handle)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if (g_EffectCmdCount >= 0x200)
                Effect_FlushCmdQueue();
            if (g_EffectDeferred && g_EffectConVar->intVal)
            {
                EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                cmd.handle = handle;
                cmd.type = 6;
                cmd.b10 = 1;
            }
            else
            {
                Effect_ApplyCmd6_Immediate(handle);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407fabd0 symbol=Effect_QueueSetFloat5 status=cleaned name=sub_1407fabd0 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetFloat5(s32 handle, f32 val)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if (g_EffectCmdCount >= 0x200)
                Effect_FlushCmdQueue();
            if (g_EffectDeferred && g_EffectConVar->intVal)
            {
                EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                cmd.f10 = val;
                cmd.handle = handle;
                cmd.type = 5;
            }
            else if (g_EffectSlots[idx].handle == handle)
            {
                EffectInstance* inst = g_EffectSlots[idx].inst;
                if (inst)
                    Effect_SetFloatParam(inst, val);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407fa3a0 symbol=Effect_QueueCmd2 status=cleaned name=sub_1407fa3a0 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueCmd2(s32 handle, u8 a, u8 b)
{
    if (handle == -1)
        return;
    EnterCriticalSection(&g_EffectLock);
    u32 idx = handle & 0xffffu;
    if (idx < 0x4b0)
    {
        EffectSlot* slot = &g_EffectSlots[idx];
        if (slot->handle == handle && (slot->inst || slot->flag8))
        {
            if (g_EffectCmdCount >= 0x200)
                Effect_FlushCmdQueue();
            if (g_EffectDeferred && g_EffectConVar->intVal)
            {
                EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                cmd.handle = handle;
                cmd.type = 2;
                cmd.b10 = a;
                cmd.b11 = b;
            }
            else
            {
                Effect_ApplyCmd2(handle, a, b);
                EffectSlot* s = (slot->handle == handle) ? slot : 0;
                if (s->flag8)
                {
                    s->flag8 = 0;
                    s->flag9 = 1;
                }
            }
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407facc0 symbol=Effect_QueueSetFade6 status=cleaned name=sub_1407facc0 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetFade6(s32 handle, f32 val, u8 flag)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if (g_EffectCmdCount >= 0x200)
                Effect_FlushCmdQueue();
            if (g_EffectDeferred && g_EffectConVar->intVal)
            {
                EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                cmd.f14 = val;
                cmd.handle = handle;
                cmd.type = 6;
                cmd.b10 = 0;
                cmd.b11 = flag;
            }
            else if (g_EffectSlots[idx].handle == handle)
            {
                EffectInstance* inst = g_EffectSlots[idx].inst;
                if (inst)
                    Effect_SetFadeParam(inst, val, flag);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407faf20 symbol=Effect_QueueSetCP7 status=cleaned name=sub_1407faf20 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetCP7(s32 handle, s32 cpIdx, const EffectVec3* pos)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if ((u32)cpIdx <= 0x3f)
            {
                if (g_EffectCmdCount >= 0x200)
                    Effect_FlushCmdQueue();
                if (g_EffectDeferred && g_EffectConVar->intVal)
                {
                    EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                    cmd.handle = handle;
                    cmd.type = 7;
                    cmd.i10 = cpIdx;
                    cmd.f14 = pos->x;
                    cmd.f18 = pos->y;
                    cmd.f1c = pos->z;
                }
                else if (g_EffectSlots[idx].handle == handle)
                {
                    EffectInstance* inst = g_EffectSlots[idx].inst;
                    if (inst)
                        Effect_SetControlPoint(inst, cpIdx, pos);
                }
            }
            else
            {
                Effect_Warn("Invalid control point index '%d'.", cpIdx);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407fb310 symbol=Effect_QueueSetCP8 status=cleaned name=sub_1407fb310 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetCP8(s32 handle, s32 cpIdx, const EffectVec3* pos)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if ((u32)cpIdx <= 0x3f)
            {
                if (g_EffectCmdCount >= 0x200)
                    Effect_FlushCmdQueue();
                if (g_EffectDeferred && g_EffectConVar->intVal)
                {
                    EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                    cmd.handle = handle;
                    cmd.type = 8;
                    cmd.i10 = cpIdx;
                    cmd.f14 = pos->x;
                    cmd.f18 = pos->y;
                    cmd.f1c = pos->z;
                }
                else
                {
                    Effect_ApplyCmd8(handle, cpIdx, pos);
                }
            }
            else
            {
                Effect_Warn("Invalid control point index '%d'.", cpIdx);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}

// @decomp va=0x1407fb480 symbol=Effect_QueueSetCPEnt9 status=cleaned name=sub_1407fb480 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_QueueSetCPEnt9(s32 handle, s32 cpIdx, const EffectEntity* ent)
{
    EnterCriticalSection(&g_EffectLock);
    if (handle != -1)
    {
        u32 idx = handle & 0xffffu;
        if (idx < 0x4b0 && g_EffectSlots[idx].handle == handle)
        {
            if ((u32)cpIdx <= 0x3f)
            {
                if (g_EffectCmdCount >= 0x200)
                    Effect_FlushCmdQueue();
                if (g_EffectDeferred && g_EffectConVar->intVal)
                {
                    EffectCmd& cmd = g_EffectCmdQueue[g_EffectCmdCount++];
                    cmd.handle = handle;
                    cmd.type = 9;
                    cmd.i10 = cpIdx;
                    cmd.entIndex = ent ? ent->entIndex : -1;
                }
                else
                {
                    Effect_ApplyCmd9(handle, cpIdx, ent);
                }
            }
            else
            {
                Effect_Warn("Invalid control point index '%d'.", cpIdx);
            }
        }
        else
        {
            Effect_Warn("No existing effect for handle 0x%x.\n", handle);
        }
    }
    LeaveCriticalSection(&g_EffectLock);
}
