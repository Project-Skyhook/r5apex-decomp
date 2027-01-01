// @decomp-ltcg
// Register script native closures on a VM instance.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

#include "native_closure_types.h"

extern s32 sq_throwerror(SQVM* v, const char* err);
extern SQString* SQString_Create(void* strTable, const char* s, s32 len);

namespace
{
using VM = SQVM;
using Slot = SQObject;

struct Closure
{
    byte pad0[0x98];
    void* userData;     // 0x98
};

struct Owner
{
    byte pad0[0x70];
    void* userData;     // 0x70
};

struct ScriptCtx
{
    byte pad0[0x10];
    int seed;           // 0x10
};

struct NativeDef
{
    const char* name;   // 0x00
    const char* ret;    // 0x08
    const char* args;   // 0x10
    void* func;         // 0x18
    byte enabled;       // 0x20
    byte pad21[7];
};

static_assert(sizeof(NativeDef) == 0x28, "NativeDef size");

extern "C" ScriptCtx* g_CtxTable_14131FFD0[];
extern "C" NativeDef g_NativeDefs_14172CF70[];
extern "C" byte g_NativeDefsEnd_14172D230[];

extern "C" void SQ_InsertHashPair(u64 hash, u64 func);
extern "C" void SQ_PushString(VM* vm, const char* s, int len);
extern "C" void SQ_PushObject_141062480(VM* vm, void* func);
extern "C" int Miles_CompileClosureType_141062990(VM* vm, const char* ret, const char* args);
extern "C" void BindClosure_140B37490(void* table, byte* objOffset, Slot* slot);

static DECOMP_NOINLINE s32 SetName_141062510(SQVM* v, int, const char* name)
{
    u32 slot = v->_top - 1;
    u64 addr;
    _addcarry_u64(0, static_cast<u64>(slot) * sizeof(SQObject), reinterpret_cast<u64>(v->_stack), &addr);
    SQObject o = *reinterpret_cast<SQObject*>(addr);
    if (o._type == 0x08000200)
    {
        SQSharedState* ss = v->_shared;
        SQString* s = SQString_Create(ss->_strTable, name, -1);
        SQObject tmp;
        tmp._type = 0x08000010;
        tmp._pad04 = 0;
        tmp._pStr = s;
        s->_shared = ss;
        SQRefCounted* ref = reinterpret_cast<SQRefCounted*>(s);
        SQObject* dst = reinterpret_cast<SQObject*>(reinterpret_cast<u8*>(o._pRef) + 0x80);
        ref->_refCount += 2;
        if (dst->_type & 0x08000000)
        {
            SQRefCounted* oldRef = dst->_pRef;
            *dst = tmp;
            oldRef->Release();
        }
        else
        {
            *dst = tmp;
        }
        ref->Release();
        return 0;
    }
    return sq_throwerror(v, "the object is not a nativeclosure");
}

static FORCEINLINE u64 HashName(const char* s)
{
    u64 hash = 0;
    for (byte c = static_cast<byte>(*s); c != 0; c = static_cast<byte>(*++s))
    {
        hash = (hash + static_cast<signed char>(c)) * 0x401u;
        hash ^= static_cast<u64>(hash) >> 6;
    }
    return hash;
}
}

// @decomp va=0x14104d850 symbol=RegisterAudioNatives_14104D850 size=389 status=cleaned name=RegisterAudioNatives subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void RegisterAudioNatives_14104D850(Owner* owner, VM* vm, int unused)
{
    (void)unused;
    ScriptCtx* ctx = g_CtxTable_14131FFD0[PointerOps::ThroughCarry(vm)->_shared->_nContext];

    NativeDef* def = g_NativeDefs_14172CF70;
    do
    {
        if (def->enabled)
        {
            u64 hash = (static_cast<u64>(static_cast<s64>(ctx->seed)) ^ 0x74cbb1ULL) ^ static_cast<u64>(HashName(def->name));
            SQ_InsertHashPair(hash, reinterpret_cast<u64>(def->func));
            SQ_PushString(vm, def->name, -1);
            SQ_PushObject_141062480(vm, def->func);
            SetName_141062510(vm, 0, def->name);
            Miles_CompileClosureType_141062990(vm, def->ret, def->args);

            void* userData = owner->userData;
            Slot* topSlot = &vm->_stack[vm->_top - 1];
            BindClosure_140B37490(vm->_shared->_nativeTable, reinterpret_cast<byte*>(topSlot->_pRef) + 0x80, topSlot);
            reinterpret_cast<Closure*>(topSlot->_pRef)->userData = userData;

            u32 newTop = vm->_top - 1;
            vm->_top = newTop;
            Slot* popped = &vm->_stack[newTop];
            u32 oldType = popped->_type & 0x8000000u;
            popped->_type = 0x1000001;
            popped->_pad04 = 0;
            if (oldType)
            {
                SQRefCounted* obj = popped->_pRef;
                popped->_pRef = nullptr;
                obj->Release();
            }
            else
            {
                popped->_pRef = nullptr;
            }
        }
        ++def;
    } while (reinterpret_cast<s64>(&def->func) < reinterpret_cast<s64>(g_NativeDefsEnd_14172D230));
}
