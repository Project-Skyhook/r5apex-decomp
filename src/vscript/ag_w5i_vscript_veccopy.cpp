// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /D_ITERATOR_DEBUG_LEVEL=0
// @decomp-flags /EHsc /GS /sdl /fp:precise /D_ITERATOR_DEBUG_LEVEL=0
// Origin SDK vector copy constructors (vscript).
#include "tier0/platform.h"
#include <vector>

namespace OriginVecCopy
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
    void deallocate(T* p, size_t) noexcept { OriginFree_1410E8670(p); }
    size_t max_size() const noexcept { return 0xffffffffu; }
    bool operator==(const OriginAlloc&) const noexcept { return true; }
    bool operator!=(const OriginAlloc&) const noexcept { return false; }
};

struct alignas(8) Rec58  { u8 b[0x58];  Rec58();  Rec58(const Rec58&);   ~Rec58();  };
struct alignas(8) RecB8  { u8 b[0xb8];  RecB8();  RecB8(const RecB8&);   ~RecB8();  };
struct alignas(8) RecF8  { u8 b[0xf8];  RecF8();  RecF8(const RecF8&);   ~RecF8();  };
struct alignas(8) Rec138 { u8 b[0x138]; Rec138(); Rec138(const Rec138&); ~Rec138(); };
struct alignas(8) Rec88  { u8 b[0x88];  Rec88();  Rec88(const Rec88&);   ~Rec88();  };
} // namespace OriginVecCopy

using Vec58  = std::vector<OriginVecCopy::Rec58,  OriginVecCopy::OriginAlloc<OriginVecCopy::Rec58>>;
using VecB8  = std::vector<OriginVecCopy::RecB8,  OriginVecCopy::OriginAlloc<OriginVecCopy::RecB8>>;
using VecF8  = std::vector<OriginVecCopy::RecF8,  OriginVecCopy::OriginAlloc<OriginVecCopy::RecF8>>;
using Vec138 = std::vector<OriginVecCopy::Rec138, OriginVecCopy::OriginAlloc<OriginVecCopy::Rec138>>;
using Vec88  = std::vector<OriginVecCopy::Rec88,  OriginVecCopy::OriginAlloc<OriginVecCopy::Rec88>>;

// @decomp va=0x1410b8d50 size=199 symbol=??0?$vector@URec58@OriginVecCopy@@U?$OriginAlloc@URec58@OriginVecCopy@@@2@@std@@QEAA@AEBV01@@Z status=cleaned name=sub_1410b8d50 subsys=squirrel_vm
extern "C" void* MakeVec58(void* dst, const Vec58& src) { return ::new (dst) Vec58(src); }
// @decomp va=0x1410b8e20 size=205 symbol=??0?$vector@URecB8@OriginVecCopy@@U?$OriginAlloc@URecB8@OriginVecCopy@@@2@@std@@QEAA@AEBV01@@Z status=cleaned name=sub_1410b8e20 subsys=squirrel_vm
extern "C" void* MakeVecB8(void* dst, const VecB8& src) { return ::new (dst) VecB8(src); }
// @decomp va=0x1410b8ef0 size=205 symbol=??0?$vector@URecF8@OriginVecCopy@@U?$OriginAlloc@URecF8@OriginVecCopy@@@2@@std@@QEAA@AEBV01@@Z status=cleaned name=sub_1410b8ef0 subsys=squirrel_vm
extern "C" void* MakeVecF8(void* dst, const VecF8& src) { return ::new (dst) VecF8(src); }
// @decomp va=0x1410b8fc0 size=202 symbol=??0?$vector@URec138@OriginVecCopy@@U?$OriginAlloc@URec138@OriginVecCopy@@@2@@std@@QEAA@AEBV01@@Z status=cleaned name=sub_1410b8fc0 subsys=squirrel_vm
extern "C" void* MakeVec138(void* dst, const Vec138& src) { return ::new (dst) Vec138(src); }
// @decomp va=0x1410b9090 size=202 symbol=??0?$vector@URec88@OriginVecCopy@@U?$OriginAlloc@URec88@OriginVecCopy@@@2@@std@@QEAA@AEBV01@@Z status=cleaned name=sub_1410b9090 subsys=squirrel_vm
extern "C" void* MakeVec88(void* dst, const Vec88& src) { return ::new (dst) Vec88(src); }
