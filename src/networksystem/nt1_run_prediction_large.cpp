// Source Engine networksystem: CL_RunPrediction implementation.
#include "tier0/platform.h"

namespace
{
struct EngineState
{
    struct Methods
    {
        void* slots[37];
        bool (*IsPaused)(EngineState*);
    }* methods;
};

struct CommandFrame
{
    byte reserved[0x40];
    int command;
};

struct Prediction
{
    struct Methods
    {
        void* slots[3];
        void (*Update)(Prediction*, bool, int, bool, int, int, int);
        void* reserved[17];
        void (*SkipToCommand)(Prediction*, int);
    }* methods;
};

extern "C" EngineState g_EngineState;
extern "C" Prediction* g_Prediction;
extern "C" int g_SignonState;
extern "C" bool g_SnapshotPending;
extern "C" bool g_ClientInitialized;
extern "C" int g_DeltaTick;
extern "C" CommandFrame* g_CurrentCommand;
extern "C" CommandFrame* g_PreviousCommand;
extern "C" bool g_SkipPrediction;
extern "C" bool g_HasCommandHistory;
extern "C" float g_ServerTime;
extern "C" float g_PredictionTime;
extern "C" int g_LastAcknowledged;
extern "C" bool g_UpdatePending;
}

// @decomp va=0x1402c3100 symbol=CL_RunPrediction_1402C3100 status=cleaned name=CL_RunPrediction subsys=network
extern "C" DECOMP_NOINLINE void CL_RunPrediction_1402C3100()
{
    if (g_SignonState != 8 || g_SnapshotPending || !g_ClientInitialized ||
        g_EngineState.methods->IsPaused(&g_EngineState))
        return;

    const int deltaTick = g_DeltaTick;
    if (deltaTick <= 0)
        return;
    const auto* command = g_CurrentCommand;
    if (!command)
        return;

    if (g_SkipPrediction)
    {
        g_Prediction->methods->SkipToCommand(g_Prediction, command->command);
        return;
    }

    if (!g_HasCommandHistory)
    {
        g_PredictionTime = g_ServerTime;
        return;
    }

    g_Prediction->methods->Update(g_Prediction, g_UpdatePending, deltaTick, true,
        command->command, g_PreviousCommand->command, g_LastAcknowledged);
    g_UpdatePending = false;
}
