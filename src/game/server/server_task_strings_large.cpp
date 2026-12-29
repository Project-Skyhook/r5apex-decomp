// Server task string table lookup helper.
#include "tier0/platform.h"

namespace ServerTaskStrings
{
struct Data
{
    u8 reserved[0xcec];
    char fields[13][64];
};
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE const char* Field(Data* self, int index)
{
    if (static_cast<unsigned>(index) > 12)
        return nullptr;
    switch (index)
    {
    case 1: return self->fields[1];
    case 2: return self->fields[2];
    case 3: return self->fields[3];
    case 4: return self->fields[4];
    case 5: return self->fields[5];
    case 6: return self->fields[6];
    case 7: return self->fields[7];
    case 8: return self->fields[8];
    case 9: return self->fields[9];
    case 10: return self->fields[10];
    case 11: return self->fields[11];
    case 12: return self->fields[12];
    default: return self->fields[0];
    }
}
}

using namespace ServerTaskStrings;

// @decomp va=0x140c03ba0 symbol=GetTaskString_140C03BA0 status=cleaned name=GetTaskString subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* GetTaskString_140C03BA0(Data* self, int index)
{
    const char* text = Field(self, index);
    if (!text)
    {
        ScriptError_1408DDB70("Given index %d not in range [0,%d).\n", index, 13);
        return "";
    }
    return text;
}
