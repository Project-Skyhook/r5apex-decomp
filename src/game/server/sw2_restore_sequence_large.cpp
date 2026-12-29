// Server restore sequence.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Sequence { void* reserved; void* data; void* extra; };
struct VirtualModel { void* reserved; Sequence* sequences; byte pad[0x10]; int count; };
struct Header { byte pad[0xc0]; int count; };
struct Studio { void* reserved; Header* header; VirtualModel* model; };
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Target { byte pad[0x328]; int id; };
struct Entity
{
    struct Methods
    {
        void* reserved[0x910 / 8];
        void (*Refresh)(Entity*);
    } *methods;
    byte pad[0x58 - 8];
    short index;
    byte gap[0xde - 0x5a];
    short model;
    byte pad2[0x55c - 0xe0];
    int state;
    byte pad3[0xcdc - 0x560];
    int saved;
    byte pad4[0xdd0 - 0xce0];
    Target* target;
    int targetId;
    byte pad5[0xfd8 - 0xddc];
    Studio* studio;
    int sequence;
    int unused;
    int sequenceModel;
};
struct Changes { byte pad[0x40]; volatile short flags[1]; };
struct Globals { byte pad[0x78]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
extern "C" ModelInfo* g_models_14D4EC360;
extern "C" Target* g_targets_14D4EBF50[];
extern "C" void BaseRefresh_140CF9FD0(Entity*);
extern "C" void* GetModel_140B38A40(Entity*);
extern "C" void LockStudio_140B4F170(Entity*);
extern "C" void Invalidate_140B5DFD0(Entity*, int);

static FORCEINLINE bool Valid(Studio* studio, int sequence)
{
    if (!studio || !studio->header || sequence < 0)
        return false;
    VirtualModel* model = studio->model;
    if (!model)
        return sequence < studio->header->count;
    if (sequence >= model->count)
        return false;
    return model->sequences[sequence].data != nullptr;
}

static FORCEINLINE void Assign(Entity* self, int& field, int value)
{
    if (field != value)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
        field = value;
    }
}

static FORCEINLINE int FindTarget(int id)
{
    for (int i = 0; i < 128; ++i)
        if (g_targets_14D4EBF50[i] && g_targets_14D4EBF50[i]->id == id)
            return i;
    return -1;
}
}

// @decomp va=0x140cc5200 symbol=RestoreSequence_140CC5200 status=cleaned name=RestoreSequence subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreSequence_140CC5200(Entity* self)
{
    BaseRefresh_140CF9FD0(self);
    int sequence = self->sequence;
    if (sequence != -1 && GetModel_140B38A40(self))
    {
        if (!self->studio && g_models_14D4EC360->GetModel(self->model))
            LockStudio_140B4F170(self);
        if (!Valid(self->studio, sequence))
        {
            Invalidate_140B5DFD0(self, 32);
            Assign(self, self->sequence, 0);
            Assign(self, self->sequenceModel, self->model);
        }
    }
    self->saved = self->state;
    self->methods->Refresh(self);
    if (self->targetId)
    {
        int index = FindTarget(self->targetId);
        self->target = index < 0 ? nullptr : g_targets_14D4EBF50[index];
    }
}
