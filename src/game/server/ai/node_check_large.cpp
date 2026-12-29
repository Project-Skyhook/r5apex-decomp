// Server AI navigation node validation check.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace AIWatch
{
struct Vector { float x,y,z; };
struct Node;
extern Node fallback_1427C0300;
struct Graph
{
    byte pad[0x1068];
    int count;
    Node** nodes;
    Node* get(int index)
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (!count)
            return &fallback_1427C0300;
        return nodes[0];
    }
};
struct Navigator { byte pad[0x38]; Graph* graph; };
struct NPC
{
    byte pad[0x15f4];
    int hull;
    byte pad2[0x5a34 - 0x15f8];
    unsigned conditions[2];
    byte pad3[0x5c28 - 0x5a3c];
    Navigator* navigator;
    byte pad4[0x5dec - 0x5c30];
    float time;
    int node;
};
struct Globals { byte pad[0x10]; float time; };
extern Globals* globals_14D4EC368;
extern Vector* Position_140F29860(Node*, Vector*, int);
extern bool Check_140CB5D20(NPC*, const Vector*);
extern bool Check_140CB5DE0(NPC*, const Vector*);
}
using namespace AIWatch;

// @decomp va=0x140ef3d40 symbol=AI_CheckNode_140EF3D40 status=cleaned name=AI_CheckNode subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AI_CheckNode_140EF3D40(NPC* self)
{
    int index = self->node;
    if (index == -1 || (byte(self->conditions[1] >> 10) & 1) ||
        (byte(self->conditions[0] >> 8) & 1) || self->time > 0.0f)
        return 0;
    Node* node = self->navigator->graph->get(index);
    bool check;
    if (byte(self->conditions[0] >> 6) & 1)
    {
        Vector position;
        check = !Check_140CB5D20(self, Position_140F29860(node, &position, self->hull));
    }
    else
    {
        Vector position;
        check = !Check_140CB5DE0(self, Position_140F29860(node, &position, self->hull));
    }
    if (check)
        return 39;
    self->time = globals_14D4EC368->time;
    return 0;
}
