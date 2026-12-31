#include "tier1/save_pointer_table.h"
#include "vscript/save_closure.h"

using namespace SavePointers;
using namespace ScriptSave;

namespace
{
extern "C" void WriteBase_14108E0B0(void*, char*, char**, int);
extern "C" void WriteArray_14108DD80(void*, char*, char**, int);
}

// @decomp va=0x14108fe90 symbol=WriteClosure_14108FE90 status=cleaned name=WriteClosure subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteClosure_14108FE90(Closure* src, char* image, char** output, int flags)
{
    src = PointerOps::ThroughSimd(src);

    WriteBase_14108E0B0(src, image, output, flags);
    WriteObject_1410925B0(&src->name, image + offsetof(Closure, name), output, flags);
    char* params = *output;
    if (src->params)
    {
        int offset = IndexOps::ThroughSimd(int(params - g_SaveBase_1660AB2F0)) + 1;
        memcpy(image + offsetof(Closure, params), &offset, sizeof(offset));
        PointerMap<Table*, true>::SetKey<u32>(reinterpret_cast<u64>(src->params), offset);
        int size = src->count * int(sizeof(Parameter));
        memcpy(*output, src->params, size);
        *output += size;
    }
    for (int i = 0; i < src->count; ++i)
    {
        int index = int(src->params[i].type - g_State_1660AB2E8->types);
        memcpy(params + i * sizeof(Parameter), &index, sizeof(index));
    }
    WriteObject_1410925B0(&src->result, image + offsetof(Closure, result), output, flags);
    WriteArray_14108DD80(src->array, image + offsetof(Closure, array), output, flags);
}
