// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from vscript_ops.cpp ---
namespace ag_u0 {
// Source Engine vscript container teardown helper (default /fp:fast).

struct ListNode
{
    ListNode* next;
    ListNode* prev;
    u64       a;
    u64       b;
};
static_assert(sizeof(ListNode) == 0x20, "ListNode size");

struct HashList
{
    u64       pad00;
    ListNode* head;    // +0x08
    u64       size;    // +0x10
    void*     buckets; // +0x18
    void*     end;     // +0x20
    void*     cap;     // +0x28
};

extern "C" void OpDeleteSized_14117fcf0(void* ptr, u64 size);
extern "C" __declspec(noreturn) void InvalidParam_1411babf4(void);

// Destroy a hash-list container by freeing its bucket vector and all linked list nodes including the sentinel head.
// @decomp va=0x14108dc00 symbol=HashList_Destroy_14108DC00 status=cleaned name=sub_14108dc00 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void HashList_Destroy_14108DC00(HashList* self)
{
    if (self->buckets)
    {
        u64 sz = (reinterpret_cast<u64>(self->cap) - reinterpret_cast<u64>(self->buckets)) & ~7ull;
        void* p = self->buckets;
        if (sz >= 0x1000)
        {
            const uintptr_t ptr_container = reinterpret_cast<uintptr_t*>(p)[-1];
            sz += 0x27;
            const uintptr_t back_shift = reinterpret_cast<uintptr_t>(p) - ptr_container;
            if (back_shift < 8 || back_shift > 0x27)
                InvalidParam_1411babf4();
            p = reinterpret_cast<void*>(ptr_container);
        }
        OpDeleteSized_14117fcf0(p, sz);
        self->buckets = nullptr;
        self->end = nullptr;
        self->cap = nullptr;
    }
    ListNode* head = self->head;
    ListNode* cur = head->next;
    head->next = head;
    self->head->prev = self->head;
    self->size = 0;
    head = self->head;
    while (cur != head)
    {
        ListNode* next = cur->next;
        OpDeleteSized_14117fcf0(cur, sizeof(ListNode));
        cur = next;
        head = self->head;
    }
    OpDeleteSized_14117fcf0(head, sizeof(ListNode));
}
} // namespace ag_u0

// --- Merged from vscript_ops_2.cpp ---
namespace ag_u1 {
// Source Engine: Squirrel lexer character advance helper.

struct SQLexer_W3A
{
    u8 pad00[0x38];
    u32 (*readFunc)(void* userPtr); // +0x38
    u8 pad40[0x10];
    void* userPtr;                  // +0x50
    u8 pad58[0x08];
    u8 curChar;                     // +0x60
};

extern "C" void SQLexer_Error_108b3c0(SQLexer_W3A* lex, const char* msg); // 0x14108b3c0

// Reads the next byte from the Squirrel lexer stream and raises an error on overflow.
// @decomp va=0x14108b3f0 symbol=SQLexer_NextChar status=cleaned name=sub_14108b3f0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQLexer_NextChar(SQLexer_W3A* lex)
{
    s32 ch = static_cast<s32>(lex->readFunc(lex->userPtr));
    if (ch > 0xff)
        SQLexer_Error_108b3c0(lex, "Invalid character");
    if (ch)
        lex->curChar = static_cast<u8>(ch);
    else
        lex->curChar = 0;
}
} // namespace ag_u1
