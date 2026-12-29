// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
// Source Engine particles subsystem helper compiled with /fp:precise and LTCG.

#include "tier0/platform.h"

struct SQObject
{
    u32 type;
    u32 pad_04;
    union
    {
        u64 u64Val;
        s32 intVal;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct SQVM
{
    u8        pad_00[0x58];
    SQObject* stackBase; // +0x58
    u8        pad_60[0x18];
    u32       top;       // +0x78
    u8        pad_7c[0x0c];
    SQObject* stack;     // +0x88
};

struct EntityBitmask
{
    u8  pad_00[0xae8];
    u64 mask; // +0xae8
};

extern "C" u8 g_SQTypeTag_1423a29d0;

extern "C" void SQ_NewArray_141062040(SQVM* v, s32 initialCapacity);
extern "C" void SQ_ArrayAppend_1410621f0(SQVM* v, s32 idx);

// Local stub mirroring sq_getinstanceup (0x141056980) for LTCG register preservation.
static DECOMP_NOINLINE void* SQ_GetInstanceUP_141056980(void* /*unused*/, SQObject* obj, void* typeTag)
{
    volatile u64 p = reinterpret_cast<u64>(obj);
    volatile u64 t = reinterpret_cast<u64>(typeTag);
    if (!p)
        return nullptr;
    if (!(*reinterpret_cast<volatile u32*>(p) & 0x408000))
        return nullptr;
    u64 inst = *reinterpret_cast<volatile u64*>(p + 8);
    u64 userPtr = *reinterpret_cast<volatile u64*>(inst + 0x50);
    if (!userPtr)
        return nullptr;
    if (!t)
        return reinterpret_cast<void*>(userPtr);
    u64 cls = *reinterpret_cast<volatile u64*>(inst + 0x48);
    u64 tag = *reinterpret_cast<volatile u64*>(cls + 0xa8);
    volatile u64 hiMask = 0xffffffff00000000ULL;
    if (tag == t)
        return reinterpret_cast<void*>(userPtr);
    if ((tag & hiMask) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u64 cur = *reinterpret_cast<volatile u64*>(tag + 0x18); cur; cur = *reinterpret_cast<volatile u64*>(cur + 0x18))
    {
        if (cur == t)
            return reinterpret_cast<void*>(userPtr);
    }
    return nullptr;
}
extern "C" __declspec(dllexport) void* _ltcg_keep_sq_getinst_s4g(void* v, SQObject* o, void* t)
{
    return SQ_GetInstanceUP_141056980(v, o, t);
}

// Push indices into a Squirrel array where the shared 64-bit mask matches the loop index.
// @decomp va=0x140b62550 symbol=SQ_PushSharedBits_140B62550 status=cleaned name=sub_140b62550 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_PushSharedBits_140B62550(EntityBitmask* self, SQVM* v)
{
    SQObject val = v->stackBase[1];
    EntityBitmask* other;
    if (val.type == 0x1000001u)
        other = nullptr;
    else
        other = static_cast<EntityBitmask*>(SQ_GetInstanceUP_141056980(v, &val, &g_SQTypeTag_1423a29d0));

    SQ_NewArray_141062040(v, 0);
    u64 shared = other->mask & self->mask;
    for (u64 i = 0; i < 64; ++i)
    {
        if (shared & i)
        {
            val.type = 0x5000002u;
            val.pad_04 = 0;
            val.u64Val = 0;
            val.intVal = static_cast<s32>(i);
            u32 t = v->top;
            v->top = t + 1;
            SQObject* dst = &v->stack[t];
            if (dst->type & 0x8000000u)
            {
                u8* ref = reinterpret_cast<u8*>(dst->u64Val);
                *dst = val;
                if (--*reinterpret_cast<u32*>(ref + 8) == 0)
                {
                    void** vtbl = *reinterpret_cast<void***>(ref);
                    reinterpret_cast<void (*)(void*)>(vtbl[1])(ref);
                }
            }
            else
            {
                *dst = val;
            }
            SQ_ArrayAppend_1410621f0(v, -2);
        }
    }
    return 1;
}
