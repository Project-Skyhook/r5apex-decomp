// Push indices of set bits in a 64-bit entity mask into a Squirrel array.
#include "tier0/platform.h"

struct SQObjectRefObj
{
    void* vtbl;
    u32 m_nRefCount;
};

struct SQObjectRefVTable
{
    void* pad_00;
    void (*Release)(SQObjectRefObj*);
};

struct SQObject
{
    u32 m_Type;
    u32 m_Pad;
    union
    {
        s32 m_Integer;
        SQObjectRefObj* m_pRef;
        u64 m_Raw;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct HSQUIRRELVM_Arr
{
    u8 pad_00[0x78];
    u32 m_nTop;             // +0x78
    u8 pad_7c[0x88 - 0x7c];
    SQObject* m_pStack;     // +0x88
};

struct MaskSource
{
    u8 pad_00[0xae8];
    u64 m_Mask;             // +0xae8
};

extern "C" void SQ_NewArray_141062040(HSQUIRRELVM_Arr* vm, s32 initialCap);
extern "C" void SQ_ArrayAppend_1410621F0(HSQUIRRELVM_Arr* vm, s32 idx);

// @decomp va=0x140b62430 symbol=MaskSource_PushBitsArray_140B62430 status=cleaned name=MaskSource_PushBitsArray subsys=particles
extern "C" DECOMP_NOINLINE s32 MaskSource_PushBitsArray_140B62430(MaskSource* self, HSQUIRRELVM_Arr* vm)
{
    SQ_NewArray_141062040(vm, 0);
    for (u32 i = 0; i < 64; ++i)
    {
        if ((self->m_Mask & (1ull << i)) != 0)
        {
            SQObject obj;
            obj.m_Type = 0x05000002u;
            obj.m_Pad = 0;
            obj.m_Raw = 0;
            obj.m_Integer = static_cast<s32>(i);

            u32 top = vm->m_nTop;
            vm->m_nTop = top + 1;
            SQObject* dst = &vm->m_pStack[top];
            if (dst->m_Type & 0x08000000u)
            {
                SQObjectRefObj* oldRef = dst->m_pRef;
                *dst = obj;
                if (--oldRef->m_nRefCount == 0)
                    reinterpret_cast<SQObjectRefVTable*>(oldRef->vtbl)->Release(oldRef);
            }
            else
            {
                *dst = obj;
            }
            SQ_ArrayAppend_1410621F0(vm, -2);
        }
    }
    return 1;
}
