// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /D_ITERATOR_DEBUG_LEVEL=0
// @decomp-flags /EHsc /GS /sdl /fp:precise /D_ITERATOR_DEBUG_LEVEL=0
// Origin SDK worker shutdown and destructor (squirrel_vm).
#include "tier0/platform.h"
#include <atomic>
#include <condition_variable>
#include <map>
#include <mutex>
#include <string>
#include <thread>

namespace OriginSdkW5K
{
extern void* OriginAlloc_1410E8660(size_t);
extern void  OriginFree_1410E8670(void*);
extern void  OriginCleanup_1410E8690();
extern void  OriginConnDtor_1410E8900(void* conn);
extern void  OriginSubE0Init_1410F9860(void* p);
extern void  OriginSubE0Dtor_1410F93C0(void* p);
extern void  OriginSSOVecDtor_1410A7860(void* p);
extern void  OriginStrDeqDtor_1410A7680(void* p);
extern void  OriginFnDeqTidy_1410B1C00(void* p);

extern void* g_primarySDK; // 0x14289f880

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

struct DeqStrRaw
{
    void*  proxy;
    void** map;
    size_t mapsize;
    size_t myoff;
    size_t mysize;
    ~DeqStrRaw() { OriginStrDeqDtor_1410A7680(this); }
};

struct DeqFnRaw
{
    void** map;
    size_t mapsize;
    size_t myoff;
    size_t mysize;
    size_t pad;
    ~DeqFnRaw()
    {
        OriginFnDeqTidy_1410B1C00(this);
        OriginFree_1410E8670(map);
        map = nullptr;
    }
};

using MapU64 = std::map<u64, u64, std::less<u64>, OriginAlloc<std::pair<const u64, u64>>>;
using MapFn  = std::map<u64, SimpleFn, std::less<u64>, OriginAlloc<std::pair<const u64, SimpleFn>>>;

struct SubE0
{
    u8 data[0xd0];
    ~SubE0() { OriginSubE0Dtor_1410F93C0(this); }
};

struct Conn
{
    u8 data[0x68];
    union { std::mutex mtx218; u8 mtxRaw[0x50]; };
    union { std::condition_variable cv268; u8 cvRaw[0x48]; };
    u8 pad2B0[0x40];
    Conn() {}
    ~Conn() { OriginConnDtor_1410E8900(this); }
};

struct UserHolder
{
    u8* ptr;
    ~UserHolder() { OriginSSOVecDtor_1410A7860(this); }
};

struct OriginSDK
{
    s32               refCount;   // +0x00
    u8                pad04[0x04];
    MapU64            mapS64;     // +0x08
    MapFn             mapPending; // +0x18
    std::thread       worker;     // +0x28
    std::atomic<bool> stop;       // +0x38
    u8                pad39[0x07];
    std::mutex        mtx40;      // +0x40
    std::mutex        mtx90;      // +0x90
    SubE0             subE0;      // +0xe0
    Conn              conn;       // +0x1b0
    DeqStrRaw         deq2F0;     // +0x2f0
    DeqStrRaw         deq318;     // +0x318
    DeqFnRaw          deq340;     // +0x340
    u8                pad368[0x108];
    OriginStr         str470;     // +0x470
    OriginStr         str490;     // +0x490
    u8                pad4B0[0x10];
    UserHolder        userObj;    // +0x4c0
    u8                tail4C8[0x10];

    DECOMP_NOINLINE void StopWorker()
    {
        if (worker.joinable())
        {
            {
                std::lock_guard<std::mutex> lock(conn.mtx218);
                stop.exchange(true);
            }
            conn.cv268.notify_all();
            worker.join();
        }
    }

    DECOMP_NOINLINE ~OriginSDK()
    {
        StopWorker();
        OriginSubE0Init_1410F9860(&subE0);
        g_primarySDK = nullptr;
        OriginCleanup_1410E8690();
    }
};

extern "C"
{
    void KeepStop(OriginSDK* s) { s->StopWorker(); }
    void KeepDtor(OriginSDK* s) { s->~OriginSDK(); }
}
} // namespace OriginSdkW5K

// @decomp va=0x1410b0140 size=217 symbol=?StopWorker@OriginSDK@OriginSdkW5K@@QEAAXXZ status=cleaned name=sub_1410b0140 subsys=squirrel_vm
// @decomp va=0x1410a7d40 size=381 symbol=??1OriginSDK@OriginSdkW5K@@QEAA@XZ status=cleaned name=sub_1410a7d40 subsys=squirrel_vm
