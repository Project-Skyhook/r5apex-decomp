// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /D_ITERATOR_DEBUG_LEVEL=0
// @decomp-flags /EHsc /GS /sdl /fp:precise /D_ITERATOR_DEBUG_LEVEL=0
// Origin SDK event queue pop helper (vscript).
#include "tier0/platform.h"
#include <map>
#include <mutex>

namespace OriginPopW5J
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

struct IRefObj
{
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

struct RefPtr
{
    IRefObj* ptr;
    RefPtr() : ptr(nullptr) {}
    RefPtr(const RefPtr& o) : ptr(o.ptr)
    {
        if (ptr)
            ptr->AddRef();
    }
    ~RefPtr()
    {
        if (ptr)
            ptr->Release();
    }
};

using MapU64Fn = std::map<u64, RefPtr, std::less<u64>, OriginAlloc<std::pair<const u64, RefPtr>>>;

struct EventMgr
{
    u8         pad00[0x18];
    MapU64Fn   pending;
    u8         pad28[0x18];
    std::mutex mtx;

    DECOMP_NOINLINE RefPtr PopEvent(u64 key)
    {
        std::lock_guard<std::mutex> lock(mtx);
        auto it = pending.find(key);
        if (it != pending.end())
        {
            RefPtr out = it->second;
            pending.erase(it);
            return out;
        }
        return RefPtr();
    }
};

extern "C"
{
    void KeepPop(EventMgr* m, RefPtr* out, u64 k) { ::new (out) RefPtr(m->PopEvent(k)); }
    void KeepErase(MapU64Fn* m, MapU64Fn::iterator a, MapU64Fn::iterator b) { m->erase(a, b); }
    void KeepEraseOne(MapU64Fn* m, MapU64Fn::iterator a) { m->erase(a); }
}
} // namespace OriginPopW5J

// @decomp va=0x1410a9220 size=275 symbol=?PopEvent@EventMgr@OriginPopW5J@@QEAA?AURefPtr@2@_K@Z status=cleaned name=sub_1410a9220 subsys=squirrel_vm
