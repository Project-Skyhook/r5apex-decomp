// Server CTriggerCamera datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140E2B3E0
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

static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172A590;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140E2BDF0();
extern "C" void Input_140E2BE20();
extern "C" void Input_140E2BE30();
extern "C" void Input_140E2BE50();
extern "C" void Input_140E2BE70();
extern "C" void Input_140E2BF40();
extern "C" void Input_140E2BF80();
extern "C" void Input_140E2CD60();
extern "C" void Input_140E2D260();
extern "C" void Input_140E2D520();
}
using namespace EntityFields_140E2B3E0;

// @decomp va=0x140e2b3e0 symbol=GetCTriggerCameraDataMap status=cleaned name=GetCTriggerCameraDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTriggerCameraDataMap(char* storage)
{
    static Names names = { "CTriggerCamera", 14, nullptr, 0, 0, 0 };
    g_Map_14172A590.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hPlayer", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hTarget", 0xb14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_pPath", 0xb18, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_sPath", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flWait", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flReturnTime", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flStopTime", 0xb30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_moveDistance", 0xb34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_targetSpeed", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_initialSpeed", 0xb3c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_acceleration", 0xb40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_deceleration", 0xb44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_state", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecMoveDir", 0xb4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fov", 0xb58, 1, 6, "fov", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fovSpeed", 0xb5c, 1, 6, "fov_rate", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trackSpeed", 0xb60, 1, 6, "trackspeed", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTargetAttachment", 0xb68, 1, 6, "targetattachment", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iAttachmentIndex", 0xb70, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSnapToGoal", 0xb74, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nPlayerButtons", 0xb78, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_oldTakeDamage", 0xb7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_oldLifeState", 0xb7d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_oldSolidFlags", 0xb80, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_oldPlayerFlags", 0xb84, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnEndFollow", 0xb88, 1, 22, "OnEndFollow", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputEnable", 0x0, 1, 8, "Enable", nullptr, Input_140E2BDF0 },
        { 0, "InputDisable", 0x0, 1, 8, "Disable", nullptr, Input_140E2BE20 },
        { 2, "InputSetTarget", 0x0, 1, 8, "SetTarget", nullptr, Input_140E2BE70 },
        { 2, "InputSetTargetAttachment", 0x0, 1, 8, "SetTargetAttachment", nullptr, Input_140E2BF40 },
        { 0, "InputReturnToEyes", 0x0, 1, 8, "ReturnToEyes", nullptr, Input_140E2BE30 },
        { 0, "InputTeleportToView", 0x0, 1, 8, "TeleportToView", nullptr, Input_140E2CD60 },
        { 2, "InputSetPath", 0x0, 1, 8, "SetPath", nullptr, Input_140E2BF80 },
        { 1, "InputSetTrackSpeed", 0x0, 1, 8, "SetTrackSpeed", nullptr, Input_140E2BE50 },
        { 0, names.Get(storage, "FollowTarget"), 0x0, 1, 32, nullptr, nullptr, Input_140E2D520 },
        { 0, names.Get(storage, "ReturnToEyes"), 0x0, 1, 32, nullptr, nullptr, Input_140E2D260 },
    };
    g_Map_14172A590.count = 36;
    g_Map_14172A590.fields = fields + 1;
    return &g_Map_14172A590;
}
