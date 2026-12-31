#include "tier0/index_bits.h"
#include "tier0/platform.h"
#include "tier0/wide_bits.h"
#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"
#include "game/server/player_lookup.h"

namespace
{
#pragma pack(push, 4)
struct Position { u64 xy; u32 z; };
#pragma pack(pop)
struct Target { byte pad[8]; unsigned handle; };
struct ParticleSystem
{
    struct Methods
    {
        void* reserved[0xf8 / 8];
        void (*Attach)(ParticleSystem*, Target*, int);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad5a[0x78 - 0x5a];
    const char* classname;
    byte pad80[0xb60 - 0x80];
    Position positions[5];
    unsigned handles[5];
    int states[5];
    bool pending[5];
    byte padbc9[3];
    int attached;
    int firstAttachment;
};
static_assert(offsetof(ParticleSystem, attached) == 0xbcc, "Particle attachment mode offset");
extern "C" const Vector g_ZeroOrigin_167215060;
extern "C" const Vector g_ZeroAngles_167215070;
extern "C" void Entity_SetPosIfChanged_140D02110(u8*, const Vector*);
extern "C" void SetAngles_140D02300(u8*, const Vector*);
extern "C" bool Attach_ValidateParams_140B80380(void*, u32, s32);
extern "C" void DevWarning_8ddb70(const char*, ...);

static FORCEINLINE void MarkChanged(ParticleSystem* self, short flag)
{
    const short index = static_cast<short>(IndexOps::ThroughSimd(static_cast<u16>(self->index)));
    if (index != -1)
        _InterlockedOr16(reinterpret_cast<short*>(ServerPlayers::gpGlobals_14D4EC368->pEdicts + 0x40) + index, flag);
}

extern "C" int Compare_140466D30(const char*, const char*);
}

// @decomp va=0x140b82dd0 symbol=SetParticleControlAttachment_140B82DD0 status=cleaned name=SetParticleControlAttachment subsys=particles
extern "C" DECOMP_NOINLINE void SetParticleControlAttachment_140B82DD0(ParticleSystem* self, int slot, Target* target, int mode, int attachment)
{
    const ptrdiff_t index = slot;
    if (!self || Compare_140466D30(self->classname ? self->classname : "", "info_particle_system"))
    {
        DevWarning_8ddb70("Entity is not a particle system");
        return;
    }
    if (!Attach_ValidateParams_140B80380(target, mode, attachment))
        return;
    if (!slot)
    {
        if (self->attached != mode)
        {
            MarkChanged(self, 0x200);
            self->attached = mode;
        }
        self->methods->Attach(self, target, IndexOps::ThroughSimd(attachment));
        Entity_SetPosIfChanged_140D02110(reinterpret_cast<u8*>(self), &g_ZeroOrigin_167215060);
        SetAngles_140D02300(reinterpret_cast<u8*>(self), &g_ZeroAngles_167215070);
        return;
    }
    // Point zero attaches the system itself. The remaining points use a zero-based array.
    slot = static_cast<int>(static_cast<u32>(slot) - 1);
    if (static_cast<unsigned>(slot) <= 4)
    {
        MarkChanged(self, 0x200);
        const auto positionIndex = WideOps::ThroughSimd(index - 1);
        self->positions[positionIndex].xy = 0;
        self->positions[positionIndex].z = 0;
        MarkChanged(self, 0x200);
        self->handles[index - 1] = target ? target->handle : ~0u;
        MarkChanged(self, 0x200);
        self->states[index - 1] = mode;
        MarkChanged(self, 0x200);
        self->pending[index - 1] = false;
        self = PointerOps::ThroughSimd(self);
        if (!slot)
        {
            if (self->firstAttachment != attachment)
            {
                MarkChanged(self, 0x200);
                self->firstAttachment = attachment;
            }
        }
        else if (attachment > 0)
            DevWarning_8ddb70("Can only set attachments on control points 0 or 1 for server effects (networking optimization)");
    }
    else
        DevWarning_8ddb70("Cannot set control point %d (max %d)", static_cast<int>(WideOps::ThroughSimd(index + 1) - 1), IndexOps::ThroughSimd(6));
}
