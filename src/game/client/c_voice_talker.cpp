#include "tier0/platform.h"

namespace
{
struct Talker
{
    byte pad[8];
    int state;
    char name[0xa8 - 12];
    s64 lastTime;
};
struct VoiceEngine
{
    struct Methods { void* slots[0xbb0 / 8]; bool (*GetTalker)(VoiceEngine*, int, Talker*); }* methods;
};
extern "C" VoiceEngine* g_Engine_14D415040;
extern "C" Talker g_Talker_16A2CB810;
extern "C" unsigned Milliseconds_140466C70();
extern "C" void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140789eb0 symbol=GetActiveTalkerName_140789EB0 status=cleaned name=GetActiveTalkerName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetActiveTalkerName_140789EB0(int talkerIndex)
{
    int index = 0;
    int count = 0;
    if (talkerIndex < 0)
    {
        Error_1408DDB70("talkerIndex must be >= 0");
        return "";
    }
    s64 time = Milliseconds_140466C70();
    while (g_Engine_14D415040->methods->GetTalker(g_Engine_14D415040, index, &g_Talker_16A2CB810))
    {
        if (g_Talker_16A2CB810.state)
            break;
        ++index;
        if (time - g_Talker_16A2CB810.lastTime < 200)
        {
            if (count == talkerIndex)
                return g_Talker_16A2CB810.name;
            ++count;
        }
    }
    return "";
}
