// Origin SDK: constructs a vgui::OriginSDK control and registers its default handlers.
// @decomp-flags /EHsc /GS /fp:precise
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <chrono>

namespace OriginInit
{
    extern void* MakeHead_1410B0FD0(void*);
    extern void* MakeOtherHead_1410B1010(void*);
    extern void* Allocate_1410E8660(size_t);
    extern void InitMutex_141159050(void*, int);
    extern void InitChannel_1410F92D0(void*);
    extern void InitTransport_1410E8830(void*);
    extern void InitGenerator_141100CA0(void*, int);
    extern void DestroyGenerator_141100E70(void*);


    extern void Seed_141101200(void*, u32);
    extern u32 Next_1411011E0(void*);
    extern void Finish_1410E8680();

    struct TreeBase
    {
        void* head = nullptr;
        size_t count = 0;
        ~TreeBase();
    };
    template<void* (*Make)(void*)>
    struct Tree : TreeBase
    {
        Tree() { head = Make(this); }
        ~Tree();
    };

    struct alignas(8) Mutex
    {
        byte storage[0x50];
        Mutex(int type) { InitMutex_141159050(this, type); }
        ~Mutex();
    };

    struct Channel
    {
        byte storage[0xd0];
        Channel() { InitChannel_1410F92D0(this); }
        ~Channel();
    };
    struct Transport
    {
        byte storage[0x140];
        Transport() { InitTransport_1410E8830(this); }
        ~Transport();
    };

    struct QueueBase
    {
        struct Proxy { QueueBase* owner; void* link; };
        Proxy* proxy;
        void* blocks;
        size_t capacity, first, count;
        QueueBase() : proxy(), blocks(), capacity(), first(), count() {}
        ~QueueBase();
    };
    template<int N>
    struct Queue : QueueBase
    {
        Queue()
        {
            proxy = static_cast<Proxy*>(Allocate_1410E8660(sizeof(Proxy)));
            // Distinct zero expressions keep each proxy initialization local to its queue constructor.
            const auto empty = N == 0 ? _mm_setzero_ps() :
                N == 1 ? _mm_castsi128_ps(_mm_setzero_si128()) : _mm_castpd_ps(_mm_setzero_pd());
            _mm_storeu_ps(reinterpret_cast<float*>(proxy), empty);
            proxy->owner = this;
        }
        ~Queue();
    };
    struct Text
    {
        char local[16];
        size_t size, capacity;
        Text() : size(0), capacity(15) { local[0] = 0; }
        ~Text();
    };
    struct Generator
    {
        byte storage[0x130];
        Generator() { InitGenerator_141100CA0(this, 0); }
        ~Generator() { DestroyGenerator_141100E70(this); }
    };
    struct SDK
    {
        int state = 0;
        Tree<MakeHead_1410B0FD0> handles;
        Tree<MakeOtherHead_1410B1010> callbacks;
        void* thread = nullptr;
        u32 flags = 0;
        u32 reserved;
        bool active = false;
        Mutex first{0x102}, second{2};
        Channel channel;
        Transport transport;
        Queue<0> pending;
        Queue<1> ready;
        Queue<2> events;
        u32 x = 0, y = 0, z = 0, carry = 0;
        u64 sequence = 0x30c5;
        byte data[0xe8];
        u32 status = 0;
        u16 port = 0xc90;
        Text name, title;
        void *p0 = nullptr, *p1 = nullptr, *p2 = nullptr, *p3 = nullptr, *p4 = nullptr;
        SDK();
    };

    // @decomp va=0x1410a6cd0 symbol=??0SDK@OriginInit@@QEAA@XZ status=cleaned name=OriginSDK::OriginSDK subsys=squirrel_vm
    SDK::SDK()
    {
        memset(data, 0, sizeof(data));
        Generator rng;
        auto nanos = std::chrono::steady_clock::now().time_since_epoch().count();
        Seed_141101200(&rng, nanos & 0x7fff);
        x = Next_1411011E0(&rng);
        do { y = Next_1411011E0(&rng); } while (!y);
        z = Next_1411011E0(&rng);
        carry = Next_1411011E0(&rng) % 0x29a65eac + 1;
        Finish_1410E8680();
    }
}
