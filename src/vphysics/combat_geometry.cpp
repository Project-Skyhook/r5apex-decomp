#include "tier0/platform.h"
#include <float.h>
#include <intrin.h>
#include <string.h>

namespace
{
struct Geometry
{
    void** table;
    void* reserved;
    int type, index, group;
    Geometry* next;
    Geometry** previous;
    void* parent;
    int flags;
    float bounds[6];
    void* data;
    void* user;
    int mask;
    void* body;
    float* rotation;
    float* position;
    float* oldPosition;
    float lastPosition[3];
    int state;
    void* links[2];
    int count;
    void* buffer;
    void* transform;
    byte pad[8];
    float transformData[16];
    int handle;
    int ids[2];
    void* extra;
    byte pad2[0x2E60 - 0x128];
    int active;
    byte pad3[0x1C];
    volatile int owner;
};

struct Space { void (**table)(Space*, Geometry*); };

extern "C" void* g_GeometryTable_1414BE238[];
extern "C" void InitColliders_140A809D0();
extern "C" void* g_GeometryTable_14159C5D0[];
extern "C" void InitDispatchTable_140F5B780();

template<void** Table, void (*Init)()>
static FORCEINLINE Geometry* InitGeometry(Geometry* self, Space* parent, int placeable)
{
    self->table = Table;
    self->owner = -1;
    Init();
    self->type = -1;
    self->flags = 0x4B;
    if (placeable)
        self->flags |= 4;
    self->data = nullptr;
    self->user = nullptr;
    self->mask = 0;
    self->body = nullptr;
    if (placeable)
    {
        self->rotation = self->transformData;
        self->position = self->rotation + 12;
        memset(self->position, 0, 4 * sizeof(float));
        float* r = self->rotation;
        r[0] = 1; r[1] = 0; r[2] = 0; r[3] = 0;
        r[4] = 0; r[5] = 1; r[6] = 0; r[7] = 0;
        r[8] = 0; r[9] = 0; r[10] = 1; r[11] = 0;
    }
    else
    {
        self->rotation = nullptr;
        self->position = nullptr;
    }
    self->oldPosition = nullptr;
    self->next = nullptr;
    self->previous = nullptr;
    self->parent = nullptr;
    memset(self->bounds, 0, sizeof(self->bounds));
    _ReadWriteBarrier();
    self->ids[0] = self->ids[1] = -1;
    self->index = -1;
    self->group = 0;
    self->state = 0;
    self->links[0] = nullptr;
    self->links[1] = nullptr;
    self->count = 0;
    self->buffer = nullptr;
    self->transform = nullptr;
    self->extra = nullptr;
    self->handle = -1;
    self->active = 0;
    self->lastPosition[0] = -FLT_MAX;
    self->lastPosition[1] = -FLT_MAX;
    self->lastPosition[2] = -FLT_MAX;
    if (parent)
        parent->table[4](parent, self);
    return self;
}
}

// @decomp va=0x140a81060 size=363 symbol=CombatGeometry_Ctor_140A81060 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Geometry* CombatGeometry_Ctor_140A81060(Geometry* self, Space* parent, int placeable)
{
    return InitGeometry<g_GeometryTable_1414BE238, InitColliders_140A809D0>(self, parent, placeable);
}

// @decomp va=0x140f5be10 size=363 symbol=ServerGeometry_Ctor_140F5BE10 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE Geometry* ServerGeometry_Ctor_140F5BE10(Geometry* self, Space* parent, int placeable)
{
    return InitGeometry<g_GeometryTable_14159C5D0, InitDispatchTable_140F5B780>(self, parent, placeable);
}
