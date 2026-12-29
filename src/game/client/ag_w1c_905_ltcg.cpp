// Client entities (< 200 B): 0x140a61020 lookup-and-eval wrappers (LTCG non-escaping out-params).
// @decomp-ltcg
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace AgW1c905Ltcg
{

struct Obj905
{
    u8 pad00[0x1428];
    float f1428;
    u8 pad142C[0x72c];
    s32 count1B58;
    u8 pad1B5C[0x28];
    u8 flag1B84;
};

extern "C"
{
    extern u8* g_Globals_14171F448;
    float EvalA_140A50AA0(Obj905* obj);
    float EvalB_140A59FD0(Obj905* obj);
    float EvalC_140A61230(Obj905* obj, void* aux);
    void* MakePtr_Inner(void* ctx);
}

static DECOMP_FORCEINLINE float Clamp(float v, float lo, float hi)
{
    float a = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(v), _mm_set_ss(lo)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(hi)));
}

static DECOMP_NOINLINE void Lookup905_140A61020(void* ctx, Obj905** outObj, void** outAux)
{
    void* p = MakePtr_Inner(ctx);
    *outObj = static_cast<Obj905*>(p);
    *outAux = p;
}

} // namespace AgW1c905Ltcg

using namespace AgW1c905Ltcg;

// @decomp va=0x140905420 symbol=EvalWrapperA905_140905420 status=cleaned name=sub_140905420 subsys=client_entities
extern "C" DECOMP_NOINLINE float EvalWrapperA905_140905420(void* ctx, u64 unused)
{
    (void)unused;
    Obj905* obj;
    void* aux;
    Lookup905_140A61020(ctx, &obj, &aux);
    if (!obj)
        return 0.0f;
    return EvalA_140A50AA0(obj);
}

// @decomp va=0x140905820 symbol=EvalWrapperB905_140905820 status=cleaned name=sub_140905820 subsys=client_entities
extern "C" DECOMP_NOINLINE float EvalWrapperB905_140905820(void* ctx, u64 unused)
{
    (void)unused;
    Obj905* obj;
    void* aux;
    Lookup905_140A61020(ctx, &obj, &aux);
    if (!obj)
        return 0.0f;
    return EvalB_140A59FD0(obj);
}

// @decomp va=0x140905530 symbol=EvalWrapperC905_140905530 status=cleaned name=sub_140905530 subsys=client_entities
extern "C" DECOMP_NOINLINE float EvalWrapperC905_140905530(void* ctx, u64 unused)
{
    (void)unused;
    Obj905* obj;
    void* aux;
    Lookup905_140A61020(ctx, &obj, &aux);
    if (!obj)
        return 0.0f;
    return EvalC_140A61230(obj, aux);
}

// @decomp va=0x140905690 symbol=GetCount905_140905690 status=cleaned name=sub_140905690 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetCount905_140905690(void* ctx, u64 unused)
{
    (void)unused;
    Obj905* obj;
    void* aux;
    Lookup905_140A61020(ctx, &obj, &aux);
    if (!obj)
        return 0.0f;
    s32 c = obj->count1B58;
    if (c <= 0)
        return -1.0f;
    if (obj->flag1B84)
        return -1.0f;
    return static_cast<float>(static_cast<u32>(c));
}

// @decomp va=0x1409054c0 symbol=GetFade905_1409054C0 status=cleaned name=sub_1409054c0 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetFade905_1409054C0(void* ctx, u64 unused)
{
    (void)unused;
    Obj905* obj;
    void* aux;
    Lookup905_140A61020(ctx, &obj, &aux);
    if (!obj)
        return 0.0f;
    float t = *reinterpret_cast<float*>(g_Globals_14171F448 + 0x28) - obj->f1428;
    return 1.0f - Clamp(t, 0.0f, 1.0f);
}

extern "C" __declspec(dllexport) void AgW1c905Ltcg_Keeper(void* p, Obj905** o, void** a)
{
    Lookup905_140A61020(p, o, a);
}
