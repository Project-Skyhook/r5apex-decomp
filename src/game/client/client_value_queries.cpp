#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client script bindings: string, optional float, and global value queries.
// ---------------------------------------------------------------------------

extern "C" const u8* g_scriptData_14171F448;
extern "C" const u8* g_scriptData_14173D688;
extern "C" const u8* g_scriptData_1422DAD48;
extern "C" const u8* g_scriptData_1422DD708;
extern "C" const u8* g_scriptData_1422DF5B8;
extern "C" const u8* g_scriptData_1423200F8;
extern "C" const u8* g_scriptData_142327BA8;
extern "C" const u8* g_scriptData_14232B058;
extern "C" float ScriptQuery_1407BF0C0(void*, const char*);
extern "C" float ScriptQuery_1407BF150(void*, const char*);
extern "C" float ScriptQuery_1407C38A0(void*, const char*);
extern "C" float ScriptQuery_1407DCE00(void*, const char*);
extern "C" float ScriptQuery_1407DCEA0(void*, const char*);
extern "C" float ScriptQuery_14082B110(ScriptNumeric::Value*);
extern "C" float ScriptQuery_140867E40(void*, const char*);
extern "C" float ScriptQuery_14086EC80(void*, const char*);
extern "C" float ScriptQuery_14086ED30(void*, const char*);
extern "C" int ScriptQuery_1407BF020(void*, const char*);
extern "C" int ScriptQuery_1407C4D10(void*, const char*);
extern "C" int ScriptQuery_1407CAC30(void*, const char*);
extern "C" int ScriptQuery_1407CE3F0(void*, const char*);
extern "C" int ScriptQuery_1407DC100(void*, const char*);
extern "C" int ScriptQuery_1407DCD50(void*, const char*);
extern "C" int ScriptQuery_140867E20(void*, const char*);
extern "C" int ScriptQuery_14086EBD0(void*, const char*);

// @decomp va=0x14069e030 symbol=SQ_ReadString_14069E030 status=cleaned name=SQ_ReadString_14069E030 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadString_14069E030(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_14086EBD0);
}

// @decomp va=0x1406a3690 symbol=SQ_ReadString_1406A3690 status=cleaned name=SQ_ReadString_1406A3690 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadString_1406A3690(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_140867E20);
}

// @decomp va=0x1406a6b20 symbol=SQ_ReadString_1406A6B20 status=cleaned name=SQ_ReadString_1406A6B20 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadString_1406A6B20(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_1407DCD50);
}

// @decomp va=0x1406a7b10 symbol=SQ_ReadString_1406A7B10 status=cleaned name=SQ_ReadString_1406A7B10 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadString_1406A7B10(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_1407DC100);
}

// @decomp va=0x1406af6b0 symbol=SQ_ReadString_1406AF6B0 status=cleaned name=SQ_ReadString_1406AF6B0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadString_1406AF6B0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_1407C4D10);
}

// @decomp va=0x1406b0450 symbol=SQ_ReadString_1406B0450 status=cleaned name=SQ_ReadString_1406B0450 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadString_1406B0450(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_1407CAC30);
}

// @decomp va=0x1406b0910 symbol=SQ_ReadString_1406B0910 status=cleaned name=SQ_ReadString_1406B0910 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadString_1406B0910(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_1407CE3F0);
}

// @decomp va=0x1406b1600 symbol=SQ_ReadString_1406B1600 status=cleaned name=SQ_ReadString_1406B1600 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadString_1406B1600(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadString(vm, ScriptQuery_1407BF020);
}

// @decomp va=0x14069deb0 symbol=SQ_ReadStringFloat_14069DEB0 status=cleaned name=SQ_ReadStringFloat_14069DEB0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_14069DEB0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_14086ED30);
}

// @decomp va=0x14069df70 symbol=SQ_ReadStringFloat_14069DF70 status=cleaned name=SQ_ReadStringFloat_14069DF70 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_14069DF70(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_14086EC80);
}

// @decomp va=0x1406a35d0 symbol=SQ_ReadStringFloat_1406A35D0 status=cleaned name=SQ_ReadStringFloat_1406A35D0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_1406A35D0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_140867E40);
}

// @decomp va=0x1406a69a0 symbol=SQ_ReadStringFloat_1406A69A0 status=cleaned name=SQ_ReadStringFloat_1406A69A0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_1406A69A0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_1407DCEA0);
}

// @decomp va=0x1406a6a60 symbol=SQ_ReadStringFloat_1406A6A60 status=cleaned name=SQ_ReadStringFloat_1406A6A60 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_1406A6A60(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_1407DCE00);
}

// @decomp va=0x1406af770 symbol=SQ_ReadStringFloat_1406AF770 status=cleaned name=SQ_ReadStringFloat_1406AF770 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_1406AF770(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_1407C38A0);
}

// @decomp va=0x1406b1480 symbol=SQ_ReadStringFloat_1406B1480 status=cleaned name=SQ_ReadStringFloat_1406B1480 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_1406B1480(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_1407BF150);
}

// @decomp va=0x1406b1540 symbol=SQ_ReadStringFloat_1406B1540 status=cleaned name=SQ_ReadStringFloat_1406B1540 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadStringFloat_1406B1540(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadStringFloat(vm, ScriptQuery_1407BF0C0);
}

// @decomp va=0x140843f00 symbol=SQ_ReadOptionalFloat_140843F00 status=cleaned name=SQ_ReadOptionalFloat subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadOptionalFloat_140843F00(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadOptionalFloat(vm, ScriptQuery_14082B110);
}

// @decomp va=0x1407ab950 symbol=SQ_ReadGlobal_1407AB950 status=cleaned name=SQ_ReadGlobal_1407AB950 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407AB950(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        return *reinterpret_cast<const int*>(g_scriptData_1422DD708 + 0x6c);
    });
}

// @decomp va=0x1407ab9f0 symbol=SQ_ReadGlobal_1407AB9F0 status=cleaned name=SQ_ReadGlobal_1407AB9F0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407AB9F0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        return *reinterpret_cast<const int*>(g_scriptData_1422DF5B8 + 0x6c);
    });
}

// @decomp va=0x1407abb10 symbol=SQ_ReadGlobal_1407ABB10 status=cleaned name=SQ_ReadGlobal_1407ABB10 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1407ABB10(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        return *reinterpret_cast<const int*>(g_scriptData_1422DAD48 + 0x6c);
    });
}

// @decomp va=0x1408f4840 symbol=SQ_ReadGlobal_1408F4840 status=cleaned name=SQ_ReadGlobal_1408F4840 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1408F4840(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        return *reinterpret_cast<const int*>(g_scriptData_142327BA8 + 0x6c);
    });
}

// @decomp va=0x1408f48e0 symbol=SQ_ReadGlobal_1408F48E0 status=cleaned name=SQ_ReadGlobal_1408F48E0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1408F48E0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        return *reinterpret_cast<const int*>(g_scriptData_14232B058 + 0x6c);
    });
}

// @decomp va=0x1408f77b0 symbol=SQ_ReadGlobal_1408F77B0 status=cleaned name=SQ_ReadGlobal_1408F77B0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1408F77B0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        return *reinterpret_cast<const int*>(g_scriptData_1423200F8 + 0x6c);
    });
}

// @decomp va=0x1408f7850 symbol=SQ_ReadGlobal_1408F7850 status=cleaned name=SQ_ReadGlobal_1408F7850 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1408F7850(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        return *reinterpret_cast<const int*>(g_scriptData_14173D688 + 0x6c);
    });
}

// @decomp va=0x1408f9dd0 symbol=SQ_ReadGlobal_1408F9DD0 status=cleaned name=SQ_ReadGlobal_1408F9DD0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_1408F9DD0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        return *reinterpret_cast<const int*>(g_scriptData_14171F448 + 8);
    });
}
