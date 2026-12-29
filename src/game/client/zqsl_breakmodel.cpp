// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct BreakModel { byte data[0x428]; };
struct Handler
{
    void* methods;
    int type;
    float scale;
    byte reserved[8];
};
struct Parser
{
    struct Methods
    {
        void* pad;
        const unsigned char* (*Name)(Parser*);
        bool (*Finished)(Parser*);
        void* pad2[4];
        void (*Read)(Parser*, BreakModel*, Handler*);
        void (*Skip)(Parser*);
    }* methods;
};
struct Physics
{
    struct Methods
    {
        void* pad[15];
        Parser* (*Create)(Physics*, const char*);
        void* pad2;
        void (*Destroy)(Physics*, Parser*);
    }* methods;
};
extern "C" Physics* g_Physics_14171F270;
extern "C" void* g_BreakHandler_1414F21B8[];
template<class T>
struct List
{
    T* memory;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual void* Reallocate(void* memory, size_t size) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE Allocator* GetMemory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

template<class T>
static FORCEINLINE void Grow(List<T>& list, s64 amount)
{
    if (list.growSize < 0)
        return;

    s64 requested = amount + list.capacity;
    s64 capacity = list.capacity;

    if (list.growSize)
    {
        capacity = requested - 1;
        u64 result;
        _addcarry_u64(0, list.growSize - capacity % list.growSize, capacity, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        if (capacity < requested)
        {
            do { capacity *= 2; } while (capacity < requested);
            _ReadWriteBarrier();
        }
    }
    if (capacity < requested)
    {
        if (!capacity && requested <= -1)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }
    list.capacity = capacity;

    T*& storage = list.memory;
    if (storage)
    {
        list.memory = (T*)GetMemory()->Reallocate(storage, list.capacity * sizeof(T));
    }
    else
    {
        size_t size = capacity * sizeof(T);
        list.memory = (T*)GetMemory()->Allocate(size);
    }
}

static FORCEINLINE const unsigned char* Cursor(const unsigned char* text)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)text)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareName(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            rhs = Cursor(rhs);
            if (!right)
                return left;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs += 2;
        rhs += 2;
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            rhs = Cursor(rhs);
            if (!right)
                return left;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x1408821c0 symbol=ParseBreakModels_1408821C0 status=cleaned name=ParseBreakModels subsys=client_entities
extern "C" DECOMP_NOINLINE void ParseBreakModels_1408821C0(List<BreakModel>* list, float scale, int type, const char* text)
{
    Parser* parser = g_Physics_14171F270->methods->Create(g_Physics_14171F270, text);
    while (!parser->methods->Finished(parser))
    {
        Handler handler;
        handler.methods = g_BreakHandler_1414F21B8;
        handler.type = type;
        handler.scale = scale;
        auto name = parser->methods->Name(parser);
        _ReadWriteBarrier();
        if (!CompareName(reinterpret_cast<const unsigned char*>("break"), name))
        {
            int index = list->count;
            s64 amount = index + 1 - list->capacity;
            if (amount > 0)
                Grow(*list, amount);
            ++list->count;
            parser->methods->Read(parser, &list->memory[index], &handler);
        }
        else
            parser->methods->Skip(parser);
    }
    g_Physics_14171F270->methods->Destroy(g_Physics_14171F270, parser);
}
