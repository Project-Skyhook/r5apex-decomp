#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
namespace {
struct Closure { u8 pad[0x58]; void* function; };
struct SqObj16 { s32 type; u32 pad_04; Closure* obj; };
struct ReferenceTable { void* entries; };
struct Shared { u8 pad[0x4050]; ReferenceTable references; };
struct VM { u8 pad[0x60]; Shared* shared; };
struct Reference { u8 pad[0x10]; u32 refs; };
struct SqObj18 { SqObj16 val; u8 b10; u8 b11; u8 pad_12[6]; };
}
extern "C" {
__declspec(dllimport) unsigned long GetCurrentThreadId();
extern void Warning_1408DDB70(const char* fmt, ...);
extern Reference* FindSharedRef_140B34650(ReferenceTable* sub, SqObj16* key, void* out1, void* out2, bool add);
}
// @decomp va=0x1407840a0 symbol=RegisterInputCallback_1407840A0 status=cleaned subsys=client_entities
extern "C" s32 RegisterInputCallback_1407840A0(VM* vm, SqObj18* arr, SqObj16* fn, bool flag1, bool flag2, const char* fmt, s32 arg)
{

    GetCurrentThreadId();
    SqObj18* cursor = PointerOps::ThroughCarry(arr);
    for (s64 i = 0; i < 8; ++i, ++cursor)
    {
        auto* current = PointerOps::ThroughCarry(cursor);
        if (current->val.obj == fn->obj && current->val.type == fn->type && current->val.pad_04 == fn->pad_04)
        {
            Warning_1408DDB70("Double registration for callback");
            return -1;
        }
        s32 type = PointerOps::ThroughSimd(current)->val.type;
        if (type == fn->type && type == 0x08000100 &&
            current->val.obj->function == fn->obj->function)
        {
            Warning_1408DDB70("Double registration for callback");
            return -1;
        }
    }
    s32 slot = 0;
    for (; slot < 8; ++slot)
    {
        if (!arr[slot].val.type)
            break;
    }
    if (slot == 8)
    {
        Warning_1408DDB70(fmt, arg);
        return -1;
    }

    if (fn->type & 0x08000000)
    {
        u64 tmp1, tmp2;
        Reference* p = FindSharedRef_140B34650(&vm->shared->references, fn, &tmp1, &tmp2, true);
        ++p->refs;
    }
    arr[slot].val = *fn;
    arr[slot].b10 = flag1;
    arr[slot].b11 = flag2;
    return 0;
}
