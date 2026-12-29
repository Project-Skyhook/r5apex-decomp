#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetParticleSystemIndex.
// ---------------------------------------------------------------------------

namespace ClientScriptQueries
{
using namespace ScriptNumeric;
struct ParticleSystem
{
    struct Methods
    {
        void* reserved[9];
        int (*GetIndex)(ParticleSystem*, const char*);
    }* methods;
};

extern "C" ParticleSystem* g_Particles_14D414768;
extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x140849b00 symbol=GetParticleSystemIndex_140849B00 status=cleaned name=GetParticleSystemIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int GetParticleSystemIndex_140849B00(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    int index;
    if (name && *name)
    {
        index = g_Particles_14D414768->methods->GetIndex(g_Particles_14D414768, name);
        if (index == 0xffff)
        {
            ScriptError_1408DDB70("Client: Missing precache for particle system \"%s\"!\n", name);
            index = 0;
        }
    }
    else
        index = 0;
    Value result;
    result.object = nullptr;
    result.integer = index;
    result.tag = 0x5000002;
    return Push(vm, result);
}
}
