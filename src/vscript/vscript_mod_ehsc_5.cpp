// Origin SDK: constructs an OriginEventMessage payload with type and name strings.
// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0
// @decomp-flags /EHsc /GS /sdl
#include "tier0/platform.h"
#include <string>

namespace OriginEventMessage
{
    extern "C" void* Alloc_1410E8660(size_t);
    extern "C" void Free_1410E8670(void*);

    template<typename T> struct Allocator
    {
        using value_type = T;
        size_t max_size() const noexcept { return 0xffffffffu / sizeof(T); }
        T* allocate(size_t n) { return static_cast<T*>(Alloc_1410E8660(n * sizeof(T))); }
        void deallocate(T* p, size_t) { Free_1410E8670(p); }
    };

    using String = std::basic_string<char, std::char_traits<char>, Allocator<char>>;

    struct Base
    {
        byte data[0x18];
        Base(); // 0x140c8d730
        ~Base();
    };
    struct Message : Base
    {
        String type;
        String name;
        String extra;
        unsigned flags;
        Message(const char*, const char*);
    };

    // @decomp va=0x1410b6210 symbol=??0Message@OriginEventMessage@@QEAA@PEBD0@Z status=cleaned name=OriginEventMessage::Message subsys=squirrel_vm
    Message::Message(const char* typeName, const char* msgName) : flags(0)
    {
        type = typeName;
        name = msgName;
    }
}
