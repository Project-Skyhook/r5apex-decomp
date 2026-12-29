// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /D_ITERATOR_DEBUG_LEVEL=0
// @decomp-flags /EHsc /GS /sdl /fp:precise /D_ITERATOR_DEBUG_LEVEL=0
// Origin SDK event manager, map lookup, and dispatch queue helpers (vscript).
#include "tier0/platform.h"
#include <deque>
#include <map>
#include <mutex>

namespace OriginEventsW5J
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
    virtual u32  GetType() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void Run() = 0;
};

struct RefPtr
{
    IRefObj* ptr;
    RefPtr() : ptr(nullptr) {}
    RefPtr(IRefObj* p) : ptr(p)
    {
        if (ptr)
            ptr->AddRef();
    }
    RefPtr(const RefPtr& o) : ptr(o.ptr)
    {
        if (ptr)
            ptr->AddRef();
    }
    RefPtr(RefPtr&& o) noexcept : ptr(o.ptr) { o.ptr = nullptr; }
    RefPtr& operator=(const RefPtr& o)
    {
        if (o.ptr)
            o.ptr->AddRef();
        if (ptr)
            ptr->Release();
        ptr = o.ptr;
        return *this;
    }
    RefPtr& operator=(IRefObj* p)
    {
        if (ptr)
            ptr->Release();
        ptr = p;
        if (ptr)
            ptr->AddRef();
        return *this;
    }
    ~RefPtr()
    {
        if (ptr)
            ptr->Release();
    }
    operator bool() const { return ptr != nullptr; }
    IRefObj* operator->() const { return ptr; }
};

struct Val24
{
    s32   kind;
    u32   pad04;
    s64   id;
    void* obj;
};

using MapS64Val = std::map<s64, Val24, std::less<s64>, OriginAlloc<std::pair<const s64, Val24>>>;
using MapS64U64 = std::map<s64, u64, std::less<s64>, OriginAlloc<std::pair<const s64, u64>>>;
using MapU64Fn  = std::map<u64, RefPtr, std::less<u64>, OriginAlloc<std::pair<const u64, RefPtr>>>;
using DeqFn     = std::deque<RefPtr, OriginAlloc<RefPtr>>;

struct MapHolder
{
    void*     pad00;
    MapS64U64 m;

    DECOMP_NOINLINE bool Contains(s64 k) const
    {
        return m.find(k) != m.end();
    }
};

struct EventMgr
{
    u8         pad00[0x08];
    MapS64Val  mapS64;   // +0x08
    MapU64Fn   pending;  // +0x18
    u8         pad28[0x18];
    std::mutex mtx;      // +0x40

    DECOMP_NOINLINE RefPtr FindEvent(u64 key)
    {
        std::lock_guard<std::mutex> lock(mtx);
        auto it = pending.find(key);
        if (it != pending.end())
            return it->second;
        it = pending.find(key & 0xffffffff00000000ull);
        if (it != pending.end())
            return it->second;
        return RefPtr();
    }

    DECOMP_NOINLINE u64 RegisterEvent(IRefObj* ev, u64 key)
    {
        std::lock_guard<std::mutex> lock(mtx);
        u32 t = ev->GetType();
        if (!key)
            key = static_cast<u64>(t) << 32;
        u64 k = key;
        pending[k] = ev;
        return k;
    }

    DECOMP_NOINLINE s64 RegisterS64(s32 kind, IRefObj* obj)
    {
        Val24 v;
        v.obj = nullptr;
        v.kind = kind;
        v.id = reinterpret_cast<s64>(obj);
        std::lock_guard<std::mutex> lock(mtx);
        mapS64[v.id] = v;
        if (kind == 2)
            obj->AddRef();
        return v.id;
    }
};

struct DispatchQueue
{
    u8         pad00[0x218];
    std::mutex mtx;   // +0x218
    u8         pad268[0xd8];
    DeqFn      queue; // +0x340

    DECOMP_NOINLINE void Drain()
    {
        while (queue.size() > 0)
        {
            RefPtr item;
            {
                std::lock_guard<std::mutex> lock(mtx);
                if (queue.size() > 0)
                {
                    item.ptr = queue.front().ptr;
                    if (item.ptr)
                        item.ptr->AddRef();
                    queue.pop_front();
                }
            }
            if (item)
                item->Run();
        }
    }
};

extern "C"
{
    bool KeepContains(const MapHolder* h, s64 k) { return h->Contains(k); }
    void KeepFind(EventMgr* m, RefPtr* out, u64 k) { ::new (out) RefPtr(m->FindEvent(k)); }
    u64  KeepReg(EventMgr* m, IRefObj* ev, u64 k) { return m->RegisterEvent(ev, k); }
    s64  KeepRegS64(EventMgr* m, s32 kind, IRefObj* obj) { return m->RegisterS64(kind, obj); }
    void KeepDrain(DispatchQueue* q) { q->Drain(); }
}
} // namespace OriginEventsW5J

// @decomp va=0x1410aee50 size=64 symbol=?Contains@MapHolder@OriginEventsW5J@@QEBA_N_J@Z status=cleaned name=sub_1410aee50 subsys=squirrel_vm
// @decomp va=0x1410af130 size=343 symbol=?FindEvent@EventMgr@OriginEventsW5J@@QEAA?AURefPtr@2@_K@Z status=cleaned name=sub_1410af130 subsys=squirrel_vm
// @decomp va=0x1410af2f0 size=319 symbol=?RegisterEvent@EventMgr@OriginEventsW5J@@QEAA_KPEAUIRefObj@2@_K@Z status=cleaned name=sub_1410af2f0 subsys=squirrel_vm
// @decomp va=0x1410af430 size=316 symbol=?RegisterS64@EventMgr@OriginEventsW5J@@QEAA_JHPEAUIRefObj@2@@Z status=cleaned name=sub_1410af430 subsys=squirrel_vm
// @decomp va=0x1410a9790 size=340 symbol=?Drain@DispatchQueue@OriginEventsW5J@@QEAAXXZ status=cleaned name=sub_1410a9790 subsys=squirrel_vm
