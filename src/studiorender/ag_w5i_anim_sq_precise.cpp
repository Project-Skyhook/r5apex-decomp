// @decomp-ltcg
// @decomp-flags /fp:precise
// Animation entity realm mask Squirrel bindings and highlight fade getter.
#include "tier0/platform.h"

namespace
{
struct SQObject
{
    u32 type;
    u32 pad_04;
    union
    {
        u64   u64Val;
        s32   intVal;
        float floatVal;
        char* strVal;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct SQVM
{
    u8        pad_00[0x54];
    u32       stackBaseIdx; // +0x54
    SQObject* stackBase;    // +0x58
    void*     sharedState;  // +0x60
    u8        pad_68[0x10];
    u32       top;          // +0x78
    u8        pad_7c[0x0c];
    SQObject* stack;        // +0x88
};

struct AnimEntityObj
{
    u8  pad_00[0x9e8];
    u64 realmMask; // +0x9e8
};

struct HighlightObj
{
    u8  pad_00[0x278];
    u32 packed[8]; // +0x278
};

extern "C"
{
    extern void* g_SQTypeTag_141F30CF0;
    void  SQ_NewArray(SQVM* vm, s32 initialCapacity);
    void  SQ_PushBool_141061CD0(SQVM* vm, s32 b);
    void  SQ_ArrayAppend_1410621F0(SQVM* vm, s32 idx);
    void  DevWarning_8ddb70(const char* fmt, ...);
    void  Entity_SetRealms_1407DC660(AnimEntityObj* self, u64 mask);
    const char* Entity_GetDebugName_1407DC230(AnimEntityObj* self);
}

static DECOMP_NOINLINE void* SQUserData_CastType(void* /*unused*/, SQObject* obj, void* typeTag)
{
    if (!obj)
        return nullptr;
    if (!(obj->type & 0x408000))
        return nullptr;
    u64 inst = obj->u64Val;
    u64 userPtr = *reinterpret_cast<u64*>(inst + 0x50);
    if (!userPtr)
        return nullptr;
    if (!typeTag)
        return reinterpret_cast<void*>(userPtr);
    u64 cls = *reinterpret_cast<u64*>(inst + 0x48);
    u64 tag = *reinterpret_cast<u64*>(cls + 0xa8);
    u64 t = reinterpret_cast<u64>(typeTag);
    if (tag == t)
        return reinterpret_cast<void*>(userPtr);
    if ((tag & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u64 cur = *reinterpret_cast<u64*>(tag + 0x18); cur; cur = *reinterpret_cast<u64*>(cur + 0x18))
    {
        if (cur == t)
            return reinterpret_cast<void*>(userPtr);
    }
    return nullptr;
}
} // namespace

extern "C" __declspec(dllexport) void* _ag_w5i_keep_sq_cast(void* a, SQObject* b, void* c)
{
    return SQUserData_CastType(a, b, c);
}

// Push indices into a Squirrel array where the shared 64-bit mask matches the loop index.
// @decomp va=0x1407dc890 size=248 symbol=SQ_PushSharedBits_1407DC890 status=cleaned name=sub_1407dc890 subsys=animation
extern "C" DECOMP_NOINLINE s32 SQ_PushSharedBits_1407DC890(AnimEntityObj* self, SQVM* v)
{
    SQObject val = v->stackBase[1];
    AnimEntityObj* other;
    if (val.type == 0x1000001u)
        other = nullptr;
    else
        other = static_cast<AnimEntityObj*>(SQUserData_CastType(v, &val, &g_SQTypeTag_141F30CF0));

    SQ_NewArray(v, 0);
    u64 shared = other->realmMask & self->realmMask;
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
            SQ_ArrayAppend_1410621F0(v, -2);
        }
    }
    return 1;
}

// Merge another script entity's realm mask into this entity.
// @decomp va=0x1407dc990 size=112 symbol=SQ_AddEntityRealms_1407DC990 status=cleaned name=sub_1407dc990 subsys=animation
extern "C" DECOMP_NOINLINE s32 SQ_AddEntityRealms_1407DC990(AnimEntityObj* self, SQVM* vm)
{
    SQObject val = vm->stackBase[1];
    AnimEntityObj* other;
    if (val.type == 0x1000001u ||
        !(other = static_cast<AnimEntityObj*>(SQUserData_CastType(vm, &val, &g_SQTypeTag_141F30CF0))))
    {
        DevWarning_8ddb70("otherEntity is NULL. Trying to add entity %s to otherEntity's realms.", Entity_GetDebugName_1407DC230(self));
        return 0;
    }
    Entity_SetRealms_1407DC660(self, other->realmMask | self->realmMask);
    return 0;
}

// Push whether entity realm mask shares any bit with another script entity.
// @decomp va=0x1407dc700 size=101 symbol=SQ_HasSharedRealm_1407DC700 status=cleaned name=sub_1407dc700 subsys=animation
extern "C" DECOMP_NOINLINE s32 SQ_HasSharedRealm_1407DC700(AnimEntityObj* self, SQVM* vm)
{
    SQObject val = vm->stackBase[1];
    AnimEntityObj* other = (val.type == 0x1000001u)
        ? nullptr
        : static_cast<AnimEntityObj*>(SQUserData_CastType(vm, &val, &g_SQTypeTag_141F30CF0));
    SQ_PushBool_141061CD0(vm, (self->realmMask & other->realmMask) != 0);
    return 1;
}

// Read normalized highlight fade intensity for a context slot.
// @decomp va=0x1407d4fd0 size=81 symbol=Highlight_GetFade_1407D4FD0 status=cleaned name=sub_1407d4fd0 subsys=animation
extern "C" DECOMP_NOINLINE float Highlight_GetFade_1407D4FD0(HighlightObj* self, s32 ctxId)
{
    if (ctxId < 0 || ctxId >= 8)
    {
        DevWarning_8ddb70("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, ctxId);
        return 0.0f;
    }
    u32 v = *reinterpret_cast<volatile u32*>(&self->packed[ctxId]);
    return (static_cast<float>(static_cast<u8>(v >> 16)) * 8.0f) / 255.0f;
}
