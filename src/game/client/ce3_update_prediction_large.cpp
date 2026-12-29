// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CPrediction::UpdatePrediction.
// ---------------------------------------------------------------------------

namespace
{
struct ClientGlobals
{
    byte reserved0[0x28];
    float frameTime;
    byte reserved1[0x58 - 0x2c];
};

struct Engine
{
    struct Methods
    {
        void* reserved[246];
        bool (*IsPlayingDemo)(Engine*);
    }* methods;
};

struct Prediction
{
    struct Methods
    {
        void* reserved[29];
        void (*UpdateSlot)(Prediction*, int, bool, bool, int, int, int);
    }* methods;
    byte reserved0[0xba - sizeof(void*)];
    bool playingDemo;
    int tick;
    byte reserved1[0x420 - 0xc0];
    ClientGlobals savedGlobals;
    byte reserved2[0x4a8 - 0x478];
    bool hasUpdated;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" ClientGlobals* g_ClientGlobals_14171F448;
}

// @decomp va=0x14071afd0 symbol=UpdatePrediction status=cleaned name=CPrediction::UpdatePrediction subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdatePrediction(Prediction* prediction, bool valid, int tick, bool receivedWorld,
                                               int firstCommand, int lastCommand, int commandCount)
{
    prediction->playingDemo = g_Engine_14D415040->methods->IsPlayingDemo(g_Engine_14D415040);
    auto* globals = g_ClientGlobals_14171F448;
    prediction->tick = tick;
    prediction->savedGlobals = *globals;
    prediction->methods->UpdateSlot(prediction, 0, valid, receivedWorld, firstCommand, lastCommand, commandCount);
    globals = g_ClientGlobals_14171F448;
    prediction->hasUpdated = true;
    const float frameTime = globals->frameTime;
    *globals = prediction->savedGlobals;
    if (frameTime != 0.0f)
        globals->frameTime = frameTime;
}

