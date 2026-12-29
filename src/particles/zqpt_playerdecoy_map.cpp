// Server AI CAI_NetworkManager datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <string.h>

namespace EntityFields_140BD9360
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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

extern "C" Map g_Map_141726AE0;
extern "C" Map g_Map_141727E50;
extern "C" void Think_1403CC244();
extern "C" void SurfaceTouch_140BDC480();
}
using namespace EntityFields_140BD9360;

// @decomp va=0x140bd9360 symbol=GetPlayerDecoyDataMap_140BD9360 status=matched name=sub_140bd9360 subsys=particles
extern "C" DECOMP_NOINLINE Map* GetPlayerDecoyDataMap_140BD9360(char* storage)
{
    static Names names = { "CPlayerDecoy", 12, nullptr, 0, 0, 0 };
    g_Map_141726AE0.parent = &g_Map_141727E50;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_currentState", 0x11f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 5, "m_decoyFlags", 0x11f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_lastPulseTime", 0x11f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 29, "m_currentClass", 0x1200, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8 },
        { 29, "m_classModsActive", 0x1208, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8 },
        { 5, "m_previousState", 0x1210, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_deathTime", 0x1214, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_removeTime", 0x1218, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_npcSoundTime", 0x121c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 5, "m_npcSoundIndex", 0x1220, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 13, "m_fakeWeapon", 0x1224, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 13, "m_stowedWeapon", 0x1228, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_runSpeed", 0x122c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_sprintSpeed", 0x1230, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_jumpHeight", 0x1234, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_wallrunJumpStrength", 0x1238, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_jumpTime", 0x123c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_nextFlickerTime", 0x1240, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_flickerRate", 0x1244, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_curSpeed", 0x1248, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_slideEndTime", 0x124c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_decoyAnimEndTime", 0x1250, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_decoyHeight", 0x1254, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_pulseRate", 0x1258, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_nextPulseTime", 0x125c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 3, "m_decoyUpDir", 0x1260, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_decoyTargetPos", 0x126c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_decoyLaunchSpeed", 0x1278, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_decoyVelocity", 0x1284, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 5, "m_decoyMovePosParam", 0x1290, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_mimicYawOffset", 0x1294, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 31, "modifiers", 0x1298, 37, 0, nullptr, nullptr, nullptr, nullptr, 88, 0, 8 },
        { 0, names.Get(storage, "Think"), 0, 1, 32, nullptr, nullptr, Think_1403CC244 },
        { 0, names.Get(storage, "SurfaceTouch"), 0, 1, 32, nullptr, nullptr, SurfaceTouch_140BDC480 },
    };
    g_Map_141726AE0.count = 34;
    g_Map_141726AE0.fields = fields + 1;
    return &g_Map_141726AE0;
}
