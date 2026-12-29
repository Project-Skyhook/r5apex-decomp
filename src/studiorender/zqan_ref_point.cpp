// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Entry { void* ptr; u32 serial; byte pad[20]; };
struct Vector { float x,y,z; };
struct Matrix { float rows[3][4]; };
struct Event { int id; byte pad[20]; int flags; };
struct Renderable { void** methods; };
struct Entity
{
    byte pad[0x10];
    Renderable renderer;
    byte gap[0x118-0x18];
    unsigned parent;
    byte pad11c[0xa28-0x11c];
    u32 flags;
    byte padA2C[2];
    byte enabled;
    byte padA2F[2];
    bool noEvent;
    byte padA32[0xad4-0xa32];
    Vector origin;
    Vector angles;
    byte padAEC[0x10e0-0xaec];
    void* model;
};
extern "C" Entry g_EntityList_141F33F58[];
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" int LookupSequence_1407C4CB0(Entity*, const char*);
extern "C" void Changed_1407D7E40(Entity*, int);
extern "C" const char* ModelName_1407DBD40(Entity*);
extern "C" void Prepare_1407C31C0(Entity*);
extern "C" void BuildAttachmentTransform_1407C24F0(Entity*, int, Vector*, Vector*, Matrix*);
extern "C" void ExtractAngles_14042ECF0(Matrix*, Vector*);
extern "C" void Normalize_14042E090(Vector*);
extern "C" void Start_1407C2F90(Entity*, int, float);
extern "C" void InitModel_1407CA870(Entity*);
extern "C" int GetAnimationEvent_1407BF7A0(void*, int, Event*, float, float, int);
static FORCEINLINE bool LacksEvent67(void* model, int sequence, Event& event)
{
    int index = 0;
    do
    {
        index = GetAnimationEvent_1407BF7A0(model, sequence, &event, 0.f, 1.f, index);
        if (!index) return true;
        int id = (event.flags & 0x400) ? u16(event.id) : event.id;
        if (id != 67) continue;
        return false;
    } while (index != 0);
    return true;
}
}

// @decomp va=0x1407c22e0 symbol=Anim_PlayWithRefPoint_1407C22E0 status=cleaned name=Anim_PlayWithRefPoint subsys=animation
extern "C" DECOMP_NOINLINE void Anim_PlayWithRefPoint_1407C22E0(Entity* self, const char* name, Vector* origin, Vector* angles, float rate)
{
    unsigned h = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))))->parent;
    if (h != ~0u && g_EntityList_141F33F58[u16(h)].serial == h >> 16 && g_EntityList_141F33F58[u16(h)].ptr)
    {
        Error_1408DDB70("Anim_PlayWithRefPoint cannot be used while parented.\n");
        return;
    }
    int sequence = LookupSequence_1407C4CB0(self, name);
    if (sequence == -1)
    {
        self->enabled = 0;
        Changed_1407D7E40(self, 8);
        Error_1408DDB70("Anim_PlayWithRefPoint: Anim Sequence '%s' not found for model '%s'", name, ModelName_1407DBD40(self));
        return;
    }
    Prepare_1407C31C0(self);
    Vector temp = { angles->x, angles->y, angles->z };
    Vector rotation = temp;
    union { Matrix world; Event event; };
    BuildAttachmentTransform_1407C24F0(self, sequence, origin, &rotation, &world);
    ExtractAngles_14042ECF0(&world, &self->angles);
    Normalize_14042E090(&self->angles);
    _mm_store_ss(&self->origin.x, _mm_load_ss(&world.rows[0][3]));
    self->origin.z = world.rows[2][3];
    _mm_store_ss(&self->origin.y, _mm_load_ss(&world.rows[1][3]));
    self->flags |= 0x408;
    Start_1407C2F90(self, sequence, rate);
    using GetModel = void* (*)(Renderable*);
    if (!self->model && reinterpret_cast<GetModel>(self->renderer.methods[11])(&self->renderer))
        InitModel_1407CA870(self);

    void* model = self->model;
    bool noEvent;
    if (!model)
    {
        _ReadBarrier();
        noEvent = true;
    }
    else
    {
        noEvent = LacksEvent67(model, sequence, event);
    }
    self->noEvent = noEvent;
}
