// Origin SDK: implements OriginGrowQueue, OriginGrowTextQueue.
// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /D_ITERATOR_DEBUG_LEVEL=0
// @decomp-flags /EHsc /GS /sdl /D_ITERATOR_DEBUG_LEVEL=1
#include "tier0/platform.h"
#include <deque>
namespace OriginGrow
{
    extern void* Allocate_1410E8660(size_t);
    extern void Free_1410E8670(void*);

    template<class T>
    struct Alloc
    {
        using value_type = T;
        Alloc() = default;
        template<class U> Alloc(const Alloc<U>&) {}
        T* allocate(size_t n) { return static_cast<T*>(Allocate_1410E8660(n * sizeof(T))); }
        void deallocate(T* p, size_t) { Free_1410E8670(p); }
        size_t max_size() const { return 0xffffffffu; }
        void construct(T* p, const T& value) { ::new (p) T(value); }
        void destroy(T* p) { p->~T(); }
    };

    using Queue = std::deque<u64, Alloc<u64>>;
    // @decomp va=0x1410b1890 symbol=?_Growmap@?$deque@_KU?$Alloc@_K@OriginGrow@@@std@@IEAAX_K@Z status=cleaned name=OriginGrowQueue subsys=squirrel_vm
    extern "C" void OriginQueuePush(Queue* queue, u64 value)
    {
        queue->push_back(value);
    }

    struct Text
    {
        char local[16];
        size_t length, capacity;
    };
    using TextQueue = std::deque<Text, Alloc<Text>>;
    // @decomp va=0x1410b1a50 symbol=?_Growmap@?$deque@UText@OriginGrow@@U?$Alloc@UText@OriginGrow@@@2@@std@@IEAAX_K@Z status=cleaned name=OriginGrowTextQueue subsys=squirrel_vm
    extern "C" void OriginTextPush(TextQueue* queue, const Text& value)
    {
        queue->push_back(value);
    }
}
