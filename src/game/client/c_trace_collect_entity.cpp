#include "tier0/platform.h"
#include <intrin.h>
extern "C" {
extern void __cdecl Fn_140258CD0(void* buf, void* a, void* b, u32 mask);
extern void __cdecl Fn_1402DC940(void* trace, void* ray, u32 zero);
extern void __cdecl Fn_140220070(void* trace, void* coll);
}

// @decomp va=0x140875a30 symbol=CollectTraceEntity_140875A30 status=cleaned name=CollectTraceEntity subsys=client_entities
extern "C" int __cdecl CollectTraceEntity_140875A30(u8* self, void* src)
{
    typedef u8*(__cdecl* GetObjFn)(void*);
    typedef bool(__cdecl* IsValidFn)(void*);
    typedef void*(__cdecl* GetCollFn)(void*);
    u8* obj = (*(GetObjFn*)(*(u8**)src + 0x30))(src);
    if ((*(IsValidFn*)(*(u8**)obj + 0x5C8))(obj))
    {
        u8 ray[0x110];
        u8 trace[0x1A40];
        u8* pPos = self + 8;
        u64 pos;
        _addcarry_u64(0, reinterpret_cast<u64>(pPos), 0, &pos);
        Fn_140258CD0(ray, reinterpret_cast<void*>(pos), pPos, 0x0200420Bu);
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(ray), 0, &address);
        Fn_1402DC940(trace, reinterpret_cast<void*>(address), 0);
        void* coll = (*(GetCollFn*)(*(u8**)obj + 0x10))(obj);
        Fn_140220070(trace, coll);
        if (ray[0xD9] != 0)
        {
            s32 count = *(s32*)(self + 0x14);
            if ((u32)count < 0x10)
            {
                *(u32*)(self + 0x18 + (s64)count * 4) = *(u32*)(obj + 8);
                ++*(s32*)(self + 0x14);
            }
        }
    }
    return 0;
}
