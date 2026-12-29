#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CViewRenderBeams::vfunc_2, CViewRenderBeams::vfunc_23, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct Beam
{
    struct Methods
    {
        void* reserved;
        void (*Destroy)(Beam*, unsigned);
    }* methods;
    byte reserved[0x40];
    Beam* next;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Trail
{
    Trail* next;
    byte reserved[0x20];

    static FORCEINLINE void* operator new[](size_t size)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
        return allocator->methods->Alloc(allocator, size);
    }
};

struct ViewRenderBeams
{
    struct Methods
    {
        void* reserved[2];
        void (*Clear)(ViewRenderBeams*);
    }* methods;
    Beam* active;
    Beam* free;
    int count;
    Trail* trails;
    Trail* usedTrails;
    Trail* freeTrails;
    int trailCapacity;
};

extern "C" ViewRenderBeams::Methods g_ViewRenderBeamsMethods_141428870;
struct CommandLine
{
    struct Methods
    {
        void* slots[8];
        int (*GetParmValue)(CommandLine*, const char*, int);
    }* methods;
};

extern "C" bool g_CommandLineReady_167208B0D;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" void SizedDelete_14117FCF0(void*, size_t);

static FORCEINLINE void DeleteBeams(Beam*& head)
{
    Beam* beam = head;
    while (beam)
    {
        Beam* next = beam->next;
        beam->methods->Destroy(beam, 1);
        head = next;
        beam = next;
    }
}

static FORCEINLINE void ReleaseBeams(ViewRenderBeams* beams)
{
    DeleteBeams(beams->active);
    DeleteBeams(beams->free);
    beams->count = 0;
    if (beams->trailCapacity)
    {
        beams->freeTrails = beams->trails;
        beams->usedTrails = nullptr;
        for (int i = 0; i < beams->trailCapacity; ++i)
            beams->trails[i].next = &beams->trails[i + 1];
        beams->trails[beams->trailCapacity - 1].next = nullptr;
    }
}
}

// @decomp va=0x140769fa0 symbol=ViewRenderBeams_Clear_140769FA0 status=cleaned name=CViewRenderBeams::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewRenderBeams_Clear_140769FA0(ViewRenderBeams* beams)
{
    ReleaseBeams(beams);
}

// @decomp va=0x140769df0 symbol=ViewRenderBeams_Destroy_140769DF0 status=cleaned name=CViewRenderBeams::vfunc_23 subsys=client_entities
extern "C" DECOMP_NOINLINE ViewRenderBeams* ViewRenderBeams_Destroy_140769DF0(ViewRenderBeams* beams, unsigned flags)
{
    beams->methods = &g_ViewRenderBeamsMethods_141428870;
    ReleaseBeams(beams);
    if (flags & 1)
        SizedDelete_14117FCF0(beams, 0x40);
    return beams;
}

// @decomp va=0x140769ef0 symbol=ViewRenderBeams_Init_140769EF0 status=cleaned name=CViewRenderBeams::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewRenderBeams_Init_140769EF0(ViewRenderBeams* beams)
{
    CommandLine* commandLine = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        commandLine = nullptr;
    const int requested = commandLine->methods->GetParmValue(commandLine, "-particles", -1);
    int limit;
    if (requested >= 0)
        limit = requested > 512 ? requested : 512;
    else
        limit = 2048;
    beams->trailCapacity = limit;
    beams->trails = new Trail[limit];
    beams->methods->Clear(beams);
}
