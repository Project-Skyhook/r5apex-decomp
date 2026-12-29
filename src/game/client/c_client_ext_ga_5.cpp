// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CreateGib.
// ---------------------------------------------------------------------------

namespace ClientGibs
{
struct Vector { float x,y,z; };
struct Variable { byte pad[0x6c]; int value; };
struct ConVarRef
{
    ConVarRef(const char*);
    struct Slot
    {
        void *access;
        Variable *var;
    } slots[2];
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void *Alloc(u64) = 0;
};
struct Gib;
struct GibList
{
    int count;
    Gib *entries[1024];

    void Add(Gib *gib)
    {
        for (int i = 0; i < count; i++)
            if (!entries[i])
            {
                entries[i] = gib;
                return;
            }
        if (count < 1024)
        {
            entries[count] = gib;
            ++count;
        }
    }
};

extern "C"
{
    extern GibList g_Gibs_16434DCE0;
    extern int g_Slot_14D4DCF8C, g_Creating_14D4138EC;
    extern Allocator *g_Allocator_14D40B538;
    Allocator *CreateGlobalMemAlloc_140462930();
    void *memset(void*, int, u64);
    void ConstructAnimating_1405EB5A0(Gib*);
    extern byte vt_1413CF218[], vt_1413CDBE8[], vt_1413E4A68[], vt_1413D5FC0[], vt_1413D7128[];
    bool Spawn_14063C6D0(Gib*,const char*,const Vector&,const Vector&,const Vector&,const Vector&,float);
}
struct Gib
{
    void *vt, *handle, *render, *network, *think, *anim;
    byte pad[0x1300-48];

    static void *operator new(u64 size) noexcept
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
        void *ptr = g_Allocator_14D40B538->Alloc(size);
        memset(ptr,0,size);
        return ptr;
    }
    Gib()
    {
        ConstructAnimating_1405EB5A0(this);
        vt = vt_1413CF218;
        render = vt_1413CDBE8;
        network = vt_1413E4A68;
        think = vt_1413D5FC0;
        anim = vt_1413D7128;
        g_Gibs_16434DCE0.Add(this);
    }
};

// @decomp va=0x14063c0f0 symbol=CreateGib_14063C0F0 status=cleaned name=CreateGib subsys=client_entities
extern "C" Gib *CreateGib_14063C0F0(const char *model, const Vector &origin, const Vector &angles,
                                    const Vector &velocity, const Vector &angularVelocity, float lifetime)
{
    static ConVarRef cl_gib_allow("cl_gib_allow");
    if (!cl_gib_allow.slots[g_Slot_14D4DCF8C].var->value)
        return nullptr;

    ++g_Creating_14D4138EC;
    Gib *gib = new Gib;
    --g_Creating_14D4138EC;
    if (!gib)
        return nullptr;
    if (!Spawn_14063C6D0(gib, model, origin, angles, velocity, angularVelocity, lifetime))
        return nullptr;
    return gib;
}
}
