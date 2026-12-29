// Weapons and combat: registers DT_WeaponPlayerData network send-table properties.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace Send_DT_WeaponPlayerData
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

        if (fn == Proxy_14034F770 && options)
        {
            encoding = codec;
            proxy = Proxy_14034F7A0;
        }
        else
        {
            if (fn == Proxy_14034F780 && options)
                proxy = Proxy_14034F7B0;
            else
                proxy = fn;
            encoding = codec;
        }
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
extern "C" Property SendFloat_14034F860(const char*, int, int, int, int, float, float, Proxy, byte);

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

extern "C" Table SendTable_1427D4100;
}
using namespace Send_DT_WeaponPlayerData;

// @decomp va=0x140fed870 symbol=SendInit_DT_WeaponPlayerData status=cleaned name=SendInit_DT_WeaponPlayerData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_WeaponPlayerData()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr),
        Property("m_moveSpread", 0x8, 4, 10, 0x0, nullptr, 1, 128, 0.0f, 180.0f, 5.683333396911621f),
        Property("m_spreadStartTime", 0xc, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_spreadStartFracHip", 0x10, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_spreadStartFracADS", 0x14, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_kickSpreadHipfire", 0x18, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_kickSpreadADS", 0x1c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_kickTime", 0x20, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_kickScaleBasePitch", 0x24, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_kickScaleBaseYaw", 0x28, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_kickPatternScaleBase", 0x2c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_kickSpringHeatBaseTime", 0x30, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_kickSpringHeatBaseValue", 0x34, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_semiAutoTriggerHoldTime", 0x38, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_semiAutoTriggerDown", 0x3c, 1, 1, 0x1, Proxy_14034F770),
        Property("m_pendingTriggerPull", 0x3d, 1, 1, 0x1, Proxy_14034F770),
        Property("m_semiAutoNeedsRechamber", 0x3e, 1, 1, 0x1, Proxy_14034F770),
        Property("m_pendingReloadAttempt", 0x3f, 1, 1, 0x1, Proxy_14034F770),
        Property("m_offhandHybridNormalMode", 0x40, 1, 1, 0x1, Proxy_14034F770),
        Property("m_pendingoffhandHybridToss", 0x41, 1, 1, 0x1, Proxy_14034F770),
        Property("m_fastHolster", 0x42, 1, 1, 0x1, Proxy_14034F770),
        Property("m_didFirstDeploy", 0x43, 1, 1, 0x1, Proxy_14034F770),
        Property("m_shouldCatch", 0x44, 1, 1, 0x1, Proxy_14034F770),
        Property("m_clipModelIsHidden", 0x45, 1, 1, 0x1, Proxy_14034F770),
        Property("m_segmentedReloadEndSeqRequired", 0x46, 1, 1, 0x1, Proxy_14034F770),
        Property("m_reloadStartedEmpty", 0x47, 1, 1, 0x1, Proxy_14034F770),
        Property("m_segmentedAnimStartedOneHanded", 0x48, 1, 1, 0x1, Proxy_14034F770),
        Property("m_segmentedReloadCanRestartLoop", 0x49, 1, 1, 0x1, Proxy_14034F770),
        Property("m_segmentedReloadLoopFireLocked", 0x4a, 1, 1, 0x1, Proxy_14034F770),
        SendArray_140350190("m_realtimeModCmds", 0x4b, 1, 8, Property("m_realtimeModCmds", 0x4b, 1, 8, 0x0, Proxy_14034F770), Proxy_14034F7D0, 128),
        Property("m_realtimeModCmdHead", 0x53, 1, BitsForCount(4), 0x1, Proxy_14034F770),
        Property("m_realtimeModCmdCount", 0x54, 1, BitsForCount(4) + 1, 0x1, Proxy_14034F770),
        Property("m_customActivityAttachedModelIndex", 0x58, 4, 13, 0x0, nullptr),
        Property("m_customActivityAttachedModelAttachmentIndex", 0x5c, 4, 6, 0x0, nullptr),
        Property("m_fireRateLerp_startTime", 0x60, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_fireRateLerp_startFraction", 0x64, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_fireRateLerp_stopTime", 0x68, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_fireRateLerp_stopFraction", 0x6c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_chargeAnimIndex", 0x70, 4, 3, 0x1, nullptr),
        Property("m_chargeAnimIndexOld", 0x74, 4, 3, 0x1, nullptr),
        Property("m_proScreen_owner", 0x78, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_proScreen_int0", 0x7c, 4, 32, 0x0, nullptr),
        Property("m_proScreen_int1", 0x80, 4, 32, 0x0, nullptr),
        Property("m_proScreen_int2", 0x84, 4, 32, 0x0, nullptr),
        Property("m_proScreen_float0", 0x88, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_proScreen_float1", 0x8c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_proScreen_float2", 0x90, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_reloadMilestone", 0x94, 4, 3, 0x1, nullptr),
        Property("m_rechamberMilestone", 0x98, 4, 2, 0x1, nullptr),
        Property("m_cooldownMilestone", 0x9c, 4, 2, 0x1, nullptr),
        Property("m_fullReloadStartTime", 0xa0, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_scriptTime0", 0xa4, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_scriptFlags0", 0xa8, 4, 32, 0x0, nullptr),
        Property("m_scriptInt0", 0xac, 4, 32, 0x0, nullptr),
        SendFloat_14034F860("m_curZoomFOV", 0xb0, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_targetZoomFOV", 0xb4, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_zoomFOVLerpTime", 0xb8, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        Property("m_zoomFOVLerpEndTime", 0xbc, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_latestDryfireTime", 0xc0, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_requestedAttackEndTime", 0xc4, 4, 32, 0x80000, nullptr, 9, 128),
        Property("m_currentAltFireAnimIndex", 0xc8, 4, 2, 0x1, nullptr),
        Property("m_legendaryModelIndex", 0xcc, 4, 32, 0x0, nullptr),
        Property("m_charmModelIndex", 0xd0, 4, 32, 0x0, nullptr),
        Property("m_charmAttachment", 0xd4, 4, 32, 0x0, nullptr),
        Property("m_charmScriptIndex", 0xd8, 4, 32, 0x0, nullptr)
    };
    ConstructTable_140350580(&SendTable_1427D4100, props + 1, 64, "DT_WeaponPlayerData");
    return 1;
}


