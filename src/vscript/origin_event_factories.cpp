// @decomp-flags /EHa /fp:precise
// Origin SDK event factory constructors with mutex and ref-counted base initialization
#include "tier0/platform.h"

#include <intrin.h>

namespace OriginEvents
{
extern void* OriginAlloc_1410E8660(size_t);
extern void Release_1410A7F00(void*) noexcept;
extern void BaseDestroy_1410BC220(void*) noexcept;
extern void InterfaceDestroy_1410A7D30(void*) noexcept;
extern void InitMutex_141159050(void*, int);
extern void DestroyMutex_1401EFB70(void*) noexcept;
extern void* Clear_14119FFD0(void*, int, size_t) noexcept;

extern const char vtable_1412ADF20[], vtable_1412ADF98[], vtable_1412ADFF8[], vtable_1412AE070[];
extern const char vtable_1412AE0D0[], vtable_1412AE148[], vtable_1412AE1A8[], vtable_1412AE220[];
extern const char vtable_1412AE280[], vtable_1412AE2F8[], vtable_1412AE358[], vtable_1412AE3D0[];
extern const char vtable_1412AE430[], vtable_1412AE4A8[], vtable_1412AE508[], vtable_1412AE580[];
extern const char vtable_1412AE5E0[], vtable_1412AE658[], vtable_1412AE6B8[], vtable_1412AE730[];
extern const char vtable_1412AE790[], vtable_1412AE808[], vtable_1412AE868[], vtable_1412AE8E0[];
extern const char vtable_1412AE940[], vtable_1412AE9B8[], vtable_1412AEA18[], vtable_1412AEA90[];
extern const char vtable_1412AEAF0[], vtable_1412AEB68[], vtable_1412AEBC8[], vtable_1412AEC40[];
extern const char vtable_1412AECA0[], vtable_1412AED18[], vtable_1412AED78[], vtable_1412AEDF0[];
extern const char vtable_1412AEE50[], vtable_1412AEEC8[], vtable_1412AEF28[], vtable_1412AEFA0[];
extern const char vtable_1412AF000[], vtable_1412AF078[], vtable_1412AF0D8[], vtable_1412AF150[];
extern const char vtable_1412AF1B0[], vtable_1412AF228[], vtable_1412AF288[], vtable_1412AF300[];
extern const char vtable_1412AF360[], vtable_1412AF3D8[], vtable_1412AF438[], vtable_1412AF4B0[];

struct Base
{
    const char* table;
    int eventId;
    void* fields[5];
    FORCEINLINE Base(void* memory, size_t size, int id)
    {
        Clear_14119FFD0(memory, 0, size);
        eventId = id;
        fields[0] = nullptr;
        fields[1] = nullptr;
        fields[2] = nullptr;
        fields[3] = nullptr;
        fields[4] = nullptr;
    }
    ~Base() { BaseDestroy_1410BC220(this); }
};

struct Interface
{
    const char* table;
    int state;
    FORCEINLINE Interface() { state = 0; }
    ~Interface() { InterfaceDestroy_1410A7D30(this); }
};

struct Mutex
{
    byte storage[80];
    FORCEINLINE Mutex()
    {
        InitMutex_141159050(this, 0x102);
    }
    ~Mutex() { DestroyMutex_1401EFB70(this); }
};

struct Proxy { void* owner; void* head; };

struct QueueData
{
    Proxy* proxy;
    void** blocks;
    size_t capacity, first, count;
    ~QueueData() { proxy = nullptr; }
};

struct Queue : QueueData
{
    FORCEINLINE Queue()
    {
        proxy = nullptr;
        blocks = nullptr;
        capacity = 0;
        first = 0;
        count = 0;
        // Start the proxy allocation size from the same zero used for the queue.
        u32 bytes;
        _addcarry_u32(0, 0, 0, &bytes);
        bytes += static_cast<u32>(sizeof(Proxy));
        proxy = static_cast<Proxy*>(OriginAlloc_1410E8660(bytes));
        _mm_storeu_ps(reinterpret_cast<float*>(proxy), _mm_setzero_ps());
        proxy->owner = this;
    }
};

struct OriginHeader
{
    Base base;
    Interface iface;
    void* owner;
    void* next;
    FORCEINLINE OriginHeader(void* memory, size_t size, int id, void* context, const char* baseTable, const char* interfaceTable)
        : base(memory, size, id), iface{}
    {
        base.table = baseTable;
        iface.table = interfaceTable;
        owner = context;
        next = nullptr;
    }
};

struct Event : OriginHeader
{
    Mutex mutex;
    Queue queue;
    size_t rest[7];

    static void* operator new(size_t size) noexcept
    {
        return OriginAlloc_1410E8660(size);
    }
    static void operator delete(void* p) noexcept { Release_1410A7F00(p); }

    FORCEINLINE Event(int id, void* context, const char* baseTable, const char* interfaceTable,
          const char* eventTable, const char* dispatchTable)
        : OriginHeader(this, sizeof(Event), id, context, baseTable, interfaceTable)
    {
        rest[0] = 0;
        rest[1] = 0;
        rest[2] = 0;
        rest[3] = 0;
        rest[4] = 0;
        rest[5] = 0;
        rest[6] = 0;
        base.table = eventTable;
        iface.table = dispatchTable;
    }
};

static_assert(sizeof(Event) == 264, "Origin event layout");
}

using namespace OriginEvents;

// @decomp va=0x1410b2790 symbol=CreateOriginEvent_1410B2790 status=cleaned name=CreateOriginEvent_1410B2790 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B2790(void* request, void* owner, Event** output)
{
    Event* event = new Event(16, owner, vtable_1412ADF20, vtable_1412ADF98, vtable_1412ADFF8, vtable_1412AE070);
    output[16] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b28e0 symbol=CreateOriginEvent_1410B28E0 status=cleaned name=CreateOriginEvent_1410B28E0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B28E0(void* request, void* owner, Event** output)
{
    Event* event = new Event(17, owner, vtable_1412AE0D0, vtable_1412AE148, vtable_1412AE1A8, vtable_1412AE220);
    output[17] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b2a30 symbol=CreateOriginEvent_1410B2A30 status=cleaned name=CreateOriginEvent_1410B2A30 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B2A30(void* request, void* owner, Event** output)
{
    Event* event = new Event(18, owner, vtable_1412AE280, vtable_1412AE2F8, vtable_1412AE358, vtable_1412AE3D0);
    output[18] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b2b80 symbol=CreateOriginEvent_1410B2B80 status=cleaned name=CreateOriginEvent_1410B2B80 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B2B80(void* request, void* owner, Event** output)
{
    Event* event = new Event(19, owner, vtable_1412AE430, vtable_1412AE4A8, vtable_1412AE508, vtable_1412AE580);
    output[19] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b2cd0 symbol=CreateOriginEvent_1410B2CD0 status=cleaned name=CreateOriginEvent_1410B2CD0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B2CD0(void* request, void* owner, Event** output)
{
    Event* event = new Event(20, owner, vtable_1412AE5E0, vtable_1412AE658, vtable_1412AE6B8, vtable_1412AE730);
    output[20] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b2e20 symbol=CreateOriginEvent_1410B2E20 status=cleaned name=CreateOriginEvent_1410B2E20 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B2E20(void* request, void* owner, Event** output)
{
    Event* event = new Event(21, owner, vtable_1412AE790, vtable_1412AE808, vtable_1412AE868, vtable_1412AE8E0);
    output[21] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b2f70 symbol=CreateOriginEvent_1410B2F70 status=cleaned name=CreateOriginEvent_1410B2F70 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B2F70(void* request, void* owner, Event** output)
{
    Event* event = new Event(22, owner, vtable_1412AE940, vtable_1412AE9B8, vtable_1412AEA18, vtable_1412AEA90);
    output[22] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b30c0 symbol=CreateOriginEvent_1410B30C0 status=cleaned name=CreateOriginEvent_1410B30C0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B30C0(void* request, void* owner, Event** output)
{
    Event* event = new Event(23, owner, vtable_1412AEAF0, vtable_1412AEB68, vtable_1412AEBC8, vtable_1412AEC40);
    output[23] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b3210 symbol=CreateOriginEvent_1410B3210 status=cleaned name=CreateOriginEvent_1410B3210 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B3210(void* request, void* owner, Event** output)
{
    Event* event = new Event(24, owner, vtable_1412AECA0, vtable_1412AED18, vtable_1412AED78, vtable_1412AEDF0);
    output[24] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b3360 symbol=CreateOriginEvent_1410B3360 status=cleaned name=CreateOriginEvent_1410B3360 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B3360(void* request, void* owner, Event** output)
{
    Event* event = new Event(25, owner, vtable_1412AEE50, vtable_1412AEEC8, vtable_1412AEF28, vtable_1412AEFA0);
    output[25] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b34b0 symbol=CreateOriginEvent_1410B34B0 status=cleaned name=CreateOriginEvent_1410B34B0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B34B0(void* request, void* owner, Event** output)
{
    Event* event = new Event(26, owner, vtable_1412AF000, vtable_1412AF078, vtable_1412AF0D8, vtable_1412AF150);
    output[26] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b3600 symbol=CreateOriginEvent_1410B3600 status=cleaned name=CreateOriginEvent_1410B3600 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B3600(void* request, void* owner, Event** output)
{
    Event* event = new Event(27, owner, vtable_1412AF1B0, vtable_1412AF228, vtable_1412AF288, vtable_1412AF300);
    output[27] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

// @decomp va=0x1410b3750 symbol=CreateOriginEvent_1410B3750 status=cleaned name=CreateOriginEvent_1410B3750 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B3750(void* request, void* owner, Event** output)
{
    Event* event = new Event(28, owner, vtable_1412AF360, vtable_1412AF3D8, vtable_1412AF438, vtable_1412AF4B0);
    output[28] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}

namespace OriginEvents
{
extern const char vtable_1412ADD70[], vtable_1412ADDE8[], vtable_1412ADE48[], vtable_1412ADEC0[];
}

// @decomp va=0x1410b38a0 symbol=CreateOriginEvent_1410B38A0 status=cleaned name=CreateOriginEvent_1410B38A0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CreateOriginEvent_1410B38A0(void* request, void* owner, Event** output)
{
    Event* event = new Event(15, owner, vtable_1412ADD70, vtable_1412ADDE8, vtable_1412ADE48, vtable_1412ADEC0);
    output[15] = event;
    using Apply = void (*)(Event*, void*);
    reinterpret_cast<const Apply*>(event->base.table)[4](event, request);
}
