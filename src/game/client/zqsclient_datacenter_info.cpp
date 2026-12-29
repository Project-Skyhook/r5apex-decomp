#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;

struct DatacenterInfo
{
    u8 index;
    char name[0x47];
    int field48;
    int pad4C;
    int field50;
    int pad54;
    int field58;
};

struct DatacenterStats
{
    int averageLatency;
    byte reserved[0xb0];
};

extern "C"
{
    extern DatacenterStats g_DatacenterStats_16068CD68[];
    extern int g_DatacenterClass_1422DCBC8;
    extern int g_DatacenterIndex_1422DCBE8, g_DatacenterName_1422DCB98;
    extern int g_DatacenterLatency_1422DE688, g_DatacenterLoss_1422DE808;
    extern int g_DatacenterField_1422DCB58, g_DatacenterField_1422DCC08, g_DatacenterField_1422DCB78;

    void CreateScriptObject_141063280(VM*, int);
    void SetField_1410633B0(VM*, int);
    void PushString_141061A50(VM*, const char*, int);
    float PacketLoss_1402461E0(int);
}

static FORCEINLINE void PushInt(VM* vm, int integer)
{
    Value value;
    value.object = nullptr;
    value.integer = integer;
    value.tag = 0x5000002;
    PushValue(vm, value);
}
}

// @decomp va=0x140787660 symbol=WriteDatacenterInfo_140787660 status=matched name=WriteDatacenterInfo subsys=client_entities
extern "C" DECOMP_NOINLINE void WriteDatacenterInfo_140787660(VM* vm, const DatacenterInfo* region)
{
    CreateScriptObject_141063280(vm, g_DatacenterClass_1422DCBC8);
    Value value;
    value.object = nullptr;
    value.integer = static_cast<volatile const DatacenterInfo*>(region)->index;
    value.tag = 0x5000002;
    PushValue(vm, value);
    SetField_1410633B0(vm, g_DatacenterIndex_1422DCBE8);
    PushString_141061A50(vm, region->name, -1);
    SetField_1410633B0(vm, g_DatacenterName_1422DCB98);
    PushInt(vm, g_DatacenterStats_16068CD68[region->index].averageLatency);
    SetField_1410633B0(vm, g_DatacenterLatency_1422DE688);
    const float loss = PacketLoss_1402461E0(region->index);
    const auto top = vm->top;
    Value lossPercent;
    lossPercent.object = nullptr;
    lossPercent.tag = 0x5000002;
    lossPercent.integer = _mm_cvtss_si32(_mm_set_ss(loss * 100.0f));
    vm->top = top + 1;
    ReplaceSlot(vm->stack[top], lossPercent);
    SetField_1410633B0(vm, g_DatacenterLoss_1422DE808);
    PushInt(vm, region->field48);
    SetField_1410633B0(vm, g_DatacenterField_1422DCB58);
    PushInt(vm, region->field50);
    SetField_1410633B0(vm, g_DatacenterField_1422DCC08);
    PushInt(vm, region->field58);
    SetField_1410633B0(vm, g_DatacenterField_1422DCB78);
}

