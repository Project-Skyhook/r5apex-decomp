// Origin SDK: explicit OriginMessage::Message<Body> constructor instantiations.
// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0
// @decomp-flags /EHsc /GS /sdl
#include "tier0/platform.h"
#include <string>

namespace OriginMessage
{
    extern void* Alloc_1410E8660(size_t);
    extern void Free_1410E8670(void*);

    template<typename T> struct Allocator
    {
        using value_type = T;
        size_t max_size() const noexcept { return 0xffffffffu / sizeof(T); }
        T* allocate(size_t n) { return static_cast<T*>(Alloc_1410E8660(n * sizeof(T))); }
        void deallocate(T* p, size_t) { Free_1410E8670(p); }
    };

    using String = std::basic_string<char, std::char_traits<char>, Allocator<char>>;

    template<class Body>
    struct Message : Body
    {
        String type;
        String name;
        String extra;
        unsigned flags;

        Message(const char* typeName, const char* msgName) : flags(0)
        {
            type = typeName;
            name = msgName;
        }
    };

    struct Body_1410b6430
    {
        byte data[0x8];
        Body_1410b6430(); // 0x1401f8f80
    };

    // @decomp va=0x1410b6430 symbol=??0?$Message@UBody_1410b6430@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message01 subsys=squirrel_vm
    template Message<Body_1410b6430>::Message(const char*, const char*);

    struct Body_1410b6650
    {
        byte data[0x8];
        Body_1410b6650(); // 0x1401f8f90
    };

    // @decomp va=0x1410b6650 symbol=??0?$Message@UBody_1410b6650@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message02 subsys=squirrel_vm
    template Message<Body_1410b6650>::Message(const char*, const char*);

    struct Body_1410b6870
    {
        byte data[0x68];
        Body_1410b6870(); // 0x1410ea8a0
        ~Body_1410b6870();
    };

    // @decomp va=0x1410b6870 symbol=??0?$Message@UBody_1410b6870@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message03 subsys=squirrel_vm
    template Message<Body_1410b6870>::Message(const char*, const char*);

    struct Body_1410b6aa0
    {
        byte data[0x10];
        Body_1410b6aa0(); // 0x1410ea900
    };

    // @decomp va=0x1410b6aa0 symbol=??0?$Message@UBody_1410b6aa0@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message04 subsys=squirrel_vm
    template Message<Body_1410b6aa0>::Message(const char*, const char*);

    struct Body_1410b6cc0
    {
        byte data[0x68];
        Body_1410b6cc0(); // 0x1410ea910
        ~Body_1410b6cc0();
    };

    // @decomp va=0x1410b6cc0 symbol=??0?$Message@UBody_1410b6cc0@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message05 subsys=squirrel_vm
    template Message<Body_1410b6cc0>::Message(const char*, const char*);

    struct Body_1410b6ef0
    {
        byte data[0x18];
        Body_1410b6ef0(); // 0x140c8d730
        ~Body_1410b6ef0();
    };

    // @decomp va=0x1410b6ef0 symbol=??0?$Message@UBody_1410b6ef0@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message06 subsys=squirrel_vm
    template Message<Body_1410b6ef0>::Message(const char*, const char*);

    struct Body_1410b7110
    {
        byte data[0x110];
        Body_1410b7110(); // 0x1410ea960
        ~Body_1410b7110();
    };

    // @decomp va=0x1410b7110 symbol=??0?$Message@UBody_1410b7110@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message07 subsys=squirrel_vm
    template Message<Body_1410b7110>::Message(const char*, const char*);

    struct Body_1410b7340
    {
        byte data[0x40];
        Body_1410b7340(); // 0x1410eacd0
        ~Body_1410b7340();
    };

    // @decomp va=0x1410b7340 symbol=??0?$Message@UBody_1410b7340@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message08 subsys=squirrel_vm
    template Message<Body_1410b7340>::Message(const char*, const char*);

    struct Body_1410b7570
    {
        byte data[0x50];
        Body_1410b7570(); // 0x1410eaf90
        ~Body_1410b7570();
    };

    // @decomp va=0x1410b7570 symbol=??0?$Message@UBody_1410b7570@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message09 subsys=squirrel_vm
    template Message<Body_1410b7570>::Message(const char*, const char*);

    struct Body_1410b77a0
    {
        byte data[0x18];
        Body_1410b77a0(); // 0x140c8d730
        ~Body_1410b77a0();
    };

    // @decomp va=0x1410b77a0 symbol=??0?$Message@UBody_1410b77a0@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message10 subsys=squirrel_vm
    template Message<Body_1410b77a0>::Message(const char*, const char*);

    struct Body_1410b79c0
    {
        byte data[0x50];
        Body_1410b79c0(); // 0x1410eafe0
        ~Body_1410b79c0();
    };

    // @decomp va=0x1410b79c0 symbol=??0?$Message@UBody_1410b79c0@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message11 subsys=squirrel_vm
    template Message<Body_1410b79c0>::Message(const char*, const char*);

    struct Body_1410b7bf0
    {
        byte data[0x20];
        Body_1410b7bf0(); // 0x1410ea730
        ~Body_1410b7bf0();
    };

    // @decomp va=0x1410b7bf0 symbol=??0?$Message@UBody_1410b7bf0@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message12 subsys=squirrel_vm
    template Message<Body_1410b7bf0>::Message(const char*, const char*);

    struct Body_1410b7e10
    {
        byte data[0x8];
        Body_1410b7e10(); // 0x1410eb090
    };

    // @decomp va=0x1410b7e10 symbol=??0?$Message@UBody_1410b7e10@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message13 subsys=squirrel_vm
    template Message<Body_1410b7e10>::Message(const char*, const char*);

    struct Body_1410b8030
    {
        byte data[0x68];
        Body_1410b8030(); // 0x1410eb0a0
        ~Body_1410b8030();
    };

    // @decomp va=0x1410b8030 symbol=??0?$Message@UBody_1410b8030@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message14 subsys=squirrel_vm
    template Message<Body_1410b8030>::Message(const char*, const char*);

    struct Body_1410b8260
    {
        byte data[0x90];
        Body_1410b8260(); // 0x1410eb100
        ~Body_1410b8260();
    };

    // @decomp va=0x1410b8260 symbol=??0?$Message@UBody_1410b8260@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message15 subsys=squirrel_vm
    template Message<Body_1410b8260>::Message(const char*, const char*);

    struct Body_1410b8490
    {
        byte data[0x10];
        Body_1410b8490(); // 0x1410eb250
    };

    // @decomp va=0x1410b8490 symbol=??0?$Message@UBody_1410b8490@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message16 subsys=squirrel_vm
    template Message<Body_1410b8490>::Message(const char*, const char*);

    struct Body_1410b86b0
    {
        byte data[0x18];
        Body_1410b86b0(); // 0x140c8d730
        ~Body_1410b86b0();
    };

    // @decomp va=0x1410b86b0 symbol=??0?$Message@UBody_1410b86b0@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message17 subsys=squirrel_vm
    template Message<Body_1410b86b0>::Message(const char*, const char*);

    struct Body_1410b88d0
    {
        byte data[0x8];
        Body_1410b88d0(); // 0x140b37c50
    };

    // @decomp va=0x1410b88d0 symbol=??0?$Message@UBody_1410b88d0@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message18 subsys=squirrel_vm
    template Message<Body_1410b88d0>::Message(const char*, const char*);

    struct Body_1410b8af0
    {
        byte data[0x10];
        Body_1410b8af0(); // 0x1410eb510
    };

    // @decomp va=0x1410b8af0 symbol=??0?$Message@UBody_1410b8af0@OriginMessage@@@OriginMessage@@QEAA@PEBD0@Z status=cleaned name=OriginMessage::Message19 subsys=squirrel_vm
    template Message<Body_1410b8af0>::Message(const char*, const char*);
}
