#include "vscript/script_instance.h"
#include "mathlib/vector.h"

using namespace ScriptBinding;

extern "C" SQTypeTag g_EntType_1423A29D0;
extern "C" bool InvalidMapPoint_140CB2420(const Vector*);
extern "C" const char* UTIL_GetEntityScriptInfo_140B61E30(void* ent);
extern "C" void DevWarning_8ddb70(const char* fmt, ...);

// @decomp va=0x140cb24b0 size=266 symbol=GetMapPointAndAI_140CB24B0 status=cleaned name=GetMapPointAndAI subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetMapPointAndAI_140CB24B0(VM* vm, Vector* outVec, u8** outEnt)
{
    u32* args = reinterpret_cast<u32*>(vm->args);
    if (args[4] == 0x40000)
    {
        outVec->x = reinterpret_cast<float*>(args)[5];
        outVec->y = reinterpret_cast<float*>(args)[6];
        outVec->z = reinterpret_cast<float*>(args)[7];
    }
    if (InvalidMapPoint_140CB2420(outVec))
        return false;

    Value handle;
    __m128 lanes = _mm_loadu_ps(&vm->args[2].tagLane);
    _mm_storeu_ps(&handle.tagLane, lanes);
    u8* ent = nullptr;
    if (handle.type == 0x01000001u || !(ent = static_cast<u8*>(CastType(_mm_cvtss_f32(lanes), &handle, &g_EntType_1423A29D0))))
    {
        DevWarning_8ddb70("AI entity parameter is invalid");
        return false;
    }

    using IsAIFn = bool (*)(void*);
    u8* aiEnt = (*reinterpret_cast<IsAIFn**>(ent))[0x230 / 8](ent) ? ent : nullptr;
    *outEnt = aiEnt;
    if (!aiEnt)
    {
        DevWarning_8ddb70("Entity '%s' is not an AI entity", UTIL_GetEntityScriptInfo_140B61E30(ent));
        return false;
    }
    if (!ent[0x638])
    {
        DevWarning_8ddb70("Entity '%s' has not been dispatch spawned yet", UTIL_GetEntityScriptInfo_140B61E30(ent));
        return false;
    }
    return true;
}
