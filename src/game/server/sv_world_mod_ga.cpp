// @decomp-flags /GA
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from zqsp_player.cpp ---
namespace src_m0 {
// Server world: registers DT_Player network send-table properties.

namespace Send_DT_Player
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();

extern "C" void Proxy_14034F7E0();
struct Property
{
    Property() = default;
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    const char* exclude;
    u8 reserved[8];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, Proxy fn, Table* nested)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        tableProxy = fn;
        table = nested;
        encoding = 128;
        int options = flags;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            options |= 0x100;
        if (!at && fn == Proxy_14034F7D0)
            options |= 0x400;
        flags = options;
    }
    FORCEINLINE Property(const char* label, const char* parent)
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        name = label;
        encoding = 128;
        index = -1;
        exclude = parent;
        flags |= 0x40;
    }
    static FORCEINLINE int Bits(unsigned max)
    {
        int bits = 0;
        do { ++bits; } while (max >>= 1);
        return bits;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 5)
        {
            type = kind;
            proxy = fn;
            count = nbits;
            stride = width;
            name = label;
            extra = nullptr;
            length = nullptr;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        if (nbits <= 0) nbits = width * 8;
        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (width == 1 && at != 0 && fn == Proxy_14034F7A0)
            proxy = fn;
        else if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};

extern "C" __declspec(noalias) Property SendArray_140350190(const char*, int, int, int, Property*, Proxy, byte);
extern "C" Property SendBool_140E05EF0(const char*, int, int, int, int);
extern "C" __declspec(noalias) Property SendFloat_14034F860(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Table Nested_14238C200;
extern "C" Table Nested_142390C40;
extern "C" Table Nested_1423A0390;
extern "C" Table Nested_14279FA90;
extern "C" Table Nested_1427A72F0;
extern "C" Table Nested_1427A8990;
extern "C" Table Nested_1427AA530;
extern "C" Table Nested_1427AAE80;
extern "C" Table Nested_1427AB940;
extern "C" Table Nested_1427ABEF0;
extern "C" Table Nested_1427ACAF0;
extern "C" Table Nested_1427AFA50;
extern "C" Table Nested_1427D05A0;
extern "C" Table Nested_1427D0AB0;
extern "C" void Proxy_14034F7C0();
extern "C" void Proxy_140DC9050();
extern "C" void Proxy_140DC9060();
extern "C" void Proxy_140DC9080();
extern "C" void Proxy_140DCFA90();
extern "C" void Proxy_140DCFB30();
extern "C" void Proxy_140DCFB80();

static DECOMP_NOINLINE void ConstructTable_140350580(Table* self, Property* props, int count, const char* name)
{
    self->flags &= 0xfc;
    self->name = name;
    self->data = nullptr;
    self->properties = props;
    self->count = count;
    self->precalc = nullptr;
    self->state = 0;
    self->index = -1;
    for (int i = 0; i < count; ++i)
        props[i].owner = self;
    self->storage[1] = 0;
    self->storage[0] = 0;
    self->storage[2] = 0;
    self->storage[4] = 0;
    self->storage[3] = 0;
    self->storage[5] = 0;
}

extern "C" Table SendTable_1427A0ED0;
}
using namespace Send_DT_Player;

// @decomp va=0x140dcfba0 symbol=SendInit_DT_Player status=cleaned name=SendInit_DT_Player subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_Player()
{
    // Array elements are passed by value through an aligned copy on the stack.
    __declspec(align(16)) Property argument;
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "DT_Player", 0x0, Proxy_14034F7D0, &Nested_1423A0390 },
        { "pl", 0x5de0, Proxy_14034F7D0, &Nested_14279FA90 },
        { "m_inventory", 0x1688, Proxy_14034F7D0, &Nested_1427A72F0 },
        { "m_ammoPoolCapacity", 0x5e70, 4, 16, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_melee", 0x6ec0, Proxy_14034F7D0, &Nested_1427D05A0 },
        { "m_grapple", 0x6738, Proxy_140DCFB80, &Nested_1427D0AB0 },
        { "m_grappleActive", 0x67b8, 1, 1, 0x10001, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_platformUserId", 0x5ee8, 8, 64, 0x1, nullptr, 7, 128, 0.0f, 0.0f, 0.0f },
        { "m_hardware", 0x5ef0, 1, 8, 0x1, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_classModsActive", 0x5ef8, 8, 64, 0x1, nullptr, 7, 128, 0.0f, 0.0f, 0.0f },
        { "m_passives", 0x5ff0, 8, 64, 0x1, nullptr, 7, 128, 0.0f, 0.0f, 0.0f },
        { "m_passives", 0x0, 8, 2, 0x0, Proxy_1401B3280, 5, 128, 0.0f, 0.0f, 0.0f },
        SendArray_140350190("m_selectedOffhands", 0x16ee, 1, 3, &(argument = Property("m_selectedOffhands", 0x16ee, 1, 8, 0x0, Proxy_14034F770, 0, 128, 0.0f, 0.0f, 0.0f)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_selectedOffhandsPendingHybridAction", 0x16f1, 1, 3, &(argument = Property("m_selectedOffhandsPendingHybridAction", 0x16f1, 1, Property::Bits(3), 0x1, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f)), Proxy_14034F7D0, 128),
        { "m_playerFlags", 0x6128, 4, 16, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_timeJetpackHeightActivateCheckPassed", 0x6210, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f },
        { "m_hGroundEntity", 0x3c4, 4, 24, 0x10001, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        { "m_titanSoul", 0x1770, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        { "m_petTitan", 0x6344, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        { "m_lifeState", 0x499, 1, 3, 0x10001, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_iHealth", 0x48c, 4, 20, 0x10000, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_iMaxHealth", 0x488, 4, 20, 0x10000, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_bleedoutState", 0x6000, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_damageComboLatestUpdateTime", 0x6004, 4, 32, 0x0, nullptr, 9, 128, 0.0f, 0.0f, 0.0f },
        { "m_damageComboStartHealth", 0x6008, 4, 20, 0x10000, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_flMaxspeed", 0x4c0, 4, 12, 0x8, nullptr, 1, 128, 0.0f, 2047.5f, 2.0f },
        { "m_fFlags", 0x234, 4, 10, 0x1, Proxy_140DC9050, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_iObserverMode", 0x6280, 4, 3, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_hObserverTarget", 0x6288, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        SendArray_140350190("m_hViewModels", 0x6390, 4, 3, &(argument = Property("m_hViewModels", 0x6390, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f)), Proxy_14034F7D0, 128),
        { "m_ubEFNoInterpParity", 0x6d40, 4, 3, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_hColorCorrectionCtrl", 0x5db8, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        { "m_bShouldDrawPlayerWhileUsingViewEntity", 0x6bf8, 1, 1, 0x1, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_title", 0x6e18, 0, 0, 0x0, Proxy_14034F7C0, 4, 128, 0.0f, 0.0f, 0.0f },
        { "m_useCredit", 0x6f4c, 1, 1, 0x1, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_damageImpulseNoDecelEndTime", 0x6258, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f },
        { "m_hasMic", 0x612c, 1, 1, 0x1, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_inPartyChat", 0x612d, 1, 1, 0x1, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_playerMoveSpeedScale", 0x6130, 4, 10, 0x9, nullptr, 1, 128, 0.0f, 3.99609375f, 256.0f },
        { "m_flDeathTime", 0x6278, 4, 32, 0x0, nullptr, 9, 128, 0.0f, 0.0f, 0.0f },
        { "m_iSpawnParity", 0x6954, 1, 1, 0x1, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        SendVector_14034FA00("m_upDir", 0x10662c, 12, -1, 32, 0.0f, -121121.125f, nullptr, 128),
        { "m_lastDodgeTime", 0x6948, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f },
        { "m_wallClimbSetUp", 0x6698, 1, 1, 0x1, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_wallHanging", 0x6699, 1, 1, 0x1, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_traversalType", 0x66a4, 4, 1, 0x10001, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_traversalState", 0x66a8, 4, 4, 0x10001, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        SendVector_14034FA00("m_traversalRefPos", 0x66e0, 12, -1, 65538, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_traversalForwardDir", 0x66d4, 12, -1, 65568, 0.0f, -121121.125f, nullptr, 128),
        { "m_traversalYawDelta", 0x670c, 4, 0, 0x10004, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_traversalYawPoseParameter", 0x6710, 4, 11, 0x10000, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_grappleHook", 0x6340, 4, 24, 0x10001, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        { "m_autoSprintForced", 0x6d20, 4, 2, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_fIsSprinting", 0x6d24, 1, 1, 0x10001, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        SendArray_140350190("m_smartAmmoHighestLocksOnMeFractionValues", 0x6f60, 4, 4, &(argument = SendFloat_14034F860("m_smartAmmoHighestLocksOnMeFractionValues", 0x6f60, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_smartAmmoHighestLocksOnMeEntities", 0x6f70, 4, 4, &(argument = Property("m_smartAmmoHighestLocksOnMeEntities", 0x6f70, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f)), Proxy_14034F7D0, 128),
        SendFloat_14034F860("m_smartAmmoPreviousHighestLockOnMeFractionValue", 0x6f80, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendArray_140350190("m_statusEffectsTimedPlayerNV", 0x7310, 24, 10, &(argument = Property(nullptr, 0x0, Proxy_14034F7D0, &Nested_142390C40)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_statusEffectsEndlessPlayerNV", 0x7400, 16, 10, &(argument = Property(nullptr, 0x0, Proxy_14034F7D0, &Nested_14238C200)), Proxy_14034F7D0, 128),
        { "m_activeZipline", 0x67d4, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        { "m_ziplineState", 0x67e4, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_duckState", 0x65f0, 4, 2, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_leanState", 0x65f4, 4, 3, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        SendBool_140E05EF0("m_canStand", 0x65f9, 1, 0, 128),
        SendVector_14034FA00("m_StandHullMin", 0x65fc, 12, 0, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_StandHullMax", 0x6608, 12, 0, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_DuckHullMin", 0x6614, 12, 0, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_DuckHullMax", 0x6620, 12, 0, 4, 0.0f, -121121.125f, nullptr, 128),
        { "m_xp", 0x634c, 4, 24, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_generation", 0x6350, 4, 7, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_rank", 0x6354, 4, 32, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_serverForceIncreasePlayerListGenerationParity", 0x6358, 4, 8, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        SendBool_140E05EF0("m_isPlayingRanked", 0x635c, 1, 0, 128),
        SendFloat_14034F860("m_skill_mu", 0x6360, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        { "m_playerVehicle", 0x6120, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        { "m_entitySyncingWithMe", 0x6124, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        SendFloat_14034F860("m_nextTitanRespawnAvailable", 0x6368, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendBool_140E05EF0("m_hasBadReputation", 0x5e74, 1, 0, 128),
        { "m_communityName", 0x5e75, 0, 0, 0x0, Proxy_14034F7C0, 4, 128, 0.0f, 0.0f, 0.0f },
        { "m_communityClanTag", 0x5eb5, 0, 0, 0x0, Proxy_14034F7C0, 4, 128, 0.0f, 0.0f, 0.0f },
        { "m_factionName", 0x5ec5, 0, 0, 0x0, Proxy_14034F7C0, 4, 128, 0.0f, 0.0f, 0.0f },
        { "m_hardwareIcon", 0x5ed5, 0, 0, 0x0, Proxy_14034F7C0, 4, 128, 0.0f, 0.0f, 0.0f },
        SendBool_140E05EF0("m_happyHourActive", 0x5ee5, 1, 0, 128),
        { "m_currentFramePlayer", 0x6b08, Proxy_14034F7D0, &Nested_1427AFA50 },
        { "localdata", 0x0, Proxy_140DC9060, &Nested_1427AA530 },
        { "teamshareddata", 0x0, Proxy_14034F7D0, &Nested_1427AAE80 },
        { "m_lastJumpPadTouched", 0x6a20, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        { "m_launchCount", 0x6a24, 4, 32, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_localOrigin", "DT_BaseEntity" },
        { "m_cellX", "DT_BaseEntity" },
        { "m_cellY", "DT_BaseEntity" },
        { "m_cellZ", "DT_BaseEntity" },
        SendArray_140350190("m_gestureSequences", 0x6138, 4, 8, &(argument = Property("m_gestureSequences", 0x6138, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_gestureStartTimes", 0x6158, 4, 8, &(argument = Property("m_gestureStartTimes", 0x6158, 4, 32, 0x0, nullptr, 9, 128, 0.0f, 0.0f, 0.0f)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_gestureBlendInDuration", 0x6178, 4, 8, &(argument = SendFloat_14034F860("m_gestureBlendInDuration", 0x6178, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_gestureBlendOutDuration", 0x6198, 4, 8, &(argument = SendFloat_14034F860("m_gestureBlendOutDuration", 0x6198, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_gestureFadeOutStartTime", 0x61b8, 4, 8, &(argument = Property("m_gestureFadeOutStartTime", 0x61b8, 4, 32, 0x0, nullptr, 9, 128, 0.0f, 0.0f, 0.0f)), Proxy_14034F7D0, 128),
        SendArray_140350190("m_gestureFadeOutDuration", 0x61d8, 4, 8, &(argument = SendFloat_14034F860("m_gestureFadeOutDuration", 0x61d8, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128)), Proxy_14034F7D0, 128),
        { "m_gestureAutoKillBitfield", 0x61f8, 4, 8, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_viewOffsetEntity", 0x6870, Proxy_14034F7D0, &Nested_1427ABEF0 },
        { "m_animViewEntity", 0x6888, Proxy_14034F7D0, &Nested_1427AB940 },
        { "m_pilotClassIndex", 0x74a0, 4, 5, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        SendVector_14034FA00("m_vecAbsOrigin", 0x100450, 12, 32, 65540, 0.0f, -121121.125f, Proxy_140DCFA90, 128),
        { "isLocalOriginLocal", 0x0, 1, 1, 0x10001, Proxy_140DCFB30, 0, 128, 0.0f, 0.0f, 0.0f },
        { "portalnonlocaldata", 0x0, Proxy_140DC9080, &Nested_1427ACAF0 },
        { "m_Shared", 0x7260, Proxy_14034F7D0, &Nested_1427A8990 },
        SendBool_140E05EF0("m_isPerformingBoostAction", 0x6969, 1, 0, 128),
        SendBool_140E05EF0("m_ziplineValid3pWeaponLayerAnim", 0x67e0, 1, 0, 128),
        { "m_playerScriptNetDataGlobal", 0x7a80, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        { "m_bZooming", 0x5a61, 1, 1, 0x10001, Proxy_14034F7A0, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_zoomToggleOnStartTime", 0x5a64, 4, 32, 0x90000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f },
        SendFloat_14034F860("m_zoomBaseFrac", 0x5a68, 4, 32, 65537, 0.0f, 1.0f, nullptr, 128),
        { "m_zoomBaseTime", 0x5a6c, 4, 32, 0x90000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f },
        { "m_zoomFullStartTime", 0x5a70, 4, 32, 0x90000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f },
        { "m_armorType", 0x7a88, 4, 3, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_helmetType", 0x7a8c, 4, 3, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        SendBool_140E05EF0("m_controllerModeActive", 0x7a90, 1, 0, 128),
        { "m_ziplineGrenadeBeginStationEntity", 0x6864, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f },
        { "m_ziplineGrenadeBeginStationAttachmentIndex", 0x6868, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        { "m_freefallState", 0x7b60, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f },
        SendFloat_14034F860("m_skydiveForwardPoseValueTarget", 0x7b48, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_skydiveSidePoseValueTarget", 0x7b54, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_skydiveDiveAngle", 0x7b78, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_skydiveSpeed", 0x7b80, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_skydiveStrafeAngle", 0x7b84, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_skydivePlayerPitch", 0x7b98, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_skydivePlayerYaw", 0x7b9c, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendBool_140E05EF0("m_skydiveIsDiving", 0x7b7c, 1, 0, 128)
    };
    ConstructTable_140350580(&SendTable_1427A0ED0, props + 1, 128, "DT_Player");
    return 1;
}
} // namespace src_m0

// --- Merged from zqsw_send140cc0ca0.cpp ---
namespace src_m1 {
// Server world: registers DT_BaseAnimating network send-table properties.

namespace Send_DT_BaseAnimating
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" void Proxy_140CE0620();
extern "C" void Proxy_14034F7E0();
FORCEINLINE int BitsForCount(unsigned count)
{
    int bits = 0;
    while (count)
    {
        ++bits;
        count >>= 1;
    }
    return bits;
}

struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2 || (options & 0x40000))
                size = width;
            bits = nbits;
            if (codec > 2 && !(options & 0x40000))
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            type = kind;
            offset = at;
            name = label;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        if (nbits <= 0)
            nbits = width * 8;
        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
        encoding = 128;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, Proxy fn)
    {
        Reset();
        name = label;
        table = base;
        type = 10;
        offset = at;
        int options = flags;
        tableProxy = fn;
        encoding = 128;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            options |= 0x100;
        if (!at && fn == Proxy_14034F7D0)
            options |= 0x400;
        flags = options;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table Base_1423A3C20;
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" void Proxy_140CC48B0();
extern "C" void Proxy_140CC4980();
extern "C" void Proxy_140CC49D0();
extern "C" Table Base_14239F240;
extern "C" Table Base_14238B280;
extern "C" void Proxy_140CBF660();
extern "C" Table Base_1423A19E0;
extern "C" void Proxy_140CBF5F0();
extern "C" Table Base_1423A21B0;
extern "C" void Proxy_140CBF6E0();
extern "C" Table SendTable_1423A44F0;
}
using namespace Send_DT_BaseAnimating;

// @decomp va=0x140cc0ca0 symbol=SendInit_DT_BaseAnimating status=cleaned name=SendInit_DT_BaseAnimating subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseAnimating()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr),
        Property("DT_BaseAnimating", &Base_1423A3C20, 0x0, 0x500),
        Property("m_nForceBone", 0xb1c, 4, 8, 0x0, nullptr),
        SendVector_14034FA00("m_vecForce", 0x100b20, 12, -1, 4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_nSkin", 0xb2c, 4, 10, 0x0, nullptr),
        Property("m_skinMod", 0xb30, 2, 16, 0x0, Proxy_14034F780),
        Property("m_nBody", 0xb34, 4, 32, 0x0, nullptr),
        Property("m_camoIndex", 0xb38, 4, 10, 0x0, nullptr),
        Property("m_flModelScale", 0xb44, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendArray_140350190("m_flPoseParameter", 0xd08, 4, 12, Property("m_flPoseParameter", 0xd08, 4, 12, 0x208, nullptr, 1, 3, 0.0f, 1.99951171875f, 2048.0f), Proxy_14034F7D0, 3),
        Property("m_animSequence", 0xfe0, 4, 12, 0x1, Proxy_140CC48B0, 0, 10),
        Property("m_animModelIndex", 0xfe8, 4, 13, 0x0, nullptr),
        Property("m_bSequenceFinished", 0xcf4, 1, 1, 0x1, Proxy_14034F770),
        Property("m_lockedAnimDeltaYaw", 0xcf8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_animPlaybackRate", 0xff4, 4, 10, 0x8, Proxy_140CC4980, 1, 10, 0.0f, 127.875f, 8.0f),
        Property("m_animFrozen", 0xff8, 1, 1, 0x1, Proxy_14034F770),
        Property("m_bClientSideRagdoll", 0x498, 1, 1, 0x1, Proxy_14034F770),
        Property("m_nRagdollImpactFXTableId", 0xb48, 4, BitsForCount(128) + 1, 0x1, nullptr),
        Property("m_flSkyScaleStartValue", 0xb54, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_flSkyScaleEndValue", 0xb58, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_flSkyScaleStartTime", 0xb4c, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_flSkyScaleEndTime", 0xb50, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_nNewSequenceParity", 0xda4, 4, 4, 0x1, Proxy_140CC49D0, 0, 64),
        Property("serveranimdata", &Base_14239F240, 0x0, Proxy_140CE0620),
        Property("m_SequenceTransitioner", &Base_14238B280, 0xb60, Proxy_140CBF660),
        Property("m_passDamageToParent", 0x4ac, 1, 1, 0x1, Proxy_14034F770),
        Property("m_flEstIkOffset", 0xce0, 4, 12, 0x8, nullptr, 1, 128, -85.0f, 84.95849609375f, 24.094118118286133f),
        Property("m_animActive", 0xdc0, 1, 1, 0x1, Proxy_14034F770),
        Property("m_animCollisionEnabled", 0xdc1, 1, 1, 0x1, Proxy_14034F770),
        Property("m_animPlantingEnabled", 0xdc2, 1, 1, 0x1, Proxy_14034F770),
        Property("m_animNetworkFlags", 0xdbc, 4, 17, 0x1, nullptr),
        Property("m_animRelativeData", &Base_1423A19E0, 0xe38, Proxy_140CBF5F0),
        Property("m_syncingWithEntity", 0xec0, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_predictedAnimEventData", &Base_1423A21B0, 0xec8, Proxy_140CBF6E0)
    };
    auto& table = SendTable_1423A44F0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 33;
    table.name = "DT_BaseAnimating";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 34; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_m1
