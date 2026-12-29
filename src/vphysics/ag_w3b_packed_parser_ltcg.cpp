// @decomp-ltcg
// Source Engine vphysics: packed physics parser virtual wrappers using LTCG dead-arg dispatch.
#include "tier0/platform.h"

namespace
{
struct IPackedObject_pp
{
    void (**vtable)();
};

struct PackedWrap_pp
{
    void* vtable;
    void* pad08;
    void* outPtr;
    IPackedObject_pp* obj;
};

extern "C" void* g_VTable_PackedWrap_1413a9da0[];
extern "C" void memset_14119ffd0(void* dst, int val, size_t n);

static DECOMP_NOINLINE void PackedParser_Dispatch_140595b50(
    void* self, void* outBuf, void* deadArg3, void* deadArg4, void* obj)
{
    volatile u64 acc = reinterpret_cast<u64>(self) + reinterpret_cast<u64>(outBuf) + reinterpret_cast<u64>(obj);
    (void)acc;
    (void)deadArg3;
    (void)deadArg4;
}

static inline void CallObjInit_pp(IPackedObject_pp* obj)
{
    typedef void (*Fn)(IPackedObject_pp*);
    reinterpret_cast<Fn>(obj->vtable[1])(obj);
}
} // namespace

extern "C" __declspec(dllexport) void KeepPackedParser_Dispatch_140595b50(
    void* self, void* outBuf, void* deadArg3, void* deadArg4, void* obj)
{
    PackedParser_Dispatch_140595b50(self, outBuf, deadArg3, deadArg4, obj);
}

// @decomp va=0x140596580 symbol=CVPhysicsPackedParser_vfunc9 status=cleaned name=CVPhysicsPackedParser::vfunc_9 subsys=physics
extern "C" DECOMP_NOINLINE void CVPhysicsPackedParser_vfunc9(void* self, void* outPtr, IPackedObject_pp* obj)
{
    if (obj)
    {
        CallObjInit_pp(obj);
    }
    PackedWrap_pp wrap;
    wrap.vtable = g_VTable_PackedWrap_1413a9da0;
    wrap.obj = obj;
    wrap.outPtr = outPtr;
    PackedParser_Dispatch_140595b50(self, &wrap, nullptr, nullptr, &wrap);
}

// @decomp va=0x140595f20 symbol=CVPhysicsPackedParser_vfunc4 status=cleaned name=CVPhysicsPackedParser::vfunc_4 subsys=physics
extern "C" DECOMP_NOINLINE void CVPhysicsPackedParser_vfunc4(void* self, u8* outBuf, IPackedObject_pp* obj)
{
    if (obj)
    {
        CallObjInit_pp(obj);
    }
    else
    {
        memset_14119ffd0(outBuf, 0, 0x240);
    }
    PackedParser_Dispatch_140595b50(self, outBuf, nullptr, nullptr, obj);
}

// @decomp va=0x1405965f0 symbol=CVPhysicsPackedParser_vfunc11 status=cleaned name=CVPhysicsPackedParser::vfunc_11 subsys=physics
extern "C" DECOMP_NOINLINE void CVPhysicsPackedParser_vfunc11(void* self, u8* outBuf, IPackedObject_pp* obj)
{
    if (obj)
    {
        CallObjInit_pp(obj);
    }
    else
    {
        *reinterpret_cast<u64*>(outBuf + 0) = 0;
        *reinterpret_cast<u64*>(outBuf + 8) = 0;
        *reinterpret_cast<u32*>(outBuf + 16) = 0;
    }
    PackedParser_Dispatch_140595b50(self, outBuf, nullptr, nullptr, obj);
}
