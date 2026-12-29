// Server collect random entities.
#include <algorithm>
#include <random>
#include "vscript/script_instance.h"

namespace ScriptEntityList
{
using namespace ScriptBinding;
struct EntityList
{
    u8** items;
    u8 reserved[16];
    int count;
};

extern "C" EntityList g_candidates_165C4EBD0;

struct RandomStream
{
    struct Methods
    {
        void* reserved[3];
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};
extern "C" RandomStream g_random_14241D000;
struct AscendingB10
{
    AscendingB10() {}
    bool operator()(const u8* a, const u8* b) const
    {
        return *reinterpret_cast<const float*>(a + 0xb10) < *reinterpret_cast<const float*>(b + 0xb10);
    }
};

extern "C" void Sort_140D27910(u8**, u8**, ptrdiff_t, AscendingB10);
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void Append(VM* vm, u8* entity)
{
    Value* instance = GetInstance_140B5EB70(entity);
    if (!instance)
        return;
    Value value = *instance;
    RefCounted* object = value.object;
    u32 refs = value.type & 0x08000000;
    if (refs)
        ++object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    if (refs)
        ++object->refs;
    ReplaceSlot(*reinterpret_cast<Value*>(address), value);
    if (refs)
    {
        _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
        if (!object->refs)
            object->Release();
    }
    Append_1410621F0(vm, -2);
}
}
using namespace ScriptEntityList;

// @decomp va=0x140cb8130 symbol=CollectRandomEntities_140CB8130 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int CollectRandomEntities_140CB8130(VM* vm)
{
    {
        u8** first = g_candidates_165C4EBD0.items;
        int count = g_candidates_165C4EBD0.count;
        Sort_140D27910(first, first + count, count, AscendingB10{});
        int limit = int(count / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(float(
            g_random_14241D000.methods->RandomInt(&g_random_14241D000, 1, count))))));
        std::shuffle(first, first + limit, std::mt19937(std::random_device{}()));
    }

    NewArray_141062040(vm, 0);
    int total = g_candidates_165C4EBD0.count;
    for (int i = 0; i < total; ++i)
    {
        u8* entity = g_candidates_165C4EBD0.items[i];
        if (!entity[0xb14])
            Append(vm, entity);
    }
    return 1;
}
