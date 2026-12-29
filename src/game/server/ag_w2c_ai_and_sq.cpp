// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Server AI position checks, pathfinding heap rebuild, and Squirrel entity property setter.

#include "tier0/platform.h"
#include <emmintrin.h>

namespace AgW2CAiAndSq
{

struct Vector
{
    float x, y, z;
};

struct CEntOffset
{
    void** vtable;
    u8 pad08[0x564];
    Vector m_vecOffset; // +0x56c
};

struct CChildRadius
{
    void** vtable;
};

struct CEntWithChild
{
    void** vtable;
    CChildRadius* m_pChild; // +0x08
};

struct PathNode
{
    u8 pad00[0xf8];
    s32 heapIdx; // +0xf8
};

struct PathHeapEntry
{
    PathNode* node;
    float cost;
    u32 pad0C;
};

struct SQVal
{
    u8 pad00[0x10];
    s32 type; // +0x10
    u32 pad14;
    union
    {
        float f;
        s32 i;
    } val; // +0x18
};

struct EntLinkTarget
{
    u8 pad00[0x258];
    float m_fl258; // +0x258
};

struct EntLink
{
    u8 pad00[0x08];
    EntLinkTarget* m_pTarget; // +0x08
};

struct SQEnt
{
    u8 pad00[0x3b8];
    EntLink* m_pLink; // +0x3b8
};

struct SQVMInner
{
    u8 pad00[0x4428];
    void* m_pErrorState; // +0x4428
    u8 pad4430[0x08];
    s32 m_nErrorCount;   // +0x4438
};

struct HSquirrelVM
{
    u8 pad00[0x58];
    SQVal* m_stackTop;   // +0x58
    SQVMInner* m_pInner; // +0x60
};

typedef s32 (*CheckPosFn)(CEntOffset* self, void* arg2, const Vector* offset);

extern "C"
{
    bool CheckWorldPos_140EBA610(CEntOffset* self, void* arg2, const Vector* worldPos);
    void DispatchWithRadius_140CAA6F0(CEntWithChild* self, CheckPosFn fn, void* p1, float f1, float scaled, s32 count, void* p2);

    extern s32 g_nPathHeapCount_141728110;
    extern PathHeapEntry g_PathHeap_16953AED0[];
    extern s32 g_nPathHeapDirty_16953AEA4;
    float CalcPathNodeCost_140D64490(PathNode* node);

    bool sq_getentity_1410586E0(HSquirrelVM* sqvm, SQEnt** outEnt);
    void SQ_ReportError_141055B50(void* errorState, HSquirrelVM* sqvm);
}

// @decomp va=0x140ca8820 symbol=CheckPosCallback_140CA8820 status=cleaned name=sub_140ca8820 subsys=server_and_world
// Tests whether a candidate local offset passes both world-space and entity-specific placement checks.
extern "C" DECOMP_NOINLINE s32 CheckPosCallback_140CA8820(CEntOffset* self, void* arg2, const Vector* offset)
{
    Vector worldPos;
    worldPos.x = self->m_vecOffset.x + offset->x;
    worldPos.y = self->m_vecOffset.y + offset->y;
    worldPos.z = self->m_vecOffset.z + offset->z;
    if (CheckWorldPos_140EBA610(self, arg2, &worldPos) &&
        reinterpret_cast<bool (*)(CEntOffset*, const Vector*, s32)>(self->vtable[0xe30 / 8])(self, offset, 0))
    {
        return 0;
    }
    return 1;
}

// @decomp va=0x140ca88b0 symbol=CallWithRadius_140CA88B0 status=cleaned name=sub_140ca88b0 subsys=server_and_world
// Dispatches the offset placement search using four times the child's clamped minimum radius.
extern "C" DECOMP_NOINLINE void CallWithRadius_140CA88B0(CEntWithChild* self, void* p1, float f1, void* p2)
{
    CChildRadius* child = self->m_pChild;
    float r = reinterpret_cast<float (*)(CChildRadius*)>(child->vtable[0xb48 / 8])(child);
    float minR = (r > 48.0f) ? reinterpret_cast<float (*)(CChildRadius*)>(child->vtable[0xb48 / 8])(child) : 48.0f;
    DispatchWithRadius_140CAA6F0(self, &CheckPosCallback_140CA8820, p1, f1, minR * 4.0f, 4, p2);
}

// @decomp va=0x140d640e0 symbol=PathHeap_Rebuild_140D640E0 status=cleaned name=sub_140d640e0 subsys=server_and_world
// Re-evaluates every node cost in the 1-indexed pathfinding min-heap and sifts improved entries upward.
extern "C" DECOMP_NOINLINE void PathHeap_Rebuild_140D640E0()
{
    for (s32 i = 1; i < g_nPathHeapCount_141728110; i++)
    {
        PathHeapEntry* entry = &g_PathHeap_16953AED0[i];
        float newCost = CalcPathNodeCost_140D64490(entry->node);
        if (newCost >= entry->cost)
            continue;
        PathNode* node = entry->node;
        s32 idx = i;
        PathHeapEntry* cur = &g_PathHeap_16953AED0[idx];
        while (idx > 1)
        {
            s32 parent = idx / 2;
            PathHeapEntry* par = &g_PathHeap_16953AED0[parent];
            if (newCost >= par->cost)
                break;
            *cur = *par;
            cur->node->heapIdx = idx;
            cur = par;
            idx = parent;
        }
        cur->cost = newCost;
        cur->node = node;
        node->heapIdx = idx;
    }
    g_nPathHeapDirty_16953AEA4 = 0;
}

// @decomp va=0x140d13300 symbol=SQ_SetEntValue258_140D13300 status=cleaned name=sub_140d13300 subsys=server_and_world
// Squirrel native that clamps a numeric argument to non-negative and stores it on the linked entity target.
extern "C" DECOMP_NOINLINE s32 SQ_SetEntValue258_140D13300(HSquirrelVM* sqvm)
{
    SQEnt* ent;
    if (!sq_getentity_1410586E0(sqvm, &ent))
        return -1;

    SQVal* top = sqvm->m_stackTop;
    float val = (top->type == 0x5000004) ? top->val.f : static_cast<float>(top->val.i);
    if (EntLink* link = ent->m_pLink)
    {
        link->m_pTarget->m_fl258 = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(val)));
    }

    SQVMInner* inner = sqvm->m_pInner;
    if (inner->m_nErrorCount == 0)
        return 0;
    SQ_ReportError_141055B50(inner->m_pErrorState, sqvm);
    return -1;
}

} // namespace AgW2CAiAndSq
