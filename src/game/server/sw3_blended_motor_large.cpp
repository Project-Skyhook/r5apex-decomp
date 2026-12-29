// Server create blended motor.
#include <string.h>
// @decomp-flags /volatile:iso
#include <intrin.h>
#include "tier0/platform.h"

namespace ServerMotor
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};

extern Allocator* g_pMemAlloc; // 0x14d40b538
extern "C" Allocator* CreateGlobalMemAlloc(); // 0x140462930
extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* storage = g_pMemAlloc->Allocate(size);
    FactoryMemset_14119FFD0(storage, 0, size);
    return storage;
}

}

using namespace ServerMotor;


#pragma pack(push, 4)
struct List
{
    void* memory;
    s64 capacity;
    s64 growth;
    int count;
    int padding;
};
struct Sequence
{
    int indices[4];
    int count;
};
struct Motor
{
    void* methods;
    void* owner;
    void* secondary;
    byte pad[0x100 - 0x18];
    List first, second;
    bool active;
    byte reserved[3];
    Sequence current, next;
    byte gap[0x17c - 0x16c];
    float speed, scale;
    int pad2;
    u64 state[3];
    int extra;
    u64 data[2];
    int flags;
};
#pragma pack(pop)
static_assert(sizeof(Motor) == 0x1b8, "Motor size");
extern "C" void Init_140F03430(Motor*, void*);
extern "C" byte g_Methods_1415290E8[];
extern "C" byte g_Secondary_141520E78[];

// @decomp va=0x140d53f90 symbol=CreateBlendedMotor status=cleaned name=CreateBlendedMotor subsys=server_and_world
extern "C" Motor* CreateBlendedMotor(void* owner)
{
    Motor* motor = static_cast<Motor*>(Allocate(sizeof(Motor)));
    if (motor)
    {
        Init_140F03430(motor, owner);
        volatile Motor* m = motor;
        m->methods = g_Methods_1415290E8;
        m->secondary = g_Secondary_141520E78;
        m->first.memory = nullptr;
        m->first.capacity = 0;
        m->first.growth = 0;
        m->first.count = 0;
        m->second.memory = nullptr;
        m->second.capacity = 0;
        m->second.growth = 0;
        m->second.count = 0;
        m->current.count = 0;
        m->active = false;
        m->next.count = 0;
        memset(motor->current.indices, -1, sizeof(motor->current.indices));
        memset(motor->next.indices, -1, sizeof(motor->next.indices));
        m->speed = 1.0f;
        *reinterpret_cast<volatile u64*>(&m->scale) = 0x3f800000;
        m->state[0] = 0;
        m->state[1] = 0;
        m->state[2] = 0;
        m->data[0] = 0;
        m->data[1] = 0;
        m->flags = 0;
        return motor;
    }
    return nullptr;
}
