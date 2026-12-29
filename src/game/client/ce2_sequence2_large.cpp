// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_Player::vfunc_74 (ResetPlayerSequence).
// ---------------------------------------------------------------------------

namespace PlayerSequence
{
struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct Header { byte pad[0xc0]; int sequences; };
struct VirtualSequence { void *data,*sequence,*group; };
struct VirtualModel
{
    void *vt;
    VirtualSequence *entries;
    byte pad[16];
    int count;
};
struct Studio
{
    void *vt;
    Header *header;
    VirtualModel *model;
    bool Valid(int i) const
    {
        if (i < 0)
            return false;
        if (!model)
            return i < header->sequences;
        if (i >= model->count)
            return false;
        return model->entries[i].sequence != nullptr;
    }
};
struct SequenceData { byte pad[0x1c]; int sequence; };
struct ModelData { byte pad[0x80]; SequenceData *data; };
struct Player
{
    byte pad[16];
    Renderable render;
    byte pad2[0xc4-24];
    float cycle;
    byte pad3[0xe0-0xc8];
    ModelData *state;
    byte pad4[0x520-0xe8];
    bool reset;
    byte pad5[0x7fc-0x521];
    bool dormant;
    byte pad6[0xa2e-0x7fd];
    bool skip;
    byte pad7[0xf18-0xa2f];
    float start,previous;
    byte pad8[0x10e0-0xf20];
    Studio *studio;
    FORCEINLINE Studio *GetStudio();
};
struct Globals { byte pad[16]; float time; };
extern "C"
{
    extern Globals *gpGlobals_14171F448;
    void BaseReset_1405EC360(Player*);
    void ResetLayer_1407C0BE0(Player*,int);
    void ResetSlot_1407C1360(Player*,int);
    void UpdateStudio_1407CA870(Player*);
    int SelectSequence_1405FA240(Player*,int);
    void SetSequence_1407C9A70(Player*,int);
    Studio *GetStudio_1405A7500(Player*);
    void Changed_1407D7E40(Player*,int);
}
FORCEINLINE Studio *Player::GetStudio()
{
    if (!studio && render.vt->GetModel(&render))
        UpdateStudio_1407CA870(this);
    return studio;
}

// @decomp va=0x140680ac0 symbol=ResetPlayerSequence_140680AC0 status=cleaned name=C_Player::vfunc_74 subsys=client_entities
extern "C" void ResetPlayerSequence_140680AC0(Player *self)
{
    BaseReset_1405EC360(self);
    if (self->dormant || self->reset)
        for (int i = 0; i < 9; ++i)
            ResetLayer_1407C0BE0(self,i);
    for (int i = 0; i < 4; ++i)
        ResetSlot_1407C1360(self,i);

    if (self->GetStudio())
    {
        int sequence = SelectSequence_1405FA240(self,2);
        SetSequence_1407C9A70(self,sequence < 0 ? 0 : sequence);
    }
    int index = self->state->data->sequence;
    if (self->skip || self->dormant || !GetStudio_1405A7500(self))
        return;
    Studio *studio = self->GetStudio();
    if (!studio || !studio->Valid(index))
        return;
    SetSequence_1407C9A70(self,index);
    if (self->cycle != 0.0f)
    {
        self->cycle = 0.0f;
        Changed_1407D7E40(self,8);
    }
    self->start = gpGlobals_14171F448->time;
    self->previous = self->cycle;
}
}
