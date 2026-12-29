// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Lock
{
    u64 state;
    FORCEINLINE Lock();
    FORCEINLINE ~Lock();
};
struct SmallString { char* value; char initial; };
struct WideString { wchar_t* value; wchar_t initial; };
struct LocaleInfo
{
    Lock lock;
    SmallString dates, times;
    WideString wideDates, wideTimes;
    SmallString oldName, newName;
};
struct Conversion { int data[11]; };
struct Facet
{
    void** methods;
    int references, pad;
    Conversion conversion;
    FORCEINLINE static void* operator new(size_t bytes, Allocator* memory)
    {
        if (!memory)
            g_Allocator_14D40B538 = memory = CreateAllocator_140462930();
        return memory->Allocate(bytes);
    }
    FORCEINLINE Facet();
};
struct Locale
{
    struct Methods
    {
        void (*Destroy)(Locale*, int);
        void (*AddRef)(Locale*);
        Locale* (*Release)(Locale*);
    }* methods;
    byte pad[0x18];
    int category;
    SmallString name;
};

struct State { unsigned long wc; u16 pendingByte, state; };
struct Converter
{
    void** methods;
    Facet* facet;
    byte gap[8];
    Locale* locale;
    char text[16];
    size_t size, capacity;
    wchar_t wide[8];
    size_t wideSize, wideCapacity;
    State state;
    bool hasState, hasText, hasWide;
    size_t count;
};

extern "C"
{
    extern void* g_ConverterMethods_14135FEA8[];
    extern void* g_BaseMethods_1412E8538[];
    extern void* g_FacetMethods_14135FEB8[];
    extern size_t g_FacetId_1428B1D80;
    extern int g_NextId_1428B1D38;
    void Enter_1411595C8(Lock*, int);
    void Leave_141159648(Lock*);
    Locale* Current_14115F468(bool);
    Locale* Clone_14115F670(Locale*);
    void Add_14115CD64(Locale*, Facet*, size_t);
    void InitInfo_14115F5E8(LocaleInfo*, const char*);
    void FreeInfo_14115F654(LocaleInfo*);
    Conversion* ReadConversion_14115F7A4(Conversion*);
    void sub_140402db0(void**);
}

FORCEINLINE Lock::Lock() { Enter_1411595C8(this, 0); }
FORCEINLINE Lock::~Lock() { Leave_141159648(this); }

static FORCEINLINE void Release(WideString& slot)
{
    if (wchar_t* data = slot.value)
        Memory()->Free(data);
    slot.value = nullptr;
}
static FORCEINLINE void Release(SmallString& slot)
{
    sub_140402db0(reinterpret_cast<void**>(&slot));
}
static FORCEINLINE void InitFacet(Facet* facet)
{
    facet->references = 0;
    facet->methods = g_BaseMethods_1412E8538;
    LocaleInfo info;
    info.dates.value = nullptr;
    info.dates.initial = 0;
    info.times.value = nullptr;
    info.times.initial = 0;
    info.wideDates.value = nullptr;
    info.wideDates.initial = 0;
    info.wideTimes.value = nullptr;
    info.wideTimes.initial = 0;
    info.oldName.value = nullptr;
    info.oldName.initial = 0;
    info.newName.value = nullptr;
    info.newName.initial = 0;
    InitInfo_14115F5E8(&info, "C");
    Conversion temp;
    facet->conversion = *ReadConversion_14115F7A4(&temp);
    FreeInfo_14115F654(&info);
    Release(info.newName);
    Release(info.oldName);
    Release(info.wideTimes);
    Release(info.wideDates);
    Release(info.times);
    Release(info.dates);
}

FORCEINLINE Facet::Facet()
{
    InitFacet(this);
    methods = g_FacetMethods_14135FEB8;
}

static FORCEINLINE void Release(Locale* locale)
{
    if (Locale* last = locale->methods->Release(locale))
        last->methods->Destroy(last, 1);
}
}

// @decomp va=0x140402580 symbol=InitConverter_140402580 status=cleaned name=InitWideStringConverter subsys=rendering
extern "C" DECOMP_NOINLINE Converter* InitConverter_140402580(Converter* self)
{
    self->methods = g_ConverterMethods_14135FEA8;
    self->locale = Current_14115F468(true);
    _ReadWriteBarrier();
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    _ReadWriteBarrier();
    Allocator* memory = g_Allocator_14D40B538;

    self->size = zero;
    self->capacity = 15;
    self->text[0] = 0;
    self->wideSize = 0;
    self->wideCapacity = 7;
    self->wide[0] = 0;
    self->hasState = false;
    self->hasText = false;
    self->hasWide = false;
    Facet* facet = new (memory) Facet;
    self->state = {};
    self->facet = facet;
    Locale* locale = Clone_14115F670(self->locale);
    if (facet)
    {
        if (!g_FacetId_1428B1D80)
        {
            Lock guard;
            if (!g_FacetId_1428B1D80)
                g_FacetId_1428B1D80 = ++g_NextId_1428B1D38;
        }
        Add_14115CD64(locale, facet, g_FacetId_1428B1D80);
        locale->category = 0;
        const char* wildcard = "*";
        if (locale->name.value != wildcard)
        {
            Release(locale->name);
            const char* end = wildcard;
            while (*++end) {}
            size_t bytes = end - wildcard + 1;
            locale->name.value = static_cast<char*>(Memory()->Allocate(bytes));
            if (locale->name.value)
                memcpy(locale->name.value, wildcard, bytes);
        }
    }
    if (self->locale != locale)
    {
        Release(self->locale);
        self->locale = locale;
        locale->methods->AddRef(locale);
    }
    if (locale)
        Release(locale);
    self->count = 0;
    return self;
}
