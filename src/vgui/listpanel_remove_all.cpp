// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utl_buffer_purge.h"

namespace
{
struct LinkedElemAny {
    void* elem;
    s32 prev;
    s32 next;
};

struct UtlLinkedAny {
    LinkedElemAny* m_Mem;
    s32 m_AllocCount;
    s32 m_GrowSize;
    s32 m_StartSize;
    s32 m_Pad;
    s32 m_Head;
    s32 m_Tail;
    s32 m_Free;
    s32 m_Count;
    s32 m_Pad2;
    s32 m_LastAlloc;
};

static FORCEINLINE void PurgeListAny(UtlLinkedAny* list) {
    if (list->m_LastAlloc == -1) {
        return;
    }
    s32 elem = list->m_Head;
    while (elem != -1) {
        LinkedElemAny* mem = list->m_Mem;
        s32 next = mem[elem].next;
        mem[elem].prev = elem;
        mem[elem].next = (next == -1) ? list->m_Free : next;
        elem = next;
    }
    if (list->m_Head != -1) {
        list->m_Free = list->m_Head;
    }
    list->m_Head = -1;
    list->m_Tail = -1;
    list->m_Count = 0;
}

static FORCEINLINE void** VT(void* p)
{
    return *reinterpret_cast<void** volatile*>(p);
}
}

extern "C" void TreeRemoveAll_1404B6360(u8* column);

namespace
{
struct ListKeyValuesSystem {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" void DestroyKeyValues_140473210(void*);
extern "C" void operator_delete_sized(void*, size_t);
extern "C" void* g_KeyValuesSystem_141F105C0;

struct ListRowMemory {
    void* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    void Purge() {
        if (m_nGrowSize >= 0) {
            if (m_pMemory) {
                IMemAlloc* pAlloc = g_pMemAlloc_14D40B538;
                void* pMem = m_pMemory;
                if (!pAlloc) {
                    pAlloc = CreateGlobalMemAlloc_140462930();
                    g_pMemAlloc_14D40B538 = pAlloc;
                    pMem = m_pMemory;
                }
                pAlloc->FreeImpl(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }

};
static __forceinline void DeleteKV(void* kv) {
    if (kv) {
        DestroyKeyValues_140473210(kv);
        reinterpret_cast<ListKeyValuesSystem*>(&g_KeyValuesSystem_141F105C0)->Free(kv);
    }
}
struct ListRow {
    void* m_pKV00;
    u64 pad08;
    void* m_pKV10;
    u8 pad18[0x18];
    ListRowMemory m_mem30;  // +0x30
    s32 m_nCount48;     // +0x48
    byte pad4C[0x14];
};
static DECOMP_NOINLINE void DeleteRow_1404B1430(void* unused, ListRow* obj) {
    if (!obj) {
        return;
    }
    DeleteKV(obj->m_pKV00);
    DeleteKV(obj->m_pKV10);
    obj->m_nCount48 = 0;
    obj->m_mem30.Purge();
    obj->m_mem30.Purge();
    operator_delete_sized(obj, sizeof(ListRow));
}

}

// @decomp va=0x1404b1850 size=306 status=cleaned symbol=ListPanel_RemoveAll_1404B1850
extern "C" DECOMP_NOINLINE void ListPanel_RemoveAll_1404B1850(u8* self) {
    for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x2C8); ++i) {
        u8 colIdx = (*reinterpret_cast<u8**>(self + 0x2B0))[i];
        u8* col = *reinterpret_cast<u8**>(self + 0x288) + static_cast<u64>(colIdx) * 0x78 + 0x30;
        TreeRemoveAll_1404B6360(col);
    }
    UtlLinkedAny* rows = reinterpret_cast<UtlLinkedAny*>(self + 0x2F8);
    s32 i = rows->m_Head;
    while (i != -1) {
        DeleteRow_1404B1430(self, static_cast<ListRow*>(rows->m_Mem[i].elem));
        i = rows->m_Mem[i].next;
    }
    PurgeListAny(rows);
    *reinterpret_cast<volatile s32*>(self + 0x348) = 0;

    reinterpret_cast<void (*)(void*)>(VT(self)[0x8F0 / 8])(self);
    reinterpret_cast<void (*)(void*, bool, s32)>(VT(self)[0x240 / 8])(self, false, 0);
}

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

struct Panel
{
    struct Methods
    {
        void* slots[37];
        void (*Destroy)(Panel*, int);
        void* other[48];
        void (*MarkForDeletion)(Panel*);
    }* methods;
};
struct Item
{
    ListRow* row;
    int prev, next;
};

struct Items
{
    BufferCleanup::Buffer storage;
    int head, tail, firstFree, count, allocated, last;
    Item* elements;

    FORCEINLINE Item& operator[](int i)
    {
        return static_cast<Item*>(storage.data)[i];
    }

    FORCEINLINE void RemoveAll()
    {
        if (last == -1)
            return;
        for (int i = head; i != -1;)
        {
            auto& item = (*this)[i];
            int next = (*this)[i].next;
            (*this)[i].prev = i;
            item.next = next == -1 ? firstFree : next;
            i = next;
        }
        if (head != -1)
            firstFree = head;
        head = tail = -1;
        count = 0;
    }
};
struct Column
{
    Panel* header;
    byte gap[0x10];
    Panel* dragger;
    byte extra[0x10];
    byte sortTree[0x40];
    byte prev, next;
};
struct Columns
{
    BufferCleanup::Buffer storage;
    byte head, tail, free, count, allocated, last;
    Column* elements;
    FORCEINLINE Column& operator[](byte i)
    {
        return static_cast<Column*>(storage.data)[i];
    }
};
struct Resource
{
    struct Table
    {
        void* slots[6];
        void (*Destroy)(Resource*, int);
    }* methods;
};
struct ListPanel
{
    struct Methods
    {
        void* slots[72];
        void (*Invalidate)(ListPanel*, bool, bool);
        void* rest[213];
        void (*Reset)(ListPanel*);
    }* methods;
    byte base[0x280];
    Columns columns;
    List order, history;
    void* sort;
    Items items;
    List visible;
    void* selection;
    Resource* menu;
    Panel* bar;
    byte pad[0x10];
    Panel* editor;
    unsigned state, flags;
    void* spare;
    List selected;
    byte reserved[0x48];
    void* images;
    Resource* context;
};
extern "C" ListPanel::Methods Methods_14137D0D0;
extern "C" void ClearColumns_1404B6560(Columns*);
extern "C" void DestroyImages_1404AFBB0(void*);
extern "C" void Panel_Destroy_1404C3050(ListPanel*);
}

// @decomp va=0x1404af610 symbol=ListPanel_Destroy_1404AF610 status=cleaned name=ListPanel_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_Destroy_1404AF610(ListPanel* self)
{
    self->methods = &Methods_14137D0D0;
    for (int i = 0; i < self->order.count; ++i)
    {
        byte index = static_cast<byte*>(self->order.storage.data)[i];
        TreeRemoveAll_1404B6360(self->columns[index].sortTree);
    }
    for (int i = self->items.head; i != -1; i = self->items[i].next)
        DeleteRow_1404B1430(self, self->items[i].row);
    self->items.RemoveAll();
    static_cast<volatile List&>(self->visible).count = 0;

    static_cast<volatile ListPanel*>(self)->methods->Reset(self);
    self->methods->Invalidate(self, false, false);
    byte first = self->columns.head;
    auto& columns = self->columns;
    for (byte i = first; i != 0xff; i = columns[i].next)
    {
        auto header = columns[i].header;
        header->methods->MarkForDeletion(header);
        auto dragger = self->columns[i].dragger;
        dragger->methods->MarkForDeletion(dragger);
    }
    ClearColumns_1404B6560(&columns);
    if (self->menu)
        self->menu->methods->Destroy(self->menu, 1);
    if (self->bar)
        self->bar->methods->Destroy(self->bar, 1);
    if (self->editor)
        self->editor->methods->Destroy(self->editor, 1);
    if ((self->flags & 0x40) && self->images)
        DestroyImages_1404AFBB0(self->images);
    if (self->context)
        self->context->methods->Destroy(self->context, 1);
    self->selected.Destroy();
    self->visible.Destroy();
    self->items.RemoveAll();
    BufferCleanup::Purge(self->items.storage);
    self->history.Destroy();
    self->order.Destroy();
    ClearColumns_1404B6560(&columns);
    BufferCleanup::Purge(columns.storage);
    Panel_Destroy_1404C3050(self);
}
