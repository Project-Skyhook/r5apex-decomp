#include "tier0/platform.h"
#include <intrin.h>
#include <malloc.h>

extern "C" void** g_pSystemPtr_14172C018;

// @decomp va=0x140d78150 size=196 status=cleaned subsys=server_and_world symbol=VisitPhysicsObjects_140D78150
extern "C" void VisitPhysicsObjects_140D78150(void (*fn)(void*))
{
    u8* mgr = static_cast<u8*>(*g_pSystemPtr_14172C018);
    s32 count = *reinterpret_cast<s32*>(mgr + 0x40);
    if (count == 0)
        return;

    _ReadBarrier();
    const s64 n = count;
    void** arr = static_cast<void**>(_alloca((static_cast<size_t>(count) * sizeof(void*) + 15) & ~size_t(15)));
    u8* node = *reinterpret_cast<u8**>(mgr + 0x38);
    if (node)
    {
        void** p = arr;
        do
        {
            *p++ = *reinterpret_cast<void**>(node + 0x270);
            node = *reinterpret_cast<u8**>(node + 0xc0);
        } while (node);
    }

    if (n > 0)
    {
        s64 i = 0;
        do
        {
            void* obj = arr[i];
            using GetFn = void* (*)(void*);
            void** vtbl = *reinterpret_cast<void***>(obj);
            void* res = reinterpret_cast<GetFn>(vtbl[0x70 / 8])(obj);
            if (res)
                fn(res);
        } while (++i < n);
    }
}
