// Squirrel VM: loads a string constant onto the VM stack.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

struct StringRef : RefCounted
{
    byte pad[24];
    SharedState* state;
};
extern "C" const char* SQ_IdType2NameS1(int);
extern "C" StringRef* SQIntern_140B34C60(void*, const char*, int);

// @decomp va=0x14109b630 symbol=SQLoadString status=cleaned name=SQLoadString subsys=squirrel_vm
extern "C" void SQLoadString(VM* vm, int* index, Value* dst)
{
    SharedState* shared = vm->shared;
    const char* text = SQ_IdType2NameS1(*index);
    void* table;
    std::memcpy(&table, shared->pad + 0x4048, sizeof(table));
    StringRef* ref = SQIntern_140B34C60(table,
        reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(text)))), -1);
    Value result;
    result.tag = 0x08000010;
    result.object = ref;
    ref->state = shared;
    _addcarry_u32(0, ref->refs, 2, &ref->refs);
    ReplaceSlot(*dst, result);
    if (--ref->refs == 0)
        ref->Release();
}
