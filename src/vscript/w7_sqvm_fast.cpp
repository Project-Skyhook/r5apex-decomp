// @decomp-flags /EHsc /fp:precise
// Origin SDK allocator construct helpers and Squirrel realloc

#include "tier0/platform.h"
#include <new>

namespace OriginSqFastImpl
{
    struct IMemAllocW
    {
        virtual void V00();
        virtual void V01();
        virtual void V02();
        virtual void* Realloc(void* p, u64 sz); // +0x18
        virtual void V04();
        virtual void Free(void* p);             // +0x28
    };

    extern IMemAllocW* g_pMemAllocW;
    extern IMemAllocW* CreateGlobalMemAllocW();
    extern u64 g_nSQTotalMemW;
    extern u64 g_nSQContextMemW[];

    struct OriginStr
    {
        u8 _pad[0x20];
        OriginStr(const OriginStr& o);
        ~OriginStr() noexcept;
    };

    template<typename T>
    struct AllocConstruct
    {
        DECOMP_NOINLINE void Construct(T* dst, const T& src)
        {
            new (dst) T(src);
        }
    };

    struct CopyRecA
    {
        OriginStr a;
        OriginStr b;
        u32 c;
        u32 _pad44;
        u64 d;
        FORCEINLINE CopyRecA(const CopyRecA& o) : a(o.a), b(o.b), c(o.c), d(o.d) {}
    };

    struct CopyRecB
    {
        OriginStr a;
        OriginStr b;
        OriginStr c;
        u64 d;
        FORCEINLINE CopyRecB(const CopyRecB& o) : a(o.a), b(o.b), c(o.c), d(o.d) {}
    };

    struct CopyRecC
    {
        u64 id;
        OriginStr a;
        OriginStr b;
        OriginStr c;
        FORCEINLINE CopyRecC(const CopyRecC& o) : id(o.id), a(o.a), b(o.b), c(o.c) {}
    };

    extern "C" DECOMP_NOINLINE void* SQ_Realloc(void* p, u32 oldSz, u32 newSz, s32 ctx)
    {
        g_nSQContextMemW[ctx] += static_cast<s64>(newSz) - static_cast<s64>(oldSz);
        g_nSQTotalMemW += static_cast<s64>(newSz) - static_cast<s64>(oldSz);
        if (!g_pMemAllocW)
            g_pMemAllocW = CreateGlobalMemAllocW();
        return g_pMemAllocW->Realloc(p, newSz);
    }
}

using namespace OriginSqFastImpl;

// @decomp va=0x1410b4b00 symbol=?Construct@?$AllocConstruct@UCopyRecA@OriginSqFastImpl@@@OriginSqFastImpl@@QEAAXPEAUCopyRecA@2@AEBU32@@Z status=cleaned name=CopyRecA::Construct subsys=squirrel_vm
template void AllocConstruct<CopyRecA>::Construct(CopyRecA*, const CopyRecA&);
// @decomp va=0x1410b4b60 symbol=?Construct@?$AllocConstruct@UCopyRecB@OriginSqFastImpl@@@OriginSqFastImpl@@QEAAXPEAUCopyRecB@2@AEBU32@@Z status=cleaned name=CopyRecB::Construct subsys=squirrel_vm
template void AllocConstruct<CopyRecB>::Construct(CopyRecB*, const CopyRecB&);
// @decomp va=0x1410b4aa0 symbol=?Construct@?$AllocConstruct@UCopyRecC@OriginSqFastImpl@@@OriginSqFastImpl@@QEAAXPEAUCopyRecC@2@AEBU32@@Z status=cleaned name=CopyRecC::Construct subsys=squirrel_vm
template void AllocConstruct<CopyRecC>::Construct(CopyRecC*, const CopyRecC&);
// @decomp va=0x14108d990 symbol=SQ_Realloc status=cleaned name=SQ_Realloc subsys=squirrel_vm
