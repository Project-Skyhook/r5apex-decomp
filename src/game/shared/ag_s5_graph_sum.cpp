// @decomp-flags /fp:precise
// Source Engine: Recursive physics constraint graph mass accumulation.
#include "tier0/platform.h"

namespace
{
struct ConstraintDef
{
    uint8_t pad_0000[0x28];
    void* m_pType; // 0x28
};

struct GraphEdge
{
    ConstraintDef* m_pDef; // 0x00
    struct GraphNode* m_pNode; // 0x08
    GraphEdge* m_pNext;    // 0x10
};

struct GraphNode
{
    uint8_t pad_0000[0x48];
    GraphEdge* m_pEdges;   // 0x48
    uint8_t pad_0050[0xb0];
    float m_mass;          // 0x100
};
} // namespace

extern "C" uint8_t g_ConstraintTypeA_14172C168[];
extern "C" uint8_t g_ConstraintTypeB_14172C048[];

// @decomp va=0x140a84880 symbol=Phys_AccumulateConnectedMass_140A84880 status=cleaned name=Phys_AccumulateConnectedMass subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Phys_AccumulateConnectedMass_140A84880(
    int32_t maxDepth,
    const GraphNode* targetNode,
    const GraphNode* curNode,
    const GraphNode* prevNode)
{
    if (--maxDepth < 0)
        return -1.0f;

    float totalMass = curNode->m_mass;
    for (GraphEdge* edge = curNode->m_pEdges; edge != nullptr; edge = edge->m_pNext)
    {
        GraphNode* nextNode = edge->m_pNode;
        if (nextNode == prevNode)
            continue;
        if (nextNode == targetNode)
            return -1.0f;

        void* type = edge->m_pDef->m_pType;
        if (!type || type == g_ConstraintTypeA_14172C168 || type == g_ConstraintTypeB_14172C048)
            continue;

        if (!nextNode)
            return 3.402823466e+38f;

        float subMass = Phys_AccumulateConnectedMass_140A84880(maxDepth, targetNode, nextNode, curNode);
        if (subMass == 3.402823466e+38f || subMass <= 0.0f)
            return subMass;

        totalMass += subMass;
    }

    return totalMass;
}
