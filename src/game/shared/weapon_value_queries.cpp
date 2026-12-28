#include "vscript/script_numeric.h"

extern "C" float ScriptQuery_140B3FF40(void*, const char*);
extern "C" float ScriptQuery_140B3FFE0(void*, const char*);
extern "C" int ScriptQuery_140A39F60(void*, const char*);
extern "C" int ScriptQuery_140A3A140(void*, const char*);
extern "C" int ScriptQuery_140B3FEA0(void*, const char*);
extern "C" int ScriptQuery_140FFD9D0(void*, const char*);
extern "C" int ScriptQuery_140FFDBB0(void*, const char*);

// @decomp va=0x140a68400 symbol=SQ_ReadString_140A68400 status=matched name=sub_140a68400 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadString_140A68400(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_140A39F60);
}

// @decomp va=0x140a684c0 symbol=SQ_ReadString_140A684C0 status=matched name=sub_140a684c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadString_140A684C0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_140A3A140);
}

// @decomp va=0x141028e60 symbol=SQ_ReadString_141028E60 status=matched name=sub_141028e60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadString_141028E60(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_140FFD9D0);
}

// @decomp va=0x141028f20 symbol=SQ_ReadString_141028F20 status=matched name=sub_141028f20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadString_141028F20(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_140FFDBB0);
}

// @decomp va=0x141036bc0 symbol=SQ_ReadString_141036BC0 status=matched name=sub_141036bc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadString_141036BC0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_140B3FEA0);
}

// @decomp va=0x141036a40 symbol=SQ_ReadStringFloat_141036A40 status=matched name=sub_141036a40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_141036A40(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_140B3FFE0);
}

// @decomp va=0x141036b00 symbol=SQ_ReadStringFloat_141036B00 status=matched name=sub_141036b00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_141036B00(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_140B3FF40);
}
