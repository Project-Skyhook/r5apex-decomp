// Server animating entity sequence position query.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ServerOverlay
{
struct Vector { float x, y, z; };
extern "C" Vector g_zero_167215060;
extern "C" int Lookup_140B48740(u8*, const char*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void Evaluate_140B45DD0(u8*, int, float, Vector*, Vector*, Vector*);
}
using namespace ServerOverlay;

// @decomp va=0x140cc9110 symbol=GetSequencePosition_140CC9110 status=cleaned name=GetSequencePosition subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* GetSequencePosition_140CC9110(u8* entity, Vector* result, const char* name)
{
    *result = [&]() -> Vector
    {
        int sequence = Lookup_140B48740(entity, name);
        if (sequence == -1)
        {
            const char* model = *reinterpret_cast<const char**>(entity + 0x68);
            Error_1408DDB70("Anim Sequence '%s' not found for model '%s'", name, model ? model : "");
            return g_zero_167215060;
        }
        else
        {
            Vector position;
            Evaluate_140B45DD0(entity, sequence, 0.0f, &position, nullptr, nullptr);
            return position;
        }
    }();
    return result;
}
