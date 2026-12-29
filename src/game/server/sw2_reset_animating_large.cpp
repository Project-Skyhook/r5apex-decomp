// Server reset animating.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ResetAnimation
{
struct Globals { byte pad[0x78]; short* flags; };
extern Globals* globals;
struct Header { byte pad[0x16c]; float fadeDistance; };
struct Studio { void* data; Header* hdr; };
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* Model(int) = 0;
};
extern ModelInfo* models;
struct Cache { byte data[0x15a0]; ~Cache(); };
struct Animating
{
    void** methods;
    byte pad[0x58 - 8];
    short index;
    byte gap[0xde - 0x5a];
    short modelIndex;
    byte gap2[0x5bc - 0xe0];
    float fadeOverride;
    float scale;
    float fadeDistance;
    byte gap3[0xb2c - 0x5c8];
    int skin;
    short skinMod;
    int body;
    int camoIndex;
    byte gap4[0xb60 - 0xb3c];
    byte animation[0xce8 - 0xb60];
    Cache* cache;
    byte gap5[0xdb0 - 0xcf0];
    void* boneData;
    byte gap6[0xf2c - 0xdb8];
    int attachments[3];
    byte gap7[0xfd8 - 0xf38];
    Studio* studio;

    template<typename T>
    FORCEINLINE void Set(T& field, T value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(globals->flags + index + 32, 0x200);
            field = value;
        }
    }
};
extern void Release_1401D2240(void*);
extern void LoadStudio_140B4F170(Animating*);
extern void Reset_140C2F740(void*);
extern void QueueAnimating_140CCCCA0(Animating*);

// @decomp va=0x140cc9790 symbol=ResetAnimating_140CC9790 status=cleaned name=ResetAnimating subsys=server_and_world
extern "C" void ResetAnimating_140CC9790(Animating* self)
{
    Release_1401D2240(self->boneData);
    self->attachments[0] = -1;
    self->attachments[1] = -1;
    self->boneData = nullptr;
    self->attachments[2] = -1;
    self->Set(self->body, 0);
    self->Set(self->skin, 0);
    self->Set(self->skinMod, short(0));
    self->Set(self->camoIndex, -1);
    reinterpret_cast<void (*)(Animating*)>(self->methods[0x910/8])(self);
    if (!self->studio && models->Model(self->modelIndex))
        LoadStudio_140B4F170(self);
    Studio* studio = self->studio;
    if (studio && studio->hdr)
    {
        if (self->cache)
        {
            delete self->cache;
            self->cache = nullptr;
        }
        if (self->fadeOverride <= 0)
            self->Set(self->fadeDistance, studio->hdr->fadeDistance);
    }
    Reset_140C2F740(self->animation);
    QueueAnimating_140CCCCA0(self);
}
}
