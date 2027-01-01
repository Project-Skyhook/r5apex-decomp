#include "tier0/wide_bits.h"
#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Surface
{
    byte pad[0x4c];
    bool force;
};

struct Animation
{
    struct Methods
    {
        void* slots[5];
        void (*Update)(Animation*);
    }* methods;
};

struct Client
{
    struct Methods
    {
        void* slots[106];
        void (*Think)(Client*);
        void* more[32];
        void (*Layout)(Client*);
    }* methods;
    byte pad[0x38];
    Animation* animation;
    byte reserved[0x50];
    unsigned flags;
    FORCEINLINE bool Has(int bit) const
    {
        return ((flags >> bit) & 1) != 0;
    }
};

struct Panel
{
    struct Methods
    {
        void* slots[36];
        void (*Solve)(Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
    u32 frame;
    byte reserved[0x4c];
    Panel* parent;
    byte pad2[16];
    Panel* next;
    Panel* child;
};

extern "C" u32 g_Frame_1696CCD58;
extern "C" bool g_Enabled_14171C19B;
extern "C" void Prepare_1405464F0(Panel*);
extern "C" void Scheme_1404C9A80(Client*);

static DECOMP_NOINLINE void TraversePanels_140546560(Panel*, Panel**, size_t&, Panel**, size_t&, size_t, u32);

static FORCEINLINE void Visit(Panel* p, Panel** pre, size_t& n, Panel** post, size_t& m, size_t capacity, u32 frame)
{
    if (p->frame == frame)
        return;
    p->frame = frame;
    if (p->parent)
        TraversePanels_140546560(p->parent, pre, n, post, m, capacity, frame);
    if (n >= capacity)
        return;
    pre[n] = p;
    _ReadBarrier();
    const size_t next = WideOps::ThroughCarry(n + 1);
    _ReadBarrier();
    auto child = p->child;
    n = next;
    for (; child; child = child->next)
        TraversePanels_140546560(child, pre, n, post, m, capacity, frame);
    // Every post-order entry already has a slot in the bounded pre-order list.
    post[m++] = p;
}

static DECOMP_NOINLINE void TraversePanels_140546560(Panel* p, Panel** pre, size_t& n, Panel** post, size_t& m, size_t capacity, u32 frame)
{
    Visit(p, pre, n, post, m, capacity, frame);
}
}

// @decomp va=0x140546650 symbol=PreparePanels_140546650 status=cleaned name=CMatSystemSurface::vfunc_112 subsys=physics
extern "C" DECOMP_NOINLINE void PreparePanels_140546650(Surface* surface, Panel* panel, bool force)
{
    if (surface->force)
        force = true;
    if (force)
        Prepare_1405464F0(panel);
    bool enabled = g_Enabled_14171C19B;
    g_Enabled_14171C19B = false;
    Panel* pre[750], *post[750];
    size_t n = 0, m = 0;
    Visit(panel, pre, n, post, m, 750, ++g_Frame_1696CCD58);
    if (!force)
    {
        for (size_t i = 0; i < m; ++i)
        {
            Client* client = post[i]->client;
            if (client->Has(9))
                Scheme_1404C9A80(client);
            else if (client->Has(8))
                Scheme_1404C9A80(client);
        }
    }
    for (size_t i = 0; i < n; ++i)
    {
        Client* client = pre[i]->client;
        if (client->animation)
            client->animation->methods->Update(client->animation);
        if (client->Has(7))
        {
            client->flags &= ~128u;
            client->flags |= 2048;
            auto* const receiver = PointerOps::ThroughCarry(client);
            receiver->methods->Layout(receiver);
            client->flags &= ~2048u;
        }
        client->methods->Think(client);
    }
    for (size_t i = 0; i < n; ++i)
        pre[i]->methods->Solve(pre[i]);
    g_Enabled_14171C19B = enabled;
}
