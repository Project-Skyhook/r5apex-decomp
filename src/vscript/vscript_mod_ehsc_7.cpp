// Origin SDK: erases a range of references from an internal deque.
// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /D_ITERATOR_DEBUG_LEVEL=0
// @decomp-flags /EHsc /GS /sdl /D_ITERATOR_DEBUG_LEVEL=1
#define _SCL_SECURE_INVALID_PARAMETER(expr) ((void)0)
#include "tier0/platform.h"
#include <intrin.h>
#include <deque>
#include <algorithm>

namespace OriginReorder
{
    struct Object
    {
        virtual void destroy();
        virtual void addRef();
        virtual void release();
    };
    struct Reference
    {
        Object* ptr;
        ~Reference() { if (ptr) ptr->release(); }
        Reference& operator=(const Reference& rhs)
        {
            if (ptr)
                ptr->release();
            ptr = rhs.ptr;
            if (ptr)
                ptr->addRef();
            return *this;
        }
    };
}

template<>
inline size_t std::_Deque_val<std::_Deque_simple_types<OriginReorder::Reference>>::_Getblock(size_t index) const
{
    size_t mask = _Mapsize - 1;
    return _mm_cvtsi128_si64(_mm_cvtsi64_si128(mask)) & (index >> 1);
}

using Queue = std::deque<OriginReorder::Reference>;
using Iterator = Queue::iterator;
template<> Iterator std::move(Iterator, Iterator, Iterator);
template<> Iterator std::move_backward(Iterator, Iterator, Iterator);
// @decomp va=0x1410b21a0 symbol=?erase@?$deque@UReference@OriginReorder@@V?$allocator@UReference@OriginReorder@@@std@@@std@@QEAA?AV?$_Deque_iterator@V?$_Deque_val@U?$_Deque_simple_types@UReference@OriginReorder@@@std@@@std@@@2@V?$_Deque_const_iterator@V?$_Deque_val@U?$_Deque_simple_types@UReference@OriginReorder@@@std@@@std@@@2@0@Z status=cleaned name=OriginEraseRefs subsys=squirrel_vm
template Queue::iterator Queue::erase(Queue::const_iterator, Queue::const_iterator);
