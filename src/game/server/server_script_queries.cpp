// Server script bindings querying indexed entity, float, and global properties.
#include "vscript/script_numeric.h"

extern "C" float ScriptQuery_140CC8B50(void*, int);
extern "C" int ScriptQuery_140B4F2E0(void*, int);
extern "C" int ScriptQuery_140B4F390(void*, int);
extern "C" int ScriptQuery_140B4F860(void*, int);
extern "C" int ScriptQuery_140B559F0(void*, int);
extern "C" int ScriptQuery_140C5B910(int);
extern "C" int ScriptQuery_140C68120();
extern "C" int ScriptQuery_140E47410();
extern "C" int ScriptQuery_140E47860(int);

// @decomp va=0x140d20930 symbol=SQ_ReadIndexedEntity_140D20930 status=cleaned name=SQ_ReadIndexedEntity_140D20930 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedEntity_140D20930(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedEntity(vm, ScriptQuery_140B559F0);
}

// @decomp va=0x140d23a50 symbol=SQ_ReadIndexedEntity_140D23A50 status=cleaned name=SQ_ReadIndexedEntity_140D23A50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedEntity_140D23A50(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedEntity(vm, ScriptQuery_140B4F390);
}

// @decomp va=0x140d23b10 symbol=SQ_ReadIndexedEntity_140D23B10 status=cleaned name=SQ_ReadIndexedEntity_140D23B10 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedEntity_140D23B10(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedEntity(vm, ScriptQuery_140B4F2E0);
}

// @decomp va=0x140d23d20 symbol=SQ_ReadIndexedEntity_140D23D20 status=cleaned name=SQ_ReadIndexedEntity_140D23D20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedEntity_140D23D20(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedEntity(vm, ScriptQuery_140B4F860);
}

// @decomp va=0x140d23650 symbol=SQ_ReadIndexedFloat_140D23650 status=cleaned name=SQ_ReadIndexedFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedFloat_140D23650(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedFloat(vm, ScriptQuery_140CC8B50);
}

// @decomp va=0x140c844d0 symbol=SQ_ReadIndexed_140C844D0 status=cleaned name=SQ_ReadIndexed_140C844D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadIndexed_140C844D0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexed(vm, ScriptQuery_140C5B910);
}

// @decomp va=0x140e64030 symbol=SQ_ReadIndexed_140E64030 status=cleaned name=SQ_ReadIndexed_140E64030 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadIndexed_140E64030(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexed(vm, ScriptQuery_140E47860);
}

// @decomp va=0x140c822a0 symbol=SQ_ReadGlobal_140C822A0 status=cleaned name=SQ_ReadGlobal_140C822A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_140C822A0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, ScriptQuery_140C68120);
}

// @decomp va=0x140e64240 symbol=SQ_ReadGlobal_140E64240 status=cleaned name=SQ_ReadGlobal_140E64240 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_140E64240(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, ScriptQuery_140E47410);
}
