// Server init trigger.
#include "tier0/platform.h"
#include <intrin.h>

namespace TriggerInit
{
struct Allocator
{
    struct Methods { void* pad[5]; void (*Free)(Allocator*, void*); }* methods;
};
static Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};

struct Trigger
{
    struct Methods { void* pad[89]; void (*Refresh)(Trigger*); }* methods;
    byte pad[0x68 - 8];
    const char* model;
    byte pad1[0xde - 0x70];
    short modelIndex;
    byte pad2[0x310 - 0xe0];
    unsigned parent;
    byte pad3[0x328 - 0x314];
    Collision collision;
    byte pad4[0x5b4 - 0x354];
    unsigned spawnFlags;
    byte pad5[0xb90 - 0x5b8];
    bool disabled;
    byte pad6[0xc88 - 0xb91];
    void* data;
    s64 capacity;
    s64 grow;
    int count;
    byte pad7[5];
    bool skipRefresh;
};

struct ModelInfo
{
    struct Methods
    {
        void* pad;
        void* (*Model)(ModelInfo*, int);
        void* pad1[10];
        int (*Type)(ModelInfo*, void*);
        void* pad2[16];
        void* (*BoundsSource)(ModelInfo*, void*);
    }* methods;
};
struct Slot { void* entity; unsigned serial; byte pad[36]; };
extern Slot slots_14241F1A8[];
struct alignas(16) Vector { float x, y, z; };
struct Bounds { Vector mins, maxs; };
extern ModelInfo* models_14D4EC360;
extern void SetModel_140B61AB0(Trigger*, const char*);
extern void SetSolid_140B72690(Collision*, int);
extern void GetBounds_1402EBCD0(void*, Bounds*);
extern void SetBounds_140B73330(Collision*, Vector*, Vector*);
extern void AddEffects_140B59DB0(Trigger*, int);
extern void SetFlags_140B72A90(Collision*, unsigned);
extern void SetMoveType_140CFA4A0(Trigger*, int, int);
struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    void* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[index()];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

static FORCEINLINE void AddFlags(Collision* collision, unsigned flags)
{
    SetFlags_140B72A90(collision, collision->flags | flags);
}

static FORCEINLINE void RemoveFlags(Collision* collision, unsigned flags)
{
    SetFlags_140B72A90(collision, collision->flags & ~flags);
}
}
using namespace TriggerInit;

// @decomp va=0x140e271f0 symbol=InitTrigger_140E271F0 status=cleaned name=InitTrigger subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitTrigger_140E271F0(Trigger* self)
{
    SetModel_140B61AB0(self, self->model ? self->model : "");
    auto model = models_14D4EC360->methods->Model(models_14D4EC360, self->modelIndex);
    if (models_14D4EC360->methods->Type(models_14D4EC360, model) == 1)
    {
        SetSolid_140B72690(&self->collision, 1);
        auto source = models_14D4EC360->methods->BoundsSource(models_14D4EC360, model);
        Bounds bounds;
        GetBounds_1402EBCD0(source, &bounds);
        SetBounds_140B73330(&self->collision, &bounds.mins, &bounds.maxs);
    }
    else
    {
        SetSolid_140B72690(&self->collision, Handle{self->parent}.Get() ? 6 : 1);
    }

    AddEffects_140B59DB0(self, 0x20);
    AddFlags(&self->collision, 4);
    if (self->disabled)
        RemoveFlags(&self->collision, 8);
    else
        AddFlags(&self->collision, 8);
    SetMoveType_140CFA4A0(self, 0, 0);
    self->count = 0;
    _ReadWriteBarrier();
    if (self->grow >= 0)
    {
        if (self->data)
        {
            if (!allocator_14D40B538)
                allocator_14D40B538 = Create_140462930();
            allocator_14D40B538->methods->Free(allocator_14D40B538, self->data);
            self->data = nullptr;
        }
        self->capacity = 0;
    }
    if (static_cast<byte>(self->spawnFlags >> 10) & 1)
        AddFlags(&self->collision, 512);
    if (!self->skipRefresh)
        self->methods->Refresh(self);
}
