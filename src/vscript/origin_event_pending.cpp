// @decomp-flags /EHsc /fp:precise
// Origin SDK pending-event queue state checks
#include "tier0/platform.h"

#include <intrin.h>

namespace OriginEvents
{
extern "C" int Lock_141159080(void*);
extern "C" int Unlock_1411590E0(void*);
extern void ReportMutexError_141158BA8(int);

struct Guard
{
    void* mutex;
    explicit Guard(void* p) : mutex(p)
    {
        if (int error = Lock_141159080(mutex))
            ReportMutexError_141158BA8(error);
    }
    ~Guard()
    {
        if (int error = Unlock_1411590E0(mutex))
            ReportMutexError_141158BA8(error);
    }
};

template<size_t Size>
struct EventHandler
{
    struct Entry { byte data[Size]; };
    byte header[88];
    byte mutex[80];
    byte queue[40];
    Entry* first;
    Entry* end;
};
}
using namespace OriginEvents;

// @decomp va=0x1410bd620 symbol=HasEvents_1410BD620 status=cleaned name=shared_vfunc_10bd620 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool HasEvents_1410BD620(EventHandler<1>* self)
{
    Guard guard(self->mutex);
    return static_cast<volatile EventHandler<1>*>(self)->end != self->first;
}

// @decomp va=0x1410bd690 symbol=HasEvents_1410BD690 status=cleaned name=shared_vfunc_10bd690 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool HasEvents_1410BD690(EventHandler<4>* self)
{
    Guard guard(self->mutex);
    u64 count;
    _addcarry_u64(0, self->end - self->first, 0, &count);
    return count != 0;
}

// @decomp va=0x1410bd780 symbol=HasEvents_1410BD780 status=cleaned name=shared_vfunc_10bd780 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool HasEvents_1410BD780(EventHandler<16>* self)
{
    Guard guard(self->mutex);
    u64 count;
    _addcarry_u64(0, self->end - self->first, 0, &count);
    return count != 0;
}

// @decomp va=0x1410bd870 symbol=HasEvents_1410BD870 status=cleaned name=EventHandler::vfunc_1 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool HasEvents_1410BD870(EventHandler<64>* self)
{
    Guard guard(self->mutex);
    u64 count;
    _addcarry_u64(0, self->end - self->first, 0, &count);
    return count != 0;
}

// @decomp va=0x1410bd960 symbol=HasEvents_1410BD960 status=cleaned name=shared_vfunc_10bd960 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool HasEvents_1410BD960(EventHandler<32>* self)
{
    Guard guard(self->mutex);
    u64 count;
    _addcarry_u64(0, self->end - self->first, 0, &count);
    return count != 0;
}

// @decomp va=0x1410bda50 symbol=HasEvents_1410BDA50 status=cleaned name=EventHandler::vfunc_1 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool HasEvents_1410BDA50(EventHandler<8>* self)
{
    Guard guard(self->mutex);
    u64 count;
    _addcarry_u64(0, self->end - self->first, 0, &count);
    return count != 0;
}
