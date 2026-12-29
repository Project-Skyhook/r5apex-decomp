// Squirrel native thunks reading indexed entity and float properties.
#include "vscript/script_numeric.h"

extern "C" float ScriptQuery_140A617D0(void*, int);
extern "C" int ScriptQuery_140A50C10(void*, int);
extern "C" int ScriptQuery_140A5A9F0(void*, int);
extern "C" int ScriptQuery_140A5AA90(void*, int);
extern "C" int ScriptQuery_140A5B020(void*, int);
extern "C" int ScriptQuery_140A61780(void*, int);
extern "C" int ScriptQuery_14101DE20(void*, int);
extern "C" int ScriptQuery_14101DEC0(void*, int);

// @decomp va=0x140a62770 symbol=SQ_ReadIndexedEntity_140A62770 status=cleaned name=SQ_ReadIndexedEntity_140A62770 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedEntity_140A62770(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedEntity(vm, ScriptQuery_140A61780);
}

// @decomp va=0x140a64090 symbol=SQ_ReadIndexedEntity_140A64090 status=cleaned name=SQ_ReadIndexedEntity_140A64090 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedEntity_140A64090(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedEntity(vm, ScriptQuery_140A5B020);
}

// @decomp va=0x140a66360 symbol=SQ_ReadIndexedEntity_140A66360 status=cleaned name=SQ_ReadIndexedEntity_140A66360 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedEntity_140A66360(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedEntity(vm, ScriptQuery_140A50C10);
}

// @decomp va=0x140a672b0 symbol=SQ_ReadIndexedEntity_140A672B0 status=cleaned name=SQ_ReadIndexedEntity_140A672B0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedEntity_140A672B0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedEntity(vm, ScriptQuery_140A5AA90);
}

// @decomp va=0x140a67370 symbol=SQ_ReadIndexedEntity_140A67370 status=cleaned name=SQ_ReadIndexedEntity_140A67370 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedEntity_140A67370(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedEntity(vm, ScriptQuery_140A5A9F0);
}

// @decomp va=0x141027af0 symbol=SQ_ReadIndexedEntity_141027AF0 status=cleaned name=SQ_ReadIndexedEntity_141027AF0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedEntity_141027AF0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedEntity(vm, ScriptQuery_14101DEC0);
}

// @decomp va=0x141027bb0 symbol=SQ_ReadIndexedEntity_141027BB0 status=cleaned name=SQ_ReadIndexedEntity_141027BB0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedEntity_141027BB0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedEntity(vm, ScriptQuery_14101DE20);
}

// @decomp va=0x140a626b0 symbol=SQ_ReadIndexedFloat_140A626B0 status=cleaned name=SQ_ReadIndexedFloat_140A626B0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedFloat_140A626B0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedFloat(vm, ScriptQuery_140A617D0);
}
