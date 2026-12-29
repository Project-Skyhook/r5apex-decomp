// Server PathTrack datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140D75EC0
{
struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

extern "C" void CleanupMap_141286140();

struct Registration
{
    Registration() { atexit(CleanupMap_141286140); }
};
static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_141728600;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_140D765B0();
extern "C" void Input_140D76600();
extern "C" void Input_140D76650();
extern "C" void Input_140D76670();
extern "C" void Input_140D766C0();
extern "C" void Input_140D76710();
extern "C" void Input_140D76810();

}
using namespace EntityFields_140D75EC0;

// @decomp va=0x140d75ec0 symbol=GetPathTrackDataMap status=cleaned name=GetPathTrackDataMap subsys=server_and_world
extern "C" Map* GetPathTrackDataMap(void* entity)
{
    static Registration registration;
    g_Map_141728600.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_pnext", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_pprevious", 0xb18, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_paltpath", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flRadius", 0xb28, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_length", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_altName", 0xb30, 1, 6, "altpath", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nIterVal", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_eOrientationType", 0xb3c, 1, 6, "orientationtype", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPass", 0xb40, 1, 22, "OnPass", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputPass", 0x0, 1, 8, "InPass", nullptr, Input_140D76810 },
        { 0, "InputEnableAlternatePath", 0x0, 1, 8, "EnableAlternatePath", nullptr, Input_140D765B0 },
        { 0, "InputDisableAlternatePath", 0x0, 1, 8, "DisableAlternatePath", nullptr, Input_140D76600 },
        { 0, "InputToggleAlternatePath", 0x0, 1, 8, "ToggleAlternatePath", nullptr, Input_140D76650 },
        { 0, "InputEnablePath", 0x0, 1, 8, "EnablePath", nullptr, Input_140D76670 },
        { 0, "InputDisablePath", 0x0, 1, 8, "DisablePath", nullptr, Input_140D766C0 },
        { 0, "InputTogglePath", 0x0, 1, 8, "TogglePath", nullptr, Input_140D76710 },
    };
    g_Map_141728600.fields = fields + 1;
    g_Map_141728600.count = 16;
    return &g_Map_141728600;
}
