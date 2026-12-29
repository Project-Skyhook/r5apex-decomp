// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /D_ITERATOR_DEBUG_LEVEL=0
// @decomp-flags /EHsc /GS /sdl /fp:precise /D_ITERATOR_DEBUG_LEVEL=0
// Origin SDK STL vector, string, deque, and map instantiations (vscript).
#include "tier0/platform.h"
#include <deque>
#include <map>
#include <string>
#include <vector>

namespace OriginStlW5J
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

struct IImpl
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void Destroy() = 0;
};

struct alignas(8) SimpleFn
{
    IImpl* impl;
    ~SimpleFn()
    {
        if (impl)
            impl->Destroy();
    }
};

using OriginStr = std::basic_string<char, std::char_traits<char>, OriginAlloc<char>>;
using VecStr    = std::vector<OriginStr, OriginAlloc<OriginStr>>;
using VecU64    = std::vector<u64, OriginAlloc<u64>>;
using DeqFn     = std::deque<SimpleFn, OriginAlloc<SimpleFn>>;
using MapU64    = std::map<u64, u64, std::less<u64>, OriginAlloc<std::pair<const u64, u64>>>;
using MapFn     = std::map<u64, SimpleFn, std::less<u64>, OriginAlloc<std::pair<const u64, SimpleFn>>>;

struct alignas(8) RecF8 { u8 b[0xf8]; RecF8(); RecF8(const RecF8&); ~RecF8(); };
using InnerVecF8 = std::vector<RecF8, OriginAlloc<RecF8>>;
using VecVecF8   = std::vector<InnerVecF8, OriginAlloc<InnerVecF8>>;

struct WrapDeq
{
    DeqFn d;
    void MoveFrom(DeqFn&& other) { d = std::move(other); }
    ~WrapDeq();
};
WrapDeq::~WrapDeq() {}

struct StrWrap
{
    OriginStr s;
    DECOMP_NOINLINE OriginStr& Assign(const char* p, size_t n) { return s.assign(p, n); }
};

extern "C"
{
    void PushVecF8(VecVecF8* v, const InnerVecF8& x) { v->emplace_back(x); }
    void KeepVecF8(VecVecF8* v, size_t n) { v->reserve(n); }
    void PushU64(VecU64* v, const u64& x) { v->emplace_back(x); }
    void PushStr(VecStr* v, const OriginStr& x) { v->emplace_back(x); }
    void ResizeStr(VecStr* v, size_t n) { v->resize(n); }
    void KeepStr(VecStr* v, size_t n) { v->reserve(n); }
    void* CopyStr(void* dst, const OriginStr& s) { return ::new (dst) OriginStr(s); }
    OriginStr* CallStrAssign(StrWrap* w, const char* p, size_t n) { return &w->Assign(p, n); }

    void DeqMove(WrapDeq* w, DeqFn&& o) { w->MoveFrom(std::move(o)); }
    void DeqPush(DeqFn* d, SimpleFn&& f) { d->push_back(std::move(f)); }
    void MapInsert(MapFn* m, const u64& k, SimpleFn&& f) { m->emplace(k, std::move(f)); }
    void EraseMapU64Range(MapU64* m, MapU64::iterator a, MapU64::iterator b) { m->erase(a, b); }
    void EraseMapFnRange(MapFn* m, MapFn::iterator a, MapFn::iterator b) { m->erase(a, b); }
    void EraseMapFnOne(MapFn* m, MapFn::iterator a) { m->erase(a); }
}
} // namespace OriginStlW5J

// @decomp va=0x1410b60c0 size=330 symbol=??$emplace_back@AEBV?$vector@URecF8@OriginStlW5J@@U?$OriginAlloc@URecF8@OriginStlW5J@@@2@@std@@@?$vector@V?$vector@URecF8@OriginStlW5J@@U?$OriginAlloc@URecF8@OriginStlW5J@@@2@@std@@U?$OriginAlloc@V?$vector@URecF8@OriginStlW5J@@U?$OriginAlloc@URecF8@OriginStlW5J@@@2@@std@@@OriginStlW5J@@@std@@QEAAXAEBV?$vector@URecF8@OriginStlW5J@@U?$OriginAlloc@URecF8@OriginStlW5J@@@2@@1@@Z status=cleaned name=sub_1410b60c0 subsys=squirrel_vm
// @decomp va=0x1410a5590 size=284 symbol=??$emplace_back@AEB_K@?$vector@_KU?$OriginAlloc@_K@OriginStlW5J@@@std@@QEAAXAEB_K@Z status=cleaned name=sub_1410a5590 subsys=squirrel_vm
// @decomp va=0x1410a56b0 size=289 symbol=??$emplace_back@AEBV?$basic_string@DU?$char_traits@D@std@@U?$OriginAlloc@D@OriginStlW5J@@@std@@@?$vector@V?$basic_string@DU?$char_traits@D@std@@U?$OriginAlloc@D@OriginStlW5J@@@std@@U?$OriginAlloc@V?$basic_string@DU?$char_traits@D@std@@U?$OriginAlloc@D@OriginStlW5J@@@std@@@OriginStlW5J@@@std@@QEAAXAEBV?$basic_string@DU?$char_traits@D@std@@U?$OriginAlloc@D@OriginStlW5J@@@1@@Z status=cleaned name=sub_1410a56b0 subsys=squirrel_vm
// @decomp va=0x1410b10e0 size=177 symbol=?_Change_array@?$vector@V?$basic_string@DU?$char_traits@D@std@@U?$OriginAlloc@D@OriginStlW5J@@@std@@U?$OriginAlloc@V?$basic_string@DU?$char_traits@D@std@@U?$OriginAlloc@D@OriginStlW5J@@@std@@@OriginStlW5J@@@std@@AEAAXQEAV?$basic_string@DU?$char_traits@D@std@@U?$OriginAlloc@D@OriginStlW5J@@@2@_K1@Z status=cleaned name=sub_1410b10e0 subsys=squirrel_vm
// @decomp va=0x1410a6c40 size=131 symbol=??0?$basic_string@DU?$char_traits@D@std@@U?$OriginAlloc@D@OriginStlW5J@@@std@@QEAA@AEBV01@@Z status=cleaned name=sub_1410a6c40 subsys=squirrel_vm
// @decomp va=0x1410b1cf0 size=211 symbol=?Assign@StrWrap@OriginStlW5J@@QEAAAEAV?$basic_string@DU?$char_traits@D@std@@U?$OriginAlloc@D@OriginStlW5J@@@std@@PEBD_K@Z status=cleaned name=sub_1410b1cf0 subsys=squirrel_vm
// @decomp va=0x1410a52f0 size=332 symbol=??$_Resize@V<lambda_9ad340b9dbca4cbd79903dc14f102245>@@@?$vector@V?$basic_string@DU?$char_traits@D@std@@U?$OriginAlloc@D@OriginStlW5J@@@std@@U?$OriginAlloc@V?$basic_string@DU?$char_traits@D@std@@U?$OriginAlloc@D@OriginStlW5J@@@std@@@OriginStlW5J@@@std@@AEAAX_KV<lambda_9ad340b9dbca4cbd79903dc14f102245>@@@Z status=cleaned name=sub_1410a52f0 subsys=squirrel_vm
// @decomp va=0x1410b1c00 size=208 symbol=?_Tidy@?$deque@USimpleFn@OriginStlW5J@@U?$OriginAlloc@USimpleFn@OriginStlW5J@@@2@@std@@IEAAXXZ status=cleaned name=sub_1410b1c00 subsys=squirrel_vm
// @decomp va=0x1410a4fd0 size=391 symbol=??$_Insert_nohint@AEAU?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@std@@PEAU?$_Tree_node@U?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@std@@PEAX@2@@?$_Tree@V?$_Tmap_traits@_KUSimpleFn@OriginStlW5J@@U?$less@_K@std@@U?$OriginAlloc@U?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@std@@@2@$0A@@std@@@std@@IEAA?AU?$pair@V?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@std@@@std@@@std@@@std@@_N@1@_NAEAU?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@1@PEAU?$_Tree_node@U?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@std@@PEAX@1@@Z status=cleaned name=sub_1410a4fd0 subsys=squirrel_vm
// @decomp va=0x1410b1de0 size=389 symbol=?erase@?$_Tree@V?$_Tmap_traits@_K_KU?$less@_K@std@@U?$OriginAlloc@U?$pair@$$CB_K_K@std@@@OriginStlW5J@@$0A@@std@@@std@@QEAA?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_K_K@std@@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_K_K@std@@@std@@@std@@@2@0@Z status=cleaned name=sub_1410b1de0 subsys=squirrel_vm
// @decomp va=0x1410b1f70 size=365 symbol=?erase@?$_Tree@V?$_Tmap_traits@_KUSimpleFn@OriginStlW5J@@U?$less@_K@std@@U?$OriginAlloc@U?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@std@@@2@$0A@@std@@@std@@QEAA?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@std@@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@std@@@std@@@std@@@2@0@Z status=cleaned name=sub_1410b1f70 subsys=squirrel_vm
// @decomp va=0x1410b20e0 size=179 symbol=?erase@?$_Tree@V?$_Tmap_traits@_KUSimpleFn@OriginStlW5J@@U?$less@_K@std@@U?$OriginAlloc@U?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@std@@@2@$0A@@std@@@std@@QEAA?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@std@@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_KUSimpleFn@OriginStlW5J@@@std@@@std@@@std@@@2@@Z status=cleaned name=sub_1410b20e0 subsys=squirrel_vm
