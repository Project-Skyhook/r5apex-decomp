// Script mover path setup.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte gap[0x64];
    struct Flags { byte pad[0x40]; short bits[65536]; }* flags;
};
struct Mover;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void UpdateMovement_140C217E0(Mover*, bool);

struct Node
{
    void* methods;
    u32 handle;
    byte pad[0xb20 - 12];
    int count;
    byte gap[0x1030 - 0xb24];
    float distances[];
    FORCEINLINE float Length() const
    {
        if (!count)
            return 0.0f;
        return distances[static_cast<unsigned>(count - 1)];
    }
};
extern "C" Node* Next_140FEA010(Node*);
extern "C" Node* Previous_140FEA100(Node*);
extern "C" void Stop_140C27350(Mover*, bool);
extern "C" void Notify_140C27910(Mover*, Node*);
struct Entry { Node* value; u32 serial; byte pad[36]; };
extern "C" Entry entries_14241F1A8[];
static FORCEINLINE Node* Resolve(const u32& h)
{
    if (h == ~0u)
        return nullptr;
    int i = h == ~0u ? 65535 : int(h & 65535);
    Entry& e = entries_14241F1A8[i];
    return e.serial == (h >> 16) ? e.value : nullptr;
}
struct Mover
{
    struct Methods
    {
        void* slots[0x9c0/8];
        void (*Start)(Mover*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x14dc - 0x5a];
    int mode;
    byte pad3[0x1524 - 0x14e0];
    float start, end, distance;
    u32 node, stop;
    float speed, accel, decel;
    byte pad4[0x158c - 0x1544];
    int rotation;

    FORCEINLINE void Changed()
    {
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_globals_14D4EC368->flags->bits[id], 0x200);
    }

    FORCEINLINE void ClearStop()
    {
        Changed();
        stop = ~0u;
    }
};
}

// @decomp va=0x140c24510 symbol=FollowPath_140C24510 status=cleaned name=CScriptMover::FollowPath subsys=server_and_world
extern "C" DECOMP_NOINLINE void FollowPath_140C24510(Mover* __restrict self, Node* node, float distance, float speed, float accel, float decel)
{
    if (self->mode == 4 || self->mode == 5)
        Stop_140C27350(self, false);
    const u32& h = self->stop;
    if (h != ~0u)
    {
        Entry& entry = entries_14241F1A8[h == ~0u ? 65535 : int(h & 65535)];
        if (entry.serial == (self->stop >> 16) ? entry.value : nullptr)
        {
            if (distance <= 0.0f)
            {
                if (node == (entry.serial == (h >> 16) ? entry.value : nullptr))
                    self->ClearStop();
            }
            else if (distance >= node->Length())
            {
                Node* next = Next_140FEA010(node);
                if (next && next == Resolve(self->stop))
                    self->ClearStop();
            }
        }
    }
    if (speed < 0.0f && distance == 0.0f)
    {
        if (Node* prev = Previous_140FEA100(node))
        {
            node = prev;
            distance = node->Length();
        }
    }
    if (distance <= 0.0f && node == Resolve(self->stop))
        self->ClearStop();
    _WriteBarrier();
    self->Changed();
    self->mode = 4;
    _WriteBarrier();
    self->Changed();
    self->rotation = 3;
    _WriteBarrier();
    self->Changed();
    self->start = g_globals_14D4EC368->time;
    _WriteBarrier();
    self->Changed();
    self->end = -1.0f;
    _WriteBarrier();
    self->Changed();
    self->distance = distance;
    _WriteBarrier();
    self->Changed();
    self->node = node ? node->handle : ~0u;
    _WriteBarrier();
    self->Changed();
    self->speed = speed;
    _WriteBarrier();
    self->Changed();
    self->accel = accel;
    _WriteBarrier();
    self->Changed();
    self->decel = decel;
    UpdateMovement_140C217E0(self, true);
    self->methods->Start(self);
    Notify_140C27910(self, node);
}
