#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SQRefCounted
{
    void** vtable;
    u32 uiRef;
    void Release()
    {
        if (!--uiRef)
            reinterpret_cast<void (*)(SQRefCounted*)>(vtable[1])(this);
    }
};

struct SQObject
{
    u32 _type;
    u32 pad04;
    SQRefCounted* _unVal;
};

struct SQVM
{
    u8 pad00[120];
    u32 _top;
    u8 pad7C[12];
    SQObject* _stack;
};

struct SignalNode
{
    u64 pad00[3];
    SQRefCounted* tag;
    u64 thread;
    u64 pad28;
    SignalNode* next;
};

extern "C" void SQObjectPtr_AssignInt_140B1D230(s32* p, s32 v);
extern "C" void ScriptError_141048F20(SQVM* vm, const char* fmt, ...);
extern "C" SignalNode* FindSignalList_141049B80(SQVM* vm, SQObject* tbl, SQObject* key);
extern "C" void ProcessSignalWaiters_14104A9F0(SQVM* vm, u8* ctx, SQObject* key, SQObject* sig, SQObject* tbl);
extern "C" void CloseThread_14104B940(SQVM* vm, u8* ctx, u64 thread);
extern "C" void sq_newslot_141064250(SQVM* vm, s32 idx);
extern "C" const char* GetTypeName_1410665D0(u32 type);

static FORCEINLINE void PushSQObject(SQVM* vm, const SQObject* obj)
{
    SQObject tmp = *obj;
    if (tmp._type & 0x8000000)
        ++tmp._unVal->uiRef;
    const u32 idx = vm->_top;
    vm->_top = idx + 1;
    SQObject& dst = vm->_stack[idx];
    if (tmp._type & 0x8000000)
        ++tmp._unVal->uiRef;
    if (dst._type & 0x8000000)
    {
        SQRefCounted* old = dst._unVal;
        dst = tmp;
        old->Release();
    }
    else
    {
        dst = tmp;
    }
    if (tmp._type & 0x8000000)
        tmp._unVal->Release();
}

static FORCEINLINE void PopSQObject(SQVM* vm)
{
    const u32 idx = vm->_top - 1;
    vm->_top = idx;
    SQObject& slot = vm->_stack[idx];
    const u32 oldType = slot._type;
    slot._type = 0x01000001;
    slot.pad04 = 0;
    const u32 refFlag = oldType & 0x8000000;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<s32>(refFlag))) != 0)
    {
        SQRefCounted* old = slot._unVal;
        slot._unVal = nullptr;
        old->Release();
    }
    else
    {
        slot._unVal = nullptr;
    }
}

}

// @decomp va=0x14104ac30 symbol=DispatchSignal_14104AC30 status=cleaned name=DispatchSignal subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 DispatchSignal_14104AC30(
    SQVM* vm,
    u8* ctx,
    SQObject* target,
    SQObject* sig,
    SQObject* __restrict tbl)
{
    const u32 type = target->_type;
    if ((type & 0x8000000) == 0)
    {
        ScriptError_141048F20(vm, "Cannot signal on object of type %s.", GetTypeName_1410665D0(type));
        return -1;
    }

    if ((type == 136314880u || type == 171966464u) && target->pad04)
    {
        ScriptError_141048F20(vm, "Cannot signal on structs that are global or nested within other structs.");
        return -1;
    }

    PushSQObject(vm, tbl);
    PushSQObject(vm, reinterpret_cast<const SQObject*>(*reinterpret_cast<const u8**>(ctx + 8) + 696));
    PushSQObject(vm, sig);
    sq_newslot_141064250(vm, -3);
    PopSQObject(vm);

    SQObject saved = *target;
    if (saved._type & 0x8000000)
        ++saved._unVal->uiRef;

    SignalNode* head = FindSignalList_141049B80(vm, reinterpret_cast<SQObject*>(ctx + 968), target);
    u64 matched[64];
    while (head)
    {
        SignalNode* nodeInput = head->next;
        u64 nodeBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(nodeInput)));
        SignalNode* node = reinterpret_cast<SignalNode*>(nodeBits);
        s32 matchCount = 0;
        if (node != head)
        {
            s64 pick = 0;
            do
            {
                if (node->tag == sig->_unVal)
                {
                    if (pick >= 64)
                        break;
                    ++matchCount;
                    matched[pick++] = node->thread;
                }
                node = node->next;
            } while (node != head);
        }

        for (s32 i = 0; i < matchCount; ++i)
            CloseThread_14104B940(vm, ctx, matched[i]);

        if (node == head)
            break;
        head = FindSignalList_141049B80(vm, reinterpret_cast<SQObject*>(ctx + 968), target);
    }

    ProcessSignalWaiters_14104A9F0(vm, ctx, target, sig, tbl);

    if (saved._type & 0x8000000)
        saved._unVal->Release();

    u8* owner = *reinterpret_cast<u8**>(ctx);
    if (owner && owner[73])
    {
        *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(owner) + 332) = 1;
        SQObjectPtr_AssignInt_140B1D230(reinterpret_cast<s32*>(**reinterpret_cast<u8***>(ctx) + 336), 4);
    }
    return 0;
}
