// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<class T>
static FORCEINLINE T* ReadPointer(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

struct Vector { float x, y, z; };
struct Node;
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;

    FORCEINLINE Node* At(int index)
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (!count) return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Entity
{
    struct Methods
    {
        void* slots[0x4a8/8];
        void (*GetPoint)(Entity*, Vector*);
        void* reserved[(0xb48 - 0x4b0)/8];
        float (*GetRadius)(Entity*);
    }* methods;
    byte pad8[0x230 - 8];
    unsigned flags;
    byte pad234[0x450 - 0x234];
    Vector origin;
    byte pad45c[0x15f4 - 0x45c];
    int hull;
};
struct Navigator
{
    void* methods;
    Entity* owner;
    byte pad[8];
    int mode;
    byte gap[0x38 - 0x1c];
    Network* network;
};
struct Query { void* methods; Entity* owner; };
struct Context { byte pad[0x30]; void* target; };
struct Squad
{
    byte pad[0x10];
    unsigned members[16];
    s64 count;
};
struct NPC
{
    struct Methods
    {
        void* slots[0xb48/8];
        float (*GetRadius)(NPC*);
        void* reserved[(0xe30 - 0xb50)/8];
        bool (*CheckPoint)(NPC*, const Vector*, int);
    }* methods;
    byte pad8[0x56c - 8];
    Vector offset;
    byte pad578[0x5c28 - 0x578];
    Navigator* navigator;
    void* reserved;
    Context* context;
    byte gap[0x5dd0 - 0x5c40];
    Squad* squad;
    byte pad5dd8[0x5e08 - 0x5dd8];
    Query* query;
};
struct Entry { NPC* entity; int serial; byte pad[36]; };
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Vector g_Invalid_141F06DE0;
extern "C" bool CheckLine_140EBA610(NPC*, Vector*, Vector*);
static FORCEINLINE NPC* Leader(Squad* squad)
{
    if (squad->count <= 0)
        return nullptr;
    unsigned handle = squad->members[0];
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Entities_14241F1A8[u16(handle)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
extern "C" void Filter_140CA8820();
extern "C" bool Search_140CAA6F0(Query*, void(*)(), Vector*, float, float, int, Vector*);
extern "C" int SearchPoint_140CA9370(Query*, Vector*, Vector*, float, float, Vector*);
extern "C" int SearchNode_140CA8950(Query*, Vector*, Vector*, Vector*, float, float);
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" void GetNodePosition_140F29860(Node*, Vector*, int);
}

// @decomp va=0x140ec8590 symbol=FindSquadPoint_140EC8590 status=cleaned name=FindSquadPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FindSquadPoint_140EC8590(NPC* self, Vector* start, Entity* target, Vector* goal, float limit, Vector* result, int* node)
{
    struct Scratch { Vector candidate; float pad0; Vector point; float pad1; Vector offset; float pad2; } scratch;
    scratch.candidate.x = g_Invalid_141F06DE0.x;
    scratch.candidate.y = g_Invalid_141F06DE0.y;
    scratch.candidate.z = g_Invalid_141F06DE0.z;
    Query* query = self->query;
    Vector* origin = &target->origin;
    if (u8(target->flags >> 11) & 1)
        CalcAbsPosition_140D00790(target);
    target->methods->GetPoint(target, &scratch.point);
    if (!self->squad || Leader(self->squad) == self)
    {
        scratch.offset.x = self->offset.x + goal->x;
        scratch.offset.y = self->offset.y + goal->y;
        scratch.offset.z = self->offset.z + goal->z;
        if (CheckLine_140EBA610(self, &scratch.point, &scratch.offset) && self->methods->CheckPoint(self, goal, 0))
        {
            scratch.candidate.x = goal->x;
            scratch.candidate.y = goal->y;
            scratch.candidate.z = goal->z;
        }
    }
    float spacing = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(50.f), _mm_set_ss(self->methods->GetRadius(self) * 0.5f)));
    int count = int(limit / spacing);
    if (!Search_140CAA6F0(query, Filter_140CA8820, &scratch.point, 0.f, limit, count > 1 ? count : 1, &scratch.candidate))
    {
        if (self->context->target && ((1u << self->navigator->mode) & 0xe1))
        {
            bool found = SearchPoint_140CA9370(self->query, start, &scratch.point, 0.f, limit, result) != 0;
            *node = -1;
            return found;
        }
        int index = SearchNode_140CA8950(self->query, start, origin, &scratch.point, 0.f, limit);
        *node = index;
        if (index != -1)
        {
            Navigator* nav = ReadPointer(self->navigator);
            int hull = ReadPointer(nav)->owner->hull;
            GetNodePosition_140F29860(nav->network->At(index), &scratch.offset, hull);
            scratch.candidate.x = scratch.offset.x;
            scratch.candidate.y = scratch.offset.y;
            scratch.candidate.z = scratch.offset.z;
        }
    }
    if (g_Invalid_141F06DE0.x == scratch.candidate.x && g_Invalid_141F06DE0.y == scratch.candidate.y && g_Invalid_141F06DE0.z == scratch.candidate.z)
        return false;
    result->x = scratch.candidate.x;
    result->y = scratch.candidate.y;
    result->z = scratch.candidate.z;
    return true;
}
