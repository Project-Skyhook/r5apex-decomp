#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<class T>
static FORCEINLINE T* ReadPointer(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

struct Node
{
    byte pad[0x2c];
    unsigned flags;
    int hullFlags[5];
};
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;

    FORCEINLINE Node* At(int index) const
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (count == 0)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Builder
{
    byte pad[0x28];
    Network* network;
};
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};
struct Vector { float x, y, z; };
struct TestHull;
struct Navigator
{
    void* methods;
    TestHull* actor;
    byte pad[0x38 - 0x10];
    Network* network;
};
struct TestHull
{
    struct Methods
    {
        void* reserved;
        void (*Destroy)(TestHull*, int);
        void* pad[0x430/8 - 2];
        void (*OnRemove)(TestHull*);
    }* methods;
    byte pad[0x40 - 8];
    byte handle[0x230 - 0x40];
    unsigned flags;
    byte pad234[0x328 - 0x234];
    Collision collision;
    byte pad354[0x15f4 - 0x354];
    int hull;
    byte tail[0x5c28 - 0x15f8];
    Navigator* navigator;
    byte last[0x6650 - 0x5c30];
    bool active;
};
extern "C" TestHull* GetTestHull_140EFEDE0();
extern "C" Network* g_Network_14D4ECF30;
extern "C" int g_Hull_14D4ECF3C;
extern "C" TestHull* g_TestHull_14D4ECF88;
extern "C" int g_Deferred_14D4ECC74;
extern "C" Vector g_Zero_167215060;
extern "C" void AI_UpdateHull_140E97B00(TestHull*, bool);
extern "C" void SetCollisionFlags_140B72A90(Collision*, unsigned);
extern "C" void SetBounds_140B73330(Collision*, const Vector*, const Vector*);
extern "C" void QueueRemove_140E37010(void*);

static FORCEINLINE bool Allowed(Navigator* navigator, int index)
{
    Network* network = navigator->network;
    if (!network)
        return false;
    Node* node = network->At(index);
    int hull = navigator->actor->hull;
    return hull >= 5 || node->hullFlags[hull] != 2;
}
}

// @decomp va=0x140f21710 symbol=UpdateHullNodeFlags_140F21710 status=cleaned name=UpdateHullNodeFlags subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateHullNodeFlags_140F21710(Builder* self)
{
    TestHull* test = GetTestHull_140EFEDE0();
    test->navigator->network = g_Network_14D4ECF30;
    test->hull = g_Hull_14D4ECF3C;
    AI_UpdateHull_140E97B00(test, false);
    for (int i = 0; i < ReadPointer(self->network)->count; ++i)
    {
        bool allowed = Allowed(test->navigator, i);
        Network* network = self->network;
        if (allowed)
            network->At(i)->flags &= ~0x40000000u;
        else
            network->At(i)->flags |= 0x40000000u;
    }
    TestHull* active = g_TestHull_14D4ECF88;
    if (active)
    {
        active->active = false;
        Collision* collision = &active->collision;
        SetCollisionFlags_140B72A90(collision, collision->flags | 4);
        SetBounds_140B73330(&g_TestHull_14D4ECF88->collision, &g_Zero_167215060, &g_Zero_167215060);
        TestHull* hull = g_TestHull_14D4ECF88;
        if (hull && !(ReadPointer(hull)->flags & 1))
        {
            if (g_Deferred_14D4ECC74)
                QueueRemove_140E37010(hull->handle);
            else
            {
                hull->flags |= 1;
                hull->methods->OnRemove(hull);
                hull->methods->Destroy(hull, 1);
            }
        }
        g_TestHull_14D4ECF88 = nullptr;
    }
}
