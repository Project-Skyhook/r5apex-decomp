#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
extern "C" void* g_modelInfo_14D4EC360;
extern "C" void InitModelData_140B4F170(u8*);

struct ModelDataSub
{
    u8 pad00[0xe4];
    s32 valE4;
};

struct ModelDataWrap
{
    u8 pad00[0x08];
    ModelDataSub* sub;
};

}

// @decomp va=0x140d22550 size=245 status=cleaned symbol=SQ_GetEntModelValE4_140D22550 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetEntModelValE4_140D22550(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return _mm_cvtsi128_si32(_mm_cvtsi32_si128(-1));
    u8* ent = static_cast<u8*>(receiver);
    if (!*reinterpret_cast<ModelDataWrap**>(ent + 0xfd8))
    {
        void** mv = *reinterpret_cast<void***>(g_modelInfo_14D4EC360);
        if (reinterpret_cast<void* (*)(void*, s32)>(mv[1])(g_modelInfo_14D4EC360, *reinterpret_cast<s16*>(ent + 0xde)))
            InitModelData_140B4F170(ent);
    }
    ModelDataWrap* wrap = *reinterpret_cast<ModelDataWrap**>(PointerOps::ThroughCarry(ent) + 0xfd8);
    int val;
    if (wrap && PointerOps::ThroughSimd(wrap)->sub)
        val = PointerOps::ThroughSimd(wrap)->sub->valE4;
    else
        val = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
    Value res;
    res.object = nullptr;
    res.integer = IndexOps::ThroughCarry(val);
    res.tag = 0x5000002u;
    return Push(vm, res);
}
