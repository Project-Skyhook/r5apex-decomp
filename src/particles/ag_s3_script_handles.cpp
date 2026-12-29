// Entity script helpers: push valid entity handles from fixed-size handle arrays into a Squirrel array.
#include "tier0/platform.h"

struct EntInfoSlot
{
    void* m_pEntity;
    u32 m_nSerialNumber;
    u32 m_nPad;
    u8 m_rest[0x20];
};
static_assert(sizeof(EntInfoSlot) == 0x30, "EntInfoSlot size");

extern "C" EntInfoSlot g_EntList_14241F1A8[];

struct SQRefObj
{
    virtual void v0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount;
};

struct SQObject
{
    u32 m_Type;
    u32 m_Pad;
    union
    {
        u64 m_Raw;
        SQRefObj* m_pRef;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct HSQUIRRELVM_Impl
{
    u8 pad_00[0x78];
    u32 m_nTop;
    u8 pad_7c[0x0c];
    SQObject* m_pStack;
};

extern "C" void sq_newarray_141062040(HSQUIRRELVM_Impl* vm, s32 initialCapacity);
extern "C" s32 sq_arrayappend_1410621F0(HSQUIRRELVM_Impl* vm, s32 idx);
extern "C" SQObject* Entity_GetScriptInstance_140B5EB70(void* ent);

static FORCEINLINE void SQAddRef(SQObject& obj)
{
    if (obj.m_Type & 0x08000000u)
        ++obj.m_pRef->m_nRefCount;
}

static FORCEINLINE void SQRelease(SQObject& obj)
{
    if (obj.m_Type & 0x08000000u)
    {
        SQRefObj* ref = obj.m_pRef;
        if (--ref->m_nRefCount == 0)
            ref->Release();
    }
}

static FORCEINLINE SQObject& SQAssign(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000u)
    {
        SQRefObj* oldRef = dst.m_pRef;
        dst = src;
        if (--oldRef->m_nRefCount == 0)
            oldRef->Release();
    }
    else
    {
        dst = src;
    }
    return dst;
}

static FORCEINLINE void* ResolveEntityHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    EntInfoSlot* slot = &g_EntList_14241F1A8[static_cast<u16>(handle)];
    if (slot->m_nSerialNumber != (handle >> 16))
        return nullptr;
    return slot->m_pEntity;
}

template <s32 Count>
static FORCEINLINE s32 PushEntityHandleArray(HSQUIRRELVM_Impl* vm, const u32* handles)
{
    sq_newarray_141062040(vm, 0);
    for (s32 i = 0; i < Count; ++i)
    {
        if (static_cast<u32>(i) >= static_cast<u32>(Count))
            continue;
        void* ent = ResolveEntityHandle(handles[i]);
        if (!ent)
            continue;
        SQObject* scriptObj = Entity_GetScriptInstance_140B5EB70(ent);
        if (!scriptObj)
            continue;
        SQObject copy = *scriptObj;
        SQAddRef(copy);
        u32 top = vm->m_nTop;
        vm->m_nTop = top + 1;
        SQObject& slot = vm->m_pStack[top];
        SQAssign(slot, copy);
        SQRelease(copy);
        sq_arrayappend_1410621F0(vm, -2);
    }
    return 1;
}

// @decomp va=0x140b541e0 symbol=Entity_PushHandleArray9_140B541E0 status=cleaned name=Entity_PushHandleArray9 subsys=particles
extern "C" DECOMP_NOINLINE s32 Entity_PushHandleArray9_140B541E0(u8* self, HSQUIRRELVM_Impl* vm)
{
    return PushEntityHandleArray<9>(vm, reinterpret_cast<const u32*>(self + 0x1690));
}

// @decomp va=0x140b543a0 symbol=Entity_PushHandleArray6_140B543A0 status=cleaned name=Entity_PushHandleArray6 subsys=particles
extern "C" DECOMP_NOINLINE s32 Entity_PushHandleArray6_140B543A0(u8* self, HSQUIRRELVM_Impl* vm)
{
    return PushEntityHandleArray<6>(vm, reinterpret_cast<const u32*>(self + 0x16b4));
}
