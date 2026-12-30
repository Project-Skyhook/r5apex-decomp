#pragma once

#include "tier0/platform.h"
#include <string>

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

using OriginStr = std::basic_string<char, std::char_traits<char>, OriginAlloc<char>>;
}
