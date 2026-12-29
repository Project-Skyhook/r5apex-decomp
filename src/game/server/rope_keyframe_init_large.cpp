// @decomp-flags /fp:precise
// Server CRopeKeyframe entity constructor and networked state initialization.
#include <intrin.h>
#include <string.h>

namespace
{
struct ChangeList
{
    char pad[64];
    short flags[1];
};
struct Rope
{
    void (**table)(Rope*, int*);
    char pad8[0x50];
    short index;
    char pad5a[0xe8 - 0x5a];
    int transmit;
    char padec[0x234 - 0xec];
    int eflags;
    char pad238[0x320 - 0x238];
    int group;
    char pad324[0x4a0 - 0x324];
    int effects;
    unsigned char damage;
    char pad4a5[0xb10 - 0x4a5];
    int ropeFlags;
    char padb14[12];
    int slack;
    float width, textureScale;
    int segments;
    char padb30[16];
    int material, subdiv, iterations;
    int unused;
    int length, locked;
    float damping;
    int constraints;
    int padb60;
    float value;
    bool fromMap;
    float scroll, strength;
    bool enabled;
    float tension;
    char padb7c[12];
    char nodes[0xc0];
    int counts[4];
    char padc58[24];
    float scale;
    short padc74;
    bool active;
    char padc77[25];
    int handles[3];
    short startAttachment, endAttachment;
    float startTime, endTime, startOffset, endOffset, alpha;
};
}

extern "C" ChangeList** g_ChangeLists_14D4EC368;
extern "C" void (*g_RopeTable_14153EFB8[])(Rope*, int*);
extern "C" void InitBase_140CE3770(Rope*, int);
extern "C" void UpdateTransmit_140D649B0(Rope*);

template<class T>
static __forceinline const T& Set(Rope* self, T& field, const T& value)
{
    if (field != value)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_ChangeLists_14D4EC368[15]->flags[self->index], 0x200);
        field = value;
    }
    return field;
}

// @decomp va=0x140e03030 symbol=InitRope_140E03030 status=cleaned name=InitRope subsys=server_and_world
extern "C" Rope* InitRope_140E03030(Rope* self)
{
    InitBase_140CE3770(self, 0);
    self->table = g_RopeTable_14153EFB8;
    self->width = self->textureScale = 0;
    self->damping = 0;
    self->value = 0;
    self->scroll = self->strength = 0;
    self->tension = 0;
    self->scale = 0;
    self->handles[0] = self->handles[1] = -1;
    self->handles[2] = -1;
    self->startTime = self->endTime = 0;
    self->startOffset = self->endOffset = 0;
    self->alpha = 0;

    Set(self, self->damage, (unsigned char)2);
    int flags = self->eflags | 0x800;
    if (self->eflags != flags)
    {
        self->table[223](self, &self->eflags);
        self->eflags = flags;
    }
    Set(self, self->startAttachment, Set(self, self->endAttachment, (short)0));
    Set(self, self->slack, 0);
    Set(self, self->width, 2.0f);
    Set(self, self->textureScale, 4.0f);
    Set(self, self->segments, 5);
    Set(self, self->length, 20);
    Set(self, self->locked, 3);
    Set(self, self->damping, 0.55f);
    Set(self, self->constraints, 3);
    Set(self, self->scroll, 0.0f);
    Set(self, self->ropeFlags, 72);
    Set(self, self->material, -1);
    Set(self, self->subdiv, 6);
    Set(self, self->iterations, 4);
    self->fromMap = true;
    Set(self, self->strength, 350.0f);
    Set(self, self->enabled, false);
    Set(self, self->tension, 50.0f);

    memset(self->nodes, 0, sizeof(self->nodes));
    self->counts[0] = self->counts[1] = 0;
    self->counts[2] = self->counts[3] = 0;
    Set(self, self->scale, 1.0f);
    Set(self, self->startTime, Set(self, self->endTime, -1.0f));
    Set(self, self->startOffset, Set(self, self->endOffset, 0.0f));
    Set(self, self->alpha, 1.0f);
    self->active = false;
    self->group = 1;
    _ReadWriteBarrier();
    Set(self, self->effects, self->effects | 1);
    if (self->transmit != 2)
    {
        self->transmit = 2;
        UpdateTransmit_140D649B0(self);
    }
    return self;
}
