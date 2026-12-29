// @decomp-ltcg
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
    byte pad90[0x50];
    SQObject root;
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

struct StringEntry { SQSharedState* state; SQString* string; SQObject obj; };
FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr, StringEntry& entry)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);

    entry.state = ss;
    entry.string = str;
    auto& obj = entry.obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    entry.string->m_pSharedState = entry.state;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

struct Script {
    void* methods;
    SQVM* vm;
    byte gap[0x28];
    int context;
};
struct Hud {
    void *head;
    s64 id;
    void* current;
    byte elements[0xfa00];
    int size;
    Script* script;
    int ui;
    void* data;
    s64 capacity, grow;
    int count;

    FORCEINLINE static void* operator new(size_t n) { return Memory()->Allocate(n); }
    FORCEINLINE Hud() {
        data = nullptr;
        capacity = 0;
        grow = 0;
        count = 0;
        head = nullptr;
        id = -1;
        script = nullptr;
        ui = 0;
        size = 0;
        current = nullptr;
    }
};
struct Context {
    byte pad[0x330];
    Hud* hud;
};
struct Handle {
    void* volatile value;
    int reserved;
    volatile unsigned type;
};
struct Layer {
    int count;
    u64 state;
    byte pad[0x1af40];
};
extern "C" Script* script_14D4D9700;
extern "C" Context* context_1693C2A98;
extern "C" byte descriptor_1423376F0[];
extern "C" void* Create_141056680(Script*, void*, Hud*, int);
extern "C" void Push_141059660(Script*, Handle*);
extern "C" Layer layers_1656057E8[8];
extern "C" int counter_165600FC0;
extern "C" int active_1656057D0[3];
extern "C" int timer_1656037C8[2];
extern "C" void* state_1656DD268;
extern "C" int last_1656DD2B0[2];
extern "C" byte pool_1656DD2B8[4096];
extern "C" int frame_14D4DCFF8;

static FORCEINLINE void Pop(SQVM* vm)
{
    auto top = vm->m_nTop - 1;
    vm->m_nTop = top;
    auto& value = vm->m_pStack[top];
    auto type = value.m_Type;
    value.m_Type = 0x1000001;
    value.m_Pad04 = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000))) {
        auto old = value.m_pRef;
        value.m_pRef = nullptr;
        if (!--old->m_nRefCount)
            old->Release();
    } else
        value.m_pRef = nullptr;
}
}

// @decomp va=0x14099b780 symbol=Hud_Init_14099B780 status=cleaned name=Hud::InitScript subsys=hud_and_rui
extern "C" void Hud_Init_14099B780()
{
    auto script = script_14D4D9700;
    auto hud = new Hud;
    struct Frame
    {
        StringEntry entry;
        Handle handle;
    } frame;
    Handle& handle = frame.handle;
    StringEntry& entry = frame.entry;
    handle.type = 0x230000;
    auto context = context_1693C2A98;
    context->hud = hud;
    context->hud->script = script;
    context->hud->ui = script->context == 2;
    handle.value = Create_141056680(script, descriptor_1423376F0, context->hud, 0xa008000);
    PushObj(script->vm, script->vm->root);
    PushStringInline(script->vm, "Hud", entry);
    u64 address;
    _addcarry_u64(0, u64(&handle), 0, &address);
    Push_141059660(script, reinterpret_cast<Handle*>(address));
    SQ_NewSlot_141064250(script->vm, -3);
    Pop(script->vm);

    layers_1656057E8[0].count = 0;
    layers_1656057E8[0].state = 0;
    layers_1656057E8[1].count = 0;
    layers_1656057E8[1].state = 0;
    layers_1656057E8[2].count = 0;
    layers_1656057E8[2].state = 0;
    layers_1656057E8[3].count = 0;
    layers_1656057E8[3].state = 0;
    layers_1656057E8[4].count = 0;
    layers_1656057E8[4].state = 0;
    layers_1656057E8[5].count = 0;
    layers_1656057E8[5].state = 0;
    layers_1656057E8[6].count = 0;
    layers_1656057E8[6].state = 0;
    layers_1656057E8[7].count = 0;
    layers_1656057E8[7].state = 0;

    counter_165600FC0 = 0;
    active_1656057D0[1] = active_1656057D0[2] = 0;
    timer_1656037C8[0] = timer_1656037C8[1] = 0;
    active_1656057D0[0] = 0;
    state_1656DD268 = nullptr;
    last_1656DD2B0[0] = last_1656DD2B0[1] = 0;
    memset(pool_1656DD2B8, 0, sizeof(pool_1656DD2B8));
    frame_14D4DCFF8 = 0;
}
