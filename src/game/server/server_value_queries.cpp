// Server script bindings reading string-keyed and global numeric values.
#include "vscript/script_numeric.h"

extern "C" const u8* g_scriptData_14D4ECEF8;
extern "C" float ScriptQuery_140B47550(void*, const char*);
extern "C" float ScriptQuery_140B62AF0(void*, const char*);
extern "C" float ScriptQuery_140B62BA0(void*, const char*);
extern "C" float ScriptQuery_140BFA710(void*, const char*);
extern "C" float ScriptQuery_140BFA7C0(void*, const char*);
extern "C" int ScriptQuery_140B48740(void*, const char*);
extern "C" int ScriptQuery_140B51C60(void*, const char*);
extern "C" int ScriptQuery_140B62A40(void*, const char*);
extern "C" int ScriptQuery_140BFA650(void*, const char*);
extern "C" int ScriptQuery_140CC86C0(void*, const char*);

// @decomp va=0x140d12b80 symbol=SQ_ReadString_140D12B80 status=cleaned name=SQ_ReadString_140D12B80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadString_140D12B80(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_140B62A40);
}

// @decomp va=0x140d223f0 symbol=SQ_ReadString_140D223F0 status=cleaned name=SQ_ReadString_140D223F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadString_140D223F0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_140B51C60);
}

// @decomp va=0x140d23830 symbol=SQ_ReadString_140D23830 status=cleaned name=SQ_ReadString_140D23830 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadString_140D23830(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_140CC86C0);
}

// @decomp va=0x140d24550 symbol=SQ_ReadString_140D24550 status=cleaned name=SQ_ReadString_140D24550 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadString_140D24550(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_140B48740);
}

// @decomp va=0x140e6bf70 symbol=SQ_ReadString_140E6BF70 status=cleaned name=SQ_ReadString_140E6BF70 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadString_140E6BF70(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_140BFA650);
}

// @decomp va=0x140d12a00 symbol=SQ_ReadStringFloat_140D12A00 status=cleaned name=SQ_ReadStringFloat_140D12A00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_140D12A00(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_140B62BA0);
}

// @decomp va=0x140d12ac0 symbol=SQ_ReadStringFloat_140D12AC0 status=cleaned name=SQ_ReadStringFloat_140D12AC0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_140D12AC0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_140B62AF0);
}

// @decomp va=0x140d24490 symbol=SQ_ReadStringFloat_140D24490 status=cleaned name=SQ_ReadStringFloat_140D24490 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_140D24490(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_140B47550);
}

// @decomp va=0x140e6bdf0 symbol=SQ_ReadStringFloat_140E6BDF0 status=cleaned name=SQ_ReadStringFloat_140E6BDF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_140E6BDF0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_140BFA7C0);
}

// @decomp va=0x140e6beb0 symbol=SQ_ReadStringFloat_140E6BEB0 status=cleaned name=SQ_ReadStringFloat_140E6BEB0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_140E6BEB0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_140BFA710);
}

// @decomp va=0x140c847d0 symbol=SQ_ReadGlobal_140C847D0 status=cleaned name=SQ_ReadGlobal subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_140C847D0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        return *reinterpret_cast<const int*>(g_scriptData_14D4ECEF8 + 0xb38);
    });
}
