// Server Message datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140D6AE80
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

extern "C" void CleanupMap_141285E30();

struct Registration
{
    Registration() { atexit(CleanupMap_141285E30); }
};
static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_141728860;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_140D6ADF0();
extern "C" void Input_140D6AE30();

}
using namespace EntityFields_140D6AE80;

// @decomp va=0x140d6ae80 symbol=GetMessageDataMap status=cleaned name=GetMessageDataMap subsys=server_and_world
extern "C" Map* GetMessageDataMap(void* entity)
{
    static Registration registration;
    g_Map_141728860.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnStartTouch", 0xb10, 1, 22, "OnStartTouch", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnEndTouch", 0xb38, 1, 22, "OnEndTouch", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnUse", 0xb60, 1, 22, "OnUse", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iInputFilter", 0xb88, 1, 6, "InputFilter", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iDontMessageParent", 0xb8c, 1, 6, "DontMessageParent", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputDisable", 0x0, 1, 8, "Disable", nullptr, Input_140D6AE30 },
        { 0, "InputEnable", 0x0, 1, 8, "Enable", nullptr, Input_140D6ADF0 },
    };
    g_Map_141728860.fields = fields + 1;
    g_Map_141728860.count = 7;
    return &g_Map_141728860;
}
