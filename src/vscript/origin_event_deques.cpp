// @decomp-flags /EHsc /d2FH4- /fp:precise /d2ssaopt-beforevect-
#include "tier0/platform.h"
#include <intrin.h>

extern void OriginFree_1410E8670(void*);
extern void Destroy_1410D1DE0(void*);
extern void Destroy_1410A7380(void*);
extern void Destroy_1410BBE30(void*);
extern void Destroy_1410D21A0(void*);
extern void Destroy_1410BBEC0(void*);
extern void Destroy_1410A7C40(void*);
extern void Destroy_1410D2140(void*);
extern void Destroy_1410A7A70(void*);
extern void Destroy_1410BC260(void*);
extern void Destroy_1410D1FD0(void*);

// Each block holds one event. The item destructor and allocator calls have
// separate noexcept boundaries within the container destructor.
struct EventDeque
{
    void* proxy;
    void** blocks;
    size_t capacity;
    size_t first;
    size_t count;
};

// @decomp va=0x1410bb0e0 symbol=DestroyEventDeque_1410BB0E0 status=cleaned name=sub_1410bb0e0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyEventDeque_1410BB0E0(EventDeque* self) noexcept
{
    while (size_t count = static_cast<volatile EventDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile EventDeque*>(self)->capacity - 1;
        u64 slot;
        _addcarry_u64(0, last & mask, 0, &slot);
        void* item = self->blocks[slot];
        [&]() noexcept { Destroy_1410D1DE0(item); }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [&]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [&]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [&]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}

// @decomp va=0x1410bb240 symbol=DestroyEventDeque_1410BB240 status=cleaned name=sub_1410bb240 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyEventDeque_1410BB240(EventDeque* self) noexcept
{
    while (size_t count = static_cast<volatile EventDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile EventDeque*>(self)->capacity - 1;
        u64 slot;
        _addcarry_u64(0, last & mask, 0, &slot);
        void* item = self->blocks[slot];
        [&]() noexcept { Destroy_1410A7380(item); }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [&]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [&]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [&]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}

// @decomp va=0x1410bb300 symbol=DestroyEventDeque_1410BB300 status=cleaned name=sub_1410bb300 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyEventDeque_1410BB300(EventDeque* self) noexcept
{
    while (size_t count = static_cast<volatile EventDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile EventDeque*>(self)->capacity - 1;
        u64 slot;
        _addcarry_u64(0, last & mask, 0, &slot);
        void* item = self->blocks[slot];
        [&]() noexcept { Destroy_1410BBE30(item); }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [&]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [&]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [&]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}

// @decomp va=0x1410bb3c0 symbol=DestroyEventDeque_1410BB3C0 status=cleaned name=sub_1410bb3c0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyEventDeque_1410BB3C0(EventDeque* self) noexcept
{
    while (size_t count = static_cast<volatile EventDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile EventDeque*>(self)->capacity - 1;
        u64 slot;
        _addcarry_u64(0, last & mask, 0, &slot);
        void* item = self->blocks[slot];
        [&]() noexcept { Destroy_1410D21A0(item); }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [&]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [&]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [&]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}

// @decomp va=0x1410bb480 symbol=DestroyEventDeque_1410BB480 status=cleaned name=sub_1410bb480 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyEventDeque_1410BB480(EventDeque* self) noexcept
{
    while (size_t count = static_cast<volatile EventDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile EventDeque*>(self)->capacity - 1;
        u64 slot;
        _addcarry_u64(0, last & mask, 0, &slot);
        void* item = self->blocks[slot];
        [&]() noexcept { Destroy_1410BBEC0(item); }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [&]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [&]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [&]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}

// @decomp va=0x1410bb540 symbol=DestroyEventDeque_1410BB540 status=cleaned name=sub_1410bb540 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyEventDeque_1410BB540(EventDeque* self) noexcept
{
    while (size_t count = static_cast<volatile EventDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile EventDeque*>(self)->capacity - 1;
        u64 slot;
        _addcarry_u64(0, last & mask, 0, &slot);
        void* item = self->blocks[slot];
        [&]() noexcept { Destroy_1410A7C40(item); }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [&]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [&]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [&]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}

// @decomp va=0x1410bb600 symbol=DestroyEventDeque_1410BB600 status=cleaned name=sub_1410bb600 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyEventDeque_1410BB600(EventDeque* self) noexcept
{
    while (size_t count = static_cast<volatile EventDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile EventDeque*>(self)->capacity - 1;
        u64 slot;
        _addcarry_u64(0, last & mask, 0, &slot);
        void* item = self->blocks[slot];
        [&]() noexcept { Destroy_1410D2140(item); }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [&]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [&]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [&]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}

// @decomp va=0x1410bb6c0 symbol=DestroyEventDeque_1410BB6C0 status=cleaned name=sub_1410bb6c0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyEventDeque_1410BB6C0(EventDeque* self) noexcept
{
    while (size_t count = static_cast<volatile EventDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile EventDeque*>(self)->capacity - 1;
        u64 slot;
        _addcarry_u64(0, last & mask, 0, &slot);
        void* item = self->blocks[slot];
        [&]() noexcept { Destroy_1410A7A70(item); }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [&]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [&]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [&]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}

// @decomp va=0x1410bb780 symbol=DestroyEventDeque_1410BB780 status=cleaned name=sub_1410bb780 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyEventDeque_1410BB780(EventDeque* self) noexcept
{
    while (size_t count = static_cast<volatile EventDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile EventDeque*>(self)->capacity - 1;
        u64 slot;
        _addcarry_u64(0, last & mask, 0, &slot);
        void* item = self->blocks[slot];
        [&]() noexcept { Destroy_1410BC260(item); }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [&]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [&]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [&]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}

// @decomp va=0x1410bb840 symbol=DestroyEventDeque_1410BB840 status=cleaned name=sub_1410bb840 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyEventDeque_1410BB840(EventDeque* self) noexcept
{
    while (size_t count = static_cast<volatile EventDeque*>(self)->count)
    {
        const size_t last = self->first + count - 1;
        const size_t mask = static_cast<volatile EventDeque*>(self)->capacity - 1;
        u64 slot;
        _addcarry_u64(0, last & mask, 0, &slot);
        void* item = self->blocks[slot];
        [&]() noexcept { Destroy_1410D1FD0(item); }();
        if (--self->count == 0)
            self->first = 0;
    }
    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [&]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [&]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [&]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}

// Trivial event payloads only require the deque bookkeeping and block release.
// @decomp va=0x1410bb1a0 symbol=DestroyEventDeque_1410BB1A0 status=cleaned name=sub_1410bb1a0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyEventDeque_1410BB1A0(EventDeque* self) noexcept
{
    size_t count = self->count;
    if (count)
    {
        do
        {
            _subborrow_u64(0, count, 1, &count);
            static_cast<volatile EventDeque*>(self)->count = count;
            if (count == 0)
                self->first = 0;
            // Preserve the separate count test at the end of each pop.
            _addcarry_u64(0, count, 0, &count);
        } while (count);
    }

    for (size_t i = self->capacity; i; )
    {
        void* block = self->blocks[--i];
        if (block)
            [&]() noexcept { OriginFree_1410E8670(block); }();
    }
    if (self->blocks)
        [&]() noexcept { OriginFree_1410E8670(self->blocks); }();
    self->capacity = 0;
    self->blocks = nullptr;
    [&]() noexcept { OriginFree_1410E8670(self->proxy); }();
    self->proxy = nullptr;
}
