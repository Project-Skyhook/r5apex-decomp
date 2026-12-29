// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /D_ITERATOR_DEBUG_LEVEL=0
// @decomp-flags /EHsc /GS /sdl /fp:precise /D_ITERATOR_DEBUG_LEVEL=0
// Origin SDK LSX request scalar deleting destructors (vscript).
#include "tier0/platform.h"
#include <vector>

namespace OriginLsxDtors
{
extern void* OriginAlloc_1410E8660(size_t);
extern void OriginFree_1410E8670(void*);
extern void StrDtorA_141158FCC(void* p);
extern void StrDtorB_14115FF24(void* p);
extern void Origin_SSO4_Dtor_a6ff0(void* p);
extern void Origin_SSO3_TailDtor_a70a0(void* p);
extern void Origin_SSO3_TailDtor_a72c0(void* p);
extern void Origin_SSO3_Dtor_a7380(void* p);
extern void Origin_SSO3_TailDtor_a7410(void* p);
extern void Origin_SSO3Vec28_Dtor(void* p);

template <typename T>
struct OriginAlloc
{
    using value_type = T;
    OriginAlloc() noexcept = default;
    template <typename U> OriginAlloc(const OriginAlloc<U>&) noexcept {}
    T* allocate(size_t n) { return static_cast<T*>(OriginAlloc_1410E8660(n * sizeof(T))); }
    void deallocate(T* p, size_t) { OriginFree_1410E8670(p); }
    size_t max_size() const noexcept { return 0xffffffffu; }
    bool operator==(const OriginAlloc&) const noexcept { return true; }
    bool operator!=(const OriginAlloc&) const noexcept { return false; }
};

struct StrA { ~StrA() { StrDtorA_141158FCC(this); } };
struct StrB { ~StrB() { StrDtorB_14115FF24(this); } };

template <void (*Fn)(void*)>
struct SubDtor
{
    ~SubDtor() { Fn(this); }
};

struct LSXRequestBase
{
    virtual ~LSXRequestBase() {}
    static void operator delete(void* p) { OriginFree_1410E8670(p); }
};

template <size_t VecOff, size_t S1Off, size_t S2Off, size_t Sub1Off, size_t ObjSize,
          void (*C1)(void*), void (*C2)(void*), int Tag>
struct LSXRequest : LSXRequestBase
{
    u8          pad_08[0x08];
    SubDtor<C2> c2;
    u8          pad_11[Sub1Off - 0x11];
    SubDtor<C1> c1;
    u8          pad_s1[VecOff - Sub1Off - 1];
    std::vector<void*, OriginAlloc<void*>> vec;
    u8          pad_v[S2Off - VecOff - sizeof(std::vector<void*, OriginAlloc<void*>>)];
    StrB        s2;
    u8          pad_s2[S1Off - S2Off - 1];
    StrA        s1;
    u8          tail[ObjSize - S1Off - 1];

    LSXRequest() {}
    ~LSXRequest() override
    {
        for (auto it = vec.begin(), end = vec.end(); it != end; ++it)
            OriginFree_1410E8670(*it);
        vec.clear();
    }
};

using Req0 = LSXRequest<0x1e0, 0x250, 0x208, 0x158, 0x2e0, Origin_SSO4_Dtor_a6ff0, Origin_SSO3_TailDtor_a70a0, 0>;
using Req1 = LSXRequest<0x1d0, 0x240, 0x1f8, 0x80,  0x2d0, Origin_SSO3_TailDtor_a72c0, Origin_SSO3_Dtor_a7380, 1>;
using Req2 = LSXRequest<0x140, 0x1b0, 0x168, 0xb8,  0x240, Origin_SSO4_Dtor_a6ff0, Origin_SSO3_TailDtor_a7410, 2>;
using Req3 = LSXRequest<0x100, 0x170, 0x128, 0x80,  0x200, Origin_SSO3Vec28_Dtor, Origin_SSO3_Dtor_a7380, 3>;
using Req4 = LSXRequest<0x108, 0x178, 0x130, 0x80,  0x208, Origin_SSO4_Dtor_a6ff0, Origin_SSO3_Dtor_a7380, 4>;
using Req5 = LSXRequest<0x108, 0x178, 0x130, 0x80,  0x208, Origin_SSO4_Dtor_a6ff0, Origin_SSO3_Dtor_a7380, 5>;
using Req6 = LSXRequest<0xf0,  0x160, 0x118, 0x80,  0x1f0, Origin_SSO3_Dtor_a7380, Origin_SSO3_Dtor_a7380, 6>;
using Req7 = LSXRequest<0x108, 0x178, 0x130, 0x80,  0x208, Origin_SSO4_Dtor_a6ff0, Origin_SSO3_Dtor_a7380, 7>;
using Req8 = LSXRequest<0x108, 0x178, 0x130, 0x80,  0x208, Origin_SSO4_Dtor_a6ff0, Origin_SSO3_Dtor_a7380, 8>;

extern "C" void KeepRequests(void* p)
{
    new (p) Req0();
    new (p) Req1();
    new (p) Req2();
    new (p) Req3();
    new (p) Req4();
    new (p) Req5();
    new (p) Req6();
    new (p) Req7();
    new (p) Req8();
}
} // namespace OriginLsxDtors

// @decomp va=0x1410a7fe0 size=257 symbol=??_G?$LSXRequest@$0BOA@$0CFA@$0CAI@$0BFI@$0COA@$1?Origin_SSO4_Dtor_a6ff0@OriginLsxDtors@@YAXPEAX@Z$1?Origin_SSO3_TailDtor_a70a0@2@YAX0@Z$0A@@OriginLsxDtors@@UEAAPEAXI@Z status=cleaned name=sub_1410a7fe0 subsys=squirrel_vm
// @decomp va=0x1410a80f0 size=257 symbol=??_G?$LSXRequest@$0BNA@$0CEA@$0BPI@$0IA@$0CNA@$1?Origin_SSO3_TailDtor_a72c0@OriginLsxDtors@@YAXPEAX@Z$1?Origin_SSO3_Dtor_a7380@2@YAX0@Z$00@OriginLsxDtors@@UEAAPEAXI@Z status=cleaned name=sub_1410a80f0 subsys=squirrel_vm
// @decomp va=0x1410a8200 size=257 symbol=??_G?$LSXRequest@$0BEA@$0BLA@$0BGI@$0LI@$0CEA@$1?Origin_SSO4_Dtor_a6ff0@OriginLsxDtors@@YAXPEAX@Z$1?Origin_SSO3_TailDtor_a7410@2@YAX0@Z$01@OriginLsxDtors@@UEAAPEAXI@Z status=cleaned name=sub_1410a8200 subsys=squirrel_vm
// @decomp va=0x1410a8310 size=257 symbol=??_G?$LSXRequest@$0BAA@$0BHA@$0BCI@$0IA@$0CAA@$1?Origin_SSO3Vec28_Dtor@OriginLsxDtors@@YAXPEAX@Z$1?Origin_SSO3_Dtor_a7380@2@YAX0@Z$02@OriginLsxDtors@@UEAAPEAXI@Z status=cleaned name=sub_1410a8310 subsys=squirrel_vm
// @decomp va=0x1410a8420 size=257 symbol=??_G?$LSXRequest@$0BAI@$0BHI@$0BDA@$0IA@$0CAI@$1?Origin_SSO4_Dtor_a6ff0@OriginLsxDtors@@YAXPEAX@Z$1?Origin_SSO3_Dtor_a7380@2@YAX0@Z$03@OriginLsxDtors@@UEAAPEAXI@Z status=cleaned name=sub_1410a8420 subsys=squirrel_vm
// @decomp va=0x1410a8530 size=257 symbol=??_G?$LSXRequest@$0BAI@$0BHI@$0BDA@$0IA@$0CAI@$1?Origin_SSO4_Dtor_a6ff0@OriginLsxDtors@@YAXPEAX@Z$1?Origin_SSO3_Dtor_a7380@2@YAX0@Z$04@OriginLsxDtors@@UEAAPEAXI@Z status=cleaned name=sub_1410a8530 subsys=squirrel_vm
// @decomp va=0x1410a8640 size=257 symbol=??_G?$LSXRequest@$0PA@$0BGA@$0BBI@$0IA@$0BPA@$1?Origin_SSO3_Dtor_a7380@OriginLsxDtors@@YAXPEAX@Z$1?12@YAX0@Z$05@OriginLsxDtors@@UEAAPEAXI@Z status=cleaned name=sub_1410a8640 subsys=squirrel_vm
// @decomp va=0x1410a8750 size=257 symbol=??_G?$LSXRequest@$0BAI@$0BHI@$0BDA@$0IA@$0CAI@$1?Origin_SSO4_Dtor_a6ff0@OriginLsxDtors@@YAXPEAX@Z$1?Origin_SSO3_Dtor_a7380@2@YAX0@Z$06@OriginLsxDtors@@UEAAPEAXI@Z status=cleaned name=sub_1410a8750 subsys=squirrel_vm
// @decomp va=0x1410a8860 size=257 symbol=??_G?$LSXRequest@$0BAI@$0BHI@$0BDA@$0IA@$0CAI@$1?Origin_SSO4_Dtor_a6ff0@OriginLsxDtors@@YAXPEAX@Z$1?Origin_SSO3_Dtor_a7380@2@YAX0@Z$07@OriginLsxDtors@@UEAAPEAXI@Z status=cleaned name=sub_1410a8860 subsys=squirrel_vm
