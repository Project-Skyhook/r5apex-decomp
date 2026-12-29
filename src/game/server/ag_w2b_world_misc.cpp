// @decomp-flags /fp:precise
// Miscellaneous server_and_world exact helpers.

#include "tier0/platform.h"

namespace AgW2BWorldMisc
{
struct CBaseEntity
{
    void** vftable;             // +0x00
    u32 m_hEnt;                 // +0x08
    u8 pad0c[0x304];
    u32 m_hParent310;           // +0x310
    u8 pad314[0xf70];
    u32 m_hTarget1284;          // +0x1284
};

struct CEntInfo48
{
    CBaseEntity* m_pEntity;     // +0x00
    s32 m_SerialNumber;         // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct NetVarDesc32
{
    u8 pad00[0x0c];
    s32 m_nType;                // +0x0c
    s32 m_nIndex;               // +0x10
    u8 pad14[0x0c];
};
static_assert(sizeof(NetVarDesc32) == 0x20, "NetVarDesc32 stride");

struct LinkNode24
{
    u64 m_data;                 // +0x00
    s64 m_prev;                 // +0x08
    s64 m_next;                 // +0x10
};
static_assert(sizeof(LinkNode24) == 0x18, "LinkNode24 stride");

struct LinkListMgr
{
    LinkNode24* m_pMemory;      // +0x00
    s64 m_nAlloc;               // +0x08
    s64 m_pad10;                // +0x10
    s64 m_nHead;                // +0x18
    s64 m_nTail;                // +0x20
    s64 m_pad28;                // +0x28
    s64 m_nCount;               // +0x30
    s64 m_pad38;                // +0x38
    s64 m_nHighWater;           // +0x40
};

struct LimitHolder
{
    u8 pad00[0x6c];
    s32 m_nLimit;               // +0x6c
};

extern "C"
{
    extern CEntInfo48 g_EntList_14241F1A8[];
    extern NetVarDesc32 g_NetVars_169509820[];
    extern LinkListMgr g_LinkMgr_1423A2A50;
    extern s64 g_nCursor_14238DD88;
    extern LimitHolder* g_pLimit_1423A1208;

    void Warning_1408DDB70(const char* fmt, ...);
    void BuildTempData_140C37840(void* buf);
    void FireTarget_140DF2DB0(CBaseEntity* self, CBaseEntity* target, void* data);
    s32 LinkStep_140D088A0(u64 obj);
    void PlayFirstAndThirdImpl_140DDB960(CBaseEntity* ent, const char* fpAnim, const char* tpAnim);
}

static __forceinline CBaseEntity* ResolveHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

typedef bool (*FnBool)(void*);
typedef void (*FnVoidIntPtr)(void*, s32, void*);

// @decomp va=0x140c19690 size=97 symbol=SetNetVarEntity_140C19690 status=cleaned name=sub_140c19690 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SetNetVarEntity_140C19690(CBaseEntity* self, const char* name, s32 idx, CBaseEntity* val)
{
    if (g_NetVars_169509820[idx].m_nType != 7)
    {
        Warning_1408DDB70("Network var \"%s\" is not an entity", name);
        return false;
    }
    u32 h = val ? val->m_hEnt : 0xffffffffu;
    reinterpret_cast<FnVoidIntPtr>(self->vftable[0x910 / 8])(self, g_NetVars_169509820[idx].m_nIndex, &h);
    return true;
}

// @decomp va=0x140df2c90 size=111 symbol=FireWithSelfHandle_140DF2C90 status=cleaned name=sub_140df2c90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireWithSelfHandle_140DF2C90(CBaseEntity* self)
{
    u8 buf[0x80];
    BuildTempData_140C37840(buf);
    *reinterpret_cast<u32*>(buf + 0x2c) = self ? self->m_hEnt : 0xffffffffu;
    FireTarget_140DF2DB0(self, ResolveHandle(self->m_hTarget1284), buf);
}

// @decomp va=0x140d29920 size=144 symbol=UnlinkNode_140D29920 status=cleaned name=sub_140d29920 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UnlinkNode_140D29920(void* unused, s64 idx)
{
    if (static_cast<u64>(idx) >= static_cast<u64>(g_LinkMgr_1423A2A50.m_nAlloc) || idx > g_LinkMgr_1423A2A50.m_nHighWater)
        return;
    if (g_LinkMgr_1423A2A50.m_pMemory[idx].m_prev != idx)
    {
        LinkNode24* node = &g_LinkMgr_1423A2A50.m_pMemory[idx];
        if (node->m_prev != -1)
            g_LinkMgr_1423A2A50.m_pMemory[node->m_prev].m_next = node->m_next;
        else
            g_LinkMgr_1423A2A50.m_nHead = node->m_next;
        if (node->m_next != -1)
            g_LinkMgr_1423A2A50.m_pMemory[node->m_next].m_prev = node->m_prev;
        else
            g_LinkMgr_1423A2A50.m_nTail = node->m_prev;
        node->m_next = idx;
        node->m_prev = idx;
        --g_LinkMgr_1423A2A50.m_nCount;
    }
}

// @decomp va=0x140d08e80 size=211 symbol=LinkListSweep_140D08E80 status=cleaned name=sub_140d08e80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void LinkListSweep_140D08E80()
{
    s64 start = g_nCursor_14238DD88;
    if (static_cast<u64>(start) >= static_cast<u64>(g_LinkMgr_1423A2A50.m_nAlloc) ||
        start > g_LinkMgr_1423A2A50.m_nHighWater ||
        (g_LinkMgr_1423A2A50.m_pMemory[start].m_prev == start && g_LinkMgr_1423A2A50.m_pMemory[start].m_next != start))
    {
        start = g_LinkMgr_1423A2A50.m_nHead;
    }
    s64 cur = start;
    s32 total = 0;
    do
    {
        if (static_cast<u64>(cur) >= static_cast<u64>(g_LinkMgr_1423A2A50.m_nAlloc) ||
            cur > g_LinkMgr_1423A2A50.m_nHighWater ||
            (g_LinkMgr_1423A2A50.m_pMemory[cur].m_prev == cur && g_LinkMgr_1423A2A50.m_pMemory[cur].m_next != cur))
        {
            cur = g_LinkMgr_1423A2A50.m_nHead;
        }
        else
        {
            total += LinkStep_140D088A0(g_LinkMgr_1423A2A50.m_pMemory[cur].m_data);
            cur = g_LinkMgr_1423A2A50.m_pMemory[cur].m_next;
        }
    } while (cur != start && total <= g_pLimit_1423A1208->m_nLimit);
    g_nCursor_14238DD88 = cur;
}

// @decomp va=0x140ddbd40 size=193 symbol=PlayFirstAndThirdPersonAnimation_140DDBD40 status=cleaned name=sub_140ddbd40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PlayFirstAndThirdPersonAnimation_140DDBD40(CBaseEntity* ent, const char* fpAnim, const char* tpAnim)
{
    if (!ent || !reinterpret_cast<FnBool>(ent->vftable[0x2e8 / 8])(ent))
    {
        Warning_1408DDB70("PlayFirstAndThirdPersonAnimation(): Given entity is not a player\n");
        return;
    }
    if (ResolveHandle(ent->m_hParent310))
    {
        Warning_1408DDB70("PlayFirstAndThirdPersonAnimation(): Player should not be parented. Maybe use PlayFirstAndThirdPersonAnimationParented() instead.\n");
        return;
    }
    if (!fpAnim || !*fpAnim)
    {
        Warning_1408DDB70("PlayFirstAndThirdPersonAnimation(): No first-person animation given\n");
        return;
    }
    if (!tpAnim || !*tpAnim)
    {
        Warning_1408DDB70("PlayFirstAndThirdPersonAnimation(): No third-person animation given\n");
        return;
    }
    PlayFirstAndThirdImpl_140DDB960(ent, fpAnim, tpAnim);
}

} // namespace AgW2BWorldMisc
