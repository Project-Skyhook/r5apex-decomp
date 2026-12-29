// Server AI record navigation debug position.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Settings
{
    byte base[0x6c];
    int record;
};
struct NavigationDebugSource
{
    byte base[8];
    int identifier;
};
struct Position
{
    float x, y, z;
};
struct NavigationDebugRecord
{
    int identifier;
    Position position;
    int tick;
};
struct FrameState
{
    byte base[0x10];
    int tick;
};
}

extern Settings* g_navigationDebugSettings;
extern int g_navigationDebugCount;
extern NavigationDebugRecord g_navigationDebugRecords[16];
extern FrameState* g_navigationDebugFrame;
extern "C" void GetNavigationDebugPosition_140E9B940(NavigationDebugSource*, Position*);

// @decomp va=0x140ef5cf0 symbol=RecordNavigationDebugPosition status=cleaned name=RecordNavigationDebugPosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RecordNavigationDebugPosition(void*, NavigationDebugSource* source)
{
    if (g_navigationDebugSettings->record != 0)
    {
        Position position;
        GetNavigationDebugPosition_140E9B940(source, &position);
        const int index = g_navigationDebugCount;
        if (index != 16)
        {
            ++g_navigationDebugCount;
            NavigationDebugRecord& record = g_navigationDebugRecords[index];
            record.identifier = source ? source->identifier : -1;
            _ReadWriteBarrier();
            record.position.x = position.x;
            record.position.y = position.y;
            record.position.z = position.z;
            record.tick = g_navigationDebugFrame->tick;
        }
    }
}

