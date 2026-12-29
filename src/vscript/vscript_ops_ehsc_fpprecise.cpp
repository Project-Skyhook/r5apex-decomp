// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /D_ITERATOR_DEBUG_LEVEL=0
// @decomp-flags /EHsc /GS /sdl /fp:precise /D_ITERATOR_DEBUG_LEVEL=0
// Origin SDK vector::emplace_back instantiations (vscript).
#include "tier0/platform.h"
#include <vector>

namespace OriginVecEmplace
{
extern void* OriginAlloc_1410E8660(size_t);
extern void OriginFree_1410E8670(void*);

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
    template <class U, class... Args>
    void construct(U* p, Args&&... args) { ::new (static_cast<void*>(p)) U(std::forward<Args>(args)...); }
    template <class U>
    void destroy(U* p) { p->~U(); }
};
struct alignas(8) OriginString { u8 storage[0x20]; OriginString(); OriginString(const OriginString&); ~OriginString(); };
struct Empty1 { u8 b; Empty1() {} };
struct alignas(8) Pod16  { u64 a, b; };
struct alignas(8) Obj16  { u64 a, b; };
struct alignas(8) Obj50  { u8 b[0x50];  Obj50();  Obj50(const Obj50&);   ~Obj50();  };
struct alignas(8) Obj68  { u8 b[0x68];  Obj68();  Obj68(const Obj68&);   ~Obj68();  };
struct alignas(8) Obj90  { u8 b[0x90];  Obj90();  Obj90(const Obj90&);   ~Obj90();  };
struct alignas(8) Obj110 { u8 b[0x110]; Obj110(); Obj110(const Obj110&); ~Obj110(); };
struct alignas(8) Rec58  { u8 b[0x58];  Rec58();  Rec58(const Rec58&);   ~Rec58();  };
struct alignas(8) Rec88  { u8 b[0x88];  Rec88();  Rec88(const Rec88&);   ~Rec88();  };
struct alignas(8) Rec138 { u8 b[0x138]; Rec138(); Rec138(const Rec138&); ~Rec138(); };

extern void ConstructObj50_1410D22C0(void*, Obj50*, const Obj50&);
template <>
struct OriginAlloc<Obj50>
{
    using value_type = Obj50;
    OriginAlloc() noexcept = default;
    template <typename U> OriginAlloc(const OriginAlloc<U>&) noexcept {}
    Obj50* allocate(size_t n) { return static_cast<Obj50*>(OriginAlloc_1410E8660(n * sizeof(Obj50))); }
    void deallocate(Obj50* p, size_t) { OriginFree_1410E8670(p); }
    size_t max_size() const noexcept { return 0xffffffffu; }
    bool operator==(const OriginAlloc&) const noexcept { return true; }
    bool operator!=(const OriginAlloc&) const noexcept { return false; }
    void construct(Obj50* p, const Obj50& v) { ConstructObj50_1410D22C0(this, p, v); }
    void destroy(Obj50* p) { p->~Obj50(); }
};

struct alignas(8) KeyedTriple  { u64 key; OriginString s1, s2, s3; };
struct alignas(8) Pair         { OriginString s1, s2; };
struct alignas(8) TaggedPair   { OriginString s1, s2; u32 tag; u64 val; };
struct alignas(8) TaggedTriple { OriginString s1, s2, s3; u64 val; };

using VecEmpty1       = std::vector<Empty1, OriginAlloc<Empty1>>;
using VecU8           = std::vector<u8,     OriginAlloc<u8>>;
using VecU32          = std::vector<u32,    OriginAlloc<u32>>;
using VecPod16        = std::vector<Pod16,  OriginAlloc<Pod16>>;
using VecObj16        = std::vector<Obj16,  OriginAlloc<Obj16>>;
using VecObj50        = std::vector<Obj50,  OriginAlloc<Obj50>>;
using VecObj68        = std::vector<Obj68,  OriginAlloc<Obj68>>;
using VecObj90        = std::vector<Obj90,  OriginAlloc<Obj90>>;
using VecObj110       = std::vector<Obj110, OriginAlloc<Obj110>>;
using VecVec58        = std::vector<std::vector<Rec58, OriginAlloc<Rec58>>, OriginAlloc<std::vector<Rec58, OriginAlloc<Rec58>>>>;
using VecVec88        = std::vector<std::vector<Rec88, OriginAlloc<Rec88>>, OriginAlloc<std::vector<Rec88, OriginAlloc<Rec88>>>>;
using VecVec138       = std::vector<std::vector<Rec138, OriginAlloc<Rec138>>, OriginAlloc<std::vector<Rec138, OriginAlloc<Rec138>>>>;
using VecKeyedTriple  = std::vector<KeyedTriple,  OriginAlloc<KeyedTriple>>;
using VecPair         = std::vector<Pair,         OriginAlloc<Pair>>;
using VecTaggedPair   = std::vector<TaggedPair,   OriginAlloc<TaggedPair>>;
using VecTaggedTriple = std::vector<TaggedTriple, OriginAlloc<TaggedTriple>>;

// Instantiate _Change_array out-of-line by calling reserve() alongside emplace_back().
extern "C"
{
    void KeepEmpty(VecEmpty1* v) { v->emplace_back(); }
    void PushU32(VecU32* v, const u32& x) { v->emplace_back(x); }
    void PushU8(VecU8* v, const u8& x) { v->emplace_back(x); }
    void PushPod16(VecPod16* v, const Pod16& x) { v->emplace_back(x); }

    void PushObj16(VecObj16* v, const Obj16& x) { v->emplace_back(x); }
    void KeepObj16(VecObj16* v, size_t n) { v->reserve(n); }

    void PushObj50(VecObj50* v, const Obj50& x) { v->emplace_back(x); }
    void KeepObj50(VecObj50* v, size_t n) { v->reserve(n); }

    void PushObj68(VecObj68* v, const Obj68& x) { v->emplace_back(x); }
    void KeepObj68(VecObj68* v, size_t n) { v->reserve(n); }

    void PushObj90(VecObj90* v, const Obj90& x) { v->emplace_back(x); }
    void KeepObj90(VecObj90* v, size_t n) { v->reserve(n); }

    void PushObj110(VecObj110* v, const Obj110& x) { v->emplace_back(x); }
    void KeepObj110(VecObj110* v, size_t n) { v->reserve(n); }

    void PushVec58(VecVec58* v, const std::vector<Rec58, OriginAlloc<Rec58>>& x) { v->emplace_back(x); }
    void KeepVec58(VecVec58* v, size_t n) { v->reserve(n); }

    void PushVec88(VecVec88* v, const std::vector<Rec88, OriginAlloc<Rec88>>& x) { v->emplace_back(x); }
    void KeepVec88(VecVec88* v, size_t n) { v->reserve(n); }

    void PushVec138(VecVec138* v, const std::vector<Rec138, OriginAlloc<Rec138>>& x) { v->emplace_back(x); }
    void KeepVec138(VecVec138* v, size_t n) { v->reserve(n); }

    void PushKeyedTriple(VecKeyedTriple* v, const KeyedTriple& x) { v->emplace_back(x); }
    void KeepKeyedTriple(VecKeyedTriple* v, size_t n) { v->reserve(n); }

    void PushPair(VecPair* v, const Pair& x) { v->emplace_back(x); }
    void KeepPair(VecPair* v, size_t n) { v->reserve(n); }

    void PushTaggedPair(VecTaggedPair* v, const TaggedPair& x) { v->emplace_back(x); }
    void KeepTaggedPair(VecTaggedPair* v, size_t n) { v->reserve(n); }

    void PushTaggedTriple(VecTaggedTriple* v, const TaggedTriple& x) { v->emplace_back(x); }
    void KeepTaggedTriple(VecTaggedTriple* v, size_t n) { v->reserve(n); }
}
} // namespace OriginVecEmplace

// @decomp va=0x1410b4df0 size=246 symbol=??$emplace_back@$$V@?$vector@UEmpty1@OriginVecEmplace@@U?$OriginAlloc@UEmpty1@OriginVecEmplace@@@2@@std@@QEAAXXZ status=cleaned name=sub_1410b4df0 subsys=squirrel_vm
// @decomp va=0x1410b4ef0 size=281 symbol=??$emplace_back@AEBI@?$vector@IU?$OriginAlloc@I@OriginVecEmplace@@@std@@QEAAXAEBI@Z status=cleaned name=sub_1410b4ef0 subsys=squirrel_vm
// @decomp va=0x1410b5010 size=286 symbol=??$emplace_back@AEBUPod16@OriginVecEmplace@@@?$vector@UPod16@OriginVecEmplace@@U?$OriginAlloc@UPod16@OriginVecEmplace@@@2@@std@@QEAAXAEBUPod16@OriginVecEmplace@@@Z status=cleaned name=sub_1410b5010 subsys=squirrel_vm
// @decomp va=0x1410b52a0 size=262 symbol=??$emplace_back@AEBUObj16@OriginVecEmplace@@@?$vector@UObj16@OriginVecEmplace@@U?$OriginAlloc@UObj16@OriginVecEmplace@@@2@@std@@QEAAXAEBUObj16@OriginVecEmplace@@@Z status=cleaned name=sub_1410b52a0 subsys=squirrel_vm
// @decomp va=0x1410b5cf0 size=267 symbol=??$emplace_back@AEBE@?$vector@EU?$OriginAlloc@E@OriginVecEmplace@@@std@@QEAAXAEBE@Z status=cleaned name=sub_1410b5cf0 subsys=squirrel_vm
// @decomp va=0x1410b58e0 size=328 symbol=??$emplace_back@AEBUObj50@OriginVecEmplace@@@?$vector@UObj50@OriginVecEmplace@@U?$OriginAlloc@UObj50@OriginVecEmplace@@@2@@std@@QEAAXAEBUObj50@OriginVecEmplace@@@Z status=cleaned name=sub_1410b58e0 subsys=squirrel_vm
// @decomp va=0x1410b53b0 size=325 symbol=??$emplace_back@AEBUObj68@OriginVecEmplace@@@?$vector@UObj68@OriginVecEmplace@@U?$OriginAlloc@UObj68@OriginVecEmplace@@@2@@std@@QEAAXAEBUObj68@OriginVecEmplace@@@Z status=cleaned name=sub_1410b53b0 subsys=squirrel_vm
// @decomp va=0x1410b5f70 size=336 symbol=??$emplace_back@AEBUObj90@OriginVecEmplace@@@?$vector@UObj90@OriginVecEmplace@@U?$OriginAlloc@UObj90@OriginVecEmplace@@@2@@std@@QEAAXAEBUObj90@OriginVecEmplace@@@Z status=cleaned name=sub_1410b5f70 subsys=squirrel_vm
// @decomp va=0x1410b5650 size=334 symbol=??$emplace_back@AEBUObj110@OriginVecEmplace@@@?$vector@UObj110@OriginVecEmplace@@U?$OriginAlloc@UObj110@OriginVecEmplace@@@2@@std@@QEAAXAEBUObj110@OriginVecEmplace@@@Z status=cleaned name=sub_1410b5650 subsys=squirrel_vm
// @decomp va=0x1410b4ca0 size=330 symbol=??$emplace_back@AEBV?$vector@URec58@OriginVecEmplace@@U?$OriginAlloc@URec58@OriginVecEmplace@@@2@@std@@@?$vector@V?$vector@URec58@OriginVecEmplace@@U?$OriginAlloc@URec58@OriginVecEmplace@@@2@@std@@U?$OriginAlloc@V?$vector@URec58@OriginVecEmplace@@U?$OriginAlloc@URec58@OriginVecEmplace@@@2@@std@@@OriginVecEmplace@@@std@@QEAAXAEBV?$vector@URec58@OriginVecEmplace@@U?$OriginAlloc@URec58@OriginVecEmplace@@@2@@1@@Z status=cleaned name=sub_1410b4ca0 subsys=squirrel_vm
// @decomp va=0x1410b5500 size=330 symbol=??$emplace_back@AEBV?$vector@URec88@OriginVecEmplace@@U?$OriginAlloc@URec88@OriginVecEmplace@@@2@@std@@@?$vector@V?$vector@URec88@OriginVecEmplace@@U?$OriginAlloc@URec88@OriginVecEmplace@@@2@@std@@U?$OriginAlloc@V?$vector@URec88@OriginVecEmplace@@U?$OriginAlloc@URec88@OriginVecEmplace@@@2@@std@@@OriginVecEmplace@@@std@@QEAAXAEBV?$vector@URec88@OriginVecEmplace@@U?$OriginAlloc@URec88@OriginVecEmplace@@@2@@1@@Z status=cleaned name=sub_1410b5500 subsys=squirrel_vm
// @decomp va=0x1410b5a30 size=330 symbol=??$emplace_back@AEBV?$vector@URec138@OriginVecEmplace@@U?$OriginAlloc@URec138@OriginVecEmplace@@@2@@std@@@?$vector@V?$vector@URec138@OriginVecEmplace@@U?$OriginAlloc@URec138@OriginVecEmplace@@@2@@std@@U?$OriginAlloc@V?$vector@URec138@OriginVecEmplace@@U?$OriginAlloc@URec138@OriginVecEmplace@@@2@@std@@@OriginVecEmplace@@@std@@QEAAXAEBV?$vector@URec138@OriginVecEmplace@@U?$OriginAlloc@URec138@OriginVecEmplace@@@2@@1@@Z status=cleaned name=sub_1410b5a30 subsys=squirrel_vm
// @decomp va=0x1410b5130 size=360 symbol=??$emplace_back@AEBUKeyedTriple@OriginVecEmplace@@@?$vector@UKeyedTriple@OriginVecEmplace@@U?$OriginAlloc@UKeyedTriple@OriginVecEmplace@@@2@@std@@QEAAXAEBUKeyedTriple@OriginVecEmplace@@@Z status=cleaned name=sub_1410b5130 subsys=squirrel_vm
// @decomp va=0x1410b57a0 size=317 symbol=??$emplace_back@AEBUPair@OriginVecEmplace@@@?$vector@UPair@OriginVecEmplace@@U?$OriginAlloc@UPair@OriginVecEmplace@@@2@@std@@QEAAXAEBUPair@OriginVecEmplace@@@Z status=cleaned name=sub_1410b57a0 subsys=squirrel_vm
// @decomp va=0x1410b5b80 size=357 symbol=??$emplace_back@AEBUTaggedPair@OriginVecEmplace@@@?$vector@UTaggedPair@OriginVecEmplace@@U?$OriginAlloc@UTaggedPair@OriginVecEmplace@@@2@@std@@QEAAXAEBUTaggedPair@OriginVecEmplace@@@Z status=cleaned name=sub_1410b5b80 subsys=squirrel_vm
// @decomp va=0x1410b5e00 size=356 symbol=??$emplace_back@AEBUTaggedTriple@OriginVecEmplace@@@?$vector@UTaggedTriple@OriginVecEmplace@@U?$OriginAlloc@UTaggedTriple@OriginVecEmplace@@@2@@std@@QEAAXAEBUTaggedTriple@OriginVecEmplace@@@Z status=cleaned name=sub_1410b5e00 subsys=squirrel_vm
