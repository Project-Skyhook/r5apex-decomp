// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA /d2mtschedlimit65535
#include "tier0/platform.h"

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}

namespace Send_DT_Local
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F790();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();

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
        if (kind == 5)
        {
            proxy = fn;
            type = kind;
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
extern "C" Property SendBool_140E05EF0(const char*, int, int, int, int);
extern "C" Property SendFloat_14034F860(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" void AdjustRange_14034F7F0(float*, float*, int, int);

inline void SetRange(Property& p)
{
    AdjustRange_14034F7F0(&p.low, &p.high, p.flags, p.bits);
    unsigned count = p.bits == 32 ? 0xfffffffeu : (1u << p.bits) - 1;
    double range = p.high - p.low;
    p.mode = range < 0.001 ? float(count) : float(count / range);
}
static DECOMP_NOINLINE Property SendQuaternion_14034FC80(const char* name, int offset, int width, int, int, float low, float high, Proxy, byte codec)
{
    Property p(name, offset, width, 32, 4, nullptr, 1, codec, low, high);
    p.type = 6;
    SetRange(p);
    if (p.flags & 0x1026)
        p.bits = 0;
    return p;
}

__declspec(dllexport) Property MakeRotation(const char* name, int offset, int size, float low, float high, byte codec)
{
    return SendQuaternion_14034FC80(name, offset, size, 32, 4, low, high, nullptr, codec);
}

extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);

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

__declspec(dllexport) void SetupTable(Table* table, Property* props, int count, const char* name)
{
    ConstructTable_140350580(table, props, count, name);
}
extern "C" Table SendTable_1427BB1B0;
}
using namespace Send_DT_Local;

// @decomp va=0x140dde990 symbol=SendInit_DT_Local status=cleaned name=SendInit_DT_Local subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_Local()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_iHideHUD", 0x8, 4, 6, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_forceStance", 0x1c, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_nDuckTransitionTimeMsecs", 0x20, 4, 10, 0x10001, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_superJumpsUsed", 0x24, 4, 8, 0x10001, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_duckToggleOn", 0x18, 1, 1, 0x1, Proxy_14034F770, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_flSuitPower", 0x38, 4, 11, 0x10011, nullptr, 1, 128, 0.048828125f, 100.0f, 20.479999542236328f),
        Property("m_flSuitJumpPower", 0x3c, 4, 11, 0x10011, nullptr, 1, 128, 0.048828125f, 100.0f, 20.479999542236328f),
        Property("m_flSuitGrapplePower", 0x40, 4, 11, 0x10011, nullptr, 1, 128, 0.048828125f, 100.0f, 20.479999542236328f),
        Property("m_flFallVelocity", 0x48, 4, 17, 0x10000, nullptr, 1, 128, -4096.0f, 4096.0f, 15.9998779296875f),
        Property("m_jumpedOffRodeo", 0x28, 1, 1, 0x1, Proxy_14034F770, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_jumpPressTime", 0x2c, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_jumpHoldTime", 0x30, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_jetpackActivateTime", 0x34, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_accelScale", 0x60, 4, 10, 0x10009, nullptr, 1, 128, 0.0f, 3.99609375f, 256.0f),
        Property("m_powerRegenRateScale", 0x64, 4, 10, 0x10009, nullptr, 1, 128, 0.0f, 3.99609375f, 256.0f),
        Property("m_dodgePowerDelayScale", 0x68, 4, 10, 0x10009, nullptr, 1, 128, 0.0f, 3.99609375f, 256.0f),
        Property("m_bDrawViewmodel", 0x6c, 1, 1, 0x10001, Proxy_14034F770, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_flStepSize", 0x70, 4, 20, 0x10010, nullptr, 1, 128, 0.0009765625f, 1024.0f, 1024.0f),
        Property("m_bAllowAutoMovement", 0x74, 1, 1, 0x10001, Proxy_14034F770, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_airSlowMoFrac", 0x78, 4, 8, 0x10000, nullptr, 1, 128, 0.0f, 1.0f, 255.0f),
        Property("predictableFlags", 0x7c, 4, 6, 0x10001, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_bitsActiveDevices", 0x80, 4, 4, 0x10001, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_hSkyCamera", 0x84, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.scale", 0x90, 4, 12, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.cellNum", 0x94, 4, 10, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.useWorldFog", 0x98, 1, 1, 0x1, Proxy_14034F770, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.enable", 0xe9, 1, 1, 0x1, Proxy_14034F770, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.botAlt", 0xa8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.topAlt", 0xac, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.halfDistBot", 0xb0, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.halfDistTop", 0xb4, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.distOffset", 0xc0, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.densityScale", 0xc4, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.halfAngleDeg", 0xc8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.distColorStr", 0xb8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.dirColorStr", 0xbc, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.HDRColorScale", 0xcc, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendVector_14034FA00("m_skybox3d.fog.direction", 0x1000d8, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        Property("m_skybox3d.fog.distColor", 0xd0, 4, 32, 0x1, Proxy_14034F790, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_skybox3d.fog.dirColor", 0xd4, 4, 32, 0x1, Proxy_14034F790, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_audio.localSound[0]", 0x148, 12, 0, 0x2, nullptr, 2, 128, 0.0f, -121121.125f, 4294967296.0f),
        SendVector_14034FA00("m_audio.localSound[1]", 0x154, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_audio.localSound[2]", 0x160, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_audio.localSound[3]", 0x16c, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_audio.localSound[4]", 0x178, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_audio.localSound[5]", 0x184, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_audio.localSound[6]", 0x190, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_audio.localSound[7]", 0x19c, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        Property("m_audio.soundscapeIndex", 0x1a8, 4, 17, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_audio.localBits", 0x1ac, 4, 8, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_audio.entIndex", 0x1b0, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        SendFloat_14034F860("m_animNearZ", 0x1b8, 4, 6, 1, 0.0f, 16.0f, nullptr, 128),
        SendVector_14034FA00("m_airMoveBlockPlanes", 0x1bc, 12, -1, 32, 0.0f, -121121.125f, nullptr, 128),
        Property("m_airMoveBlockPlanes", 0x0, 12, 2, 0x0, Proxy_1401B3280, 5, 128, 0.0f, 0.0f, 0.0f),
        Property("m_airMoveBlockPlaneTime", 0x1d4, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_airMoveBlockPlaneCount", 0x1d8, 4, 2, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_queuedMeleePressTime", 0x1dc, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_queuedGrappleMeleeTime", 0x1e0, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        SendBool_140E05EF0("m_disableMeleeUntilRelease", 0x1e5, 1, 0, 128),
        Property("m_meleePressTime", 0x1e8, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_meleeDisabledCounter", 0x1ec, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_meleeInputIndex", 0x1f0, 4, 6, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("lastAttacker", 0x1f4, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f),
        Property("attackedCount", 0x1f8, 4, 4, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trackedChildProjectileCount", 0x1fc, 4, 4, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        SendBool_140E05EF0("m_oneHandedWeaponUsage", 0x200, 1, 0, 128),
        Property("m_flCockpitEntryTime", 0x204, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_ejectStartTime", 0x208, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_disembarkStartTime", 0x20c, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_hotDropImpactTime", 0x210, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_outOfBoundsDeadTime", 0x214, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_objectiveIndex", 0x218, 4, 6, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_objectiveEntity", 0x21c, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f),
        Property("m_objectiveEndTime", 0x220, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_cinematicEventFlags", 0x224, 4, 12, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        SendBool_140E05EF0("m_forcedDialogueOnly", 0x228, 1, 0, 128),
        Property("m_titanBuildTime", 0x22c, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_titanBubbleShieldTime", 0x230, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        SendBool_140E05EF0("m_titanEmbarkEnabled", 0x234, 1, 0, 128),
        SendBool_140E05EF0("m_titanDisembarkEnabled", 0x235, 1, 0, 128),
        Property("m_voicePackIndex", 0x238, 4, 6, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        SendFloat_14034F860("m_playerAnimStationaryGoalFeetYaw", 0x23c, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendBool_140E05EF0("m_playerAnimJumping", 0x240, 1, 0, 128),
        Property("m_playerAnimJumpStartTime", 0x244, 4, 32, 0x0, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        SendBool_140E05EF0("m_playerAnimFirstJumpFrame", 0x248, 1, 0, 128),
        SendBool_140E05EF0("m_playerAnimDodging", 0x249, 1, 0, 128),
        Property("m_playerAnimJumpActivity", 0x24c, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        SendBool_140E05EF0("m_playerAnimLanding", 0x250, 1, 0, 128),
        SendBool_140E05EF0("m_playerAnimShouldLand", 0x251, 1, 0, 128),
        Property("m_playerAnimLandStartTime", 0x254, 4, 32, 0x0, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        SendBool_140E05EF0("m_playerAnimInAirWalk", 0x258, 1, 0, 128),
        SendFloat_14034F860("m_playerAnimPrevFrameSequenceMotionYaw", 0x25c, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        Property("m_playerAnimMeleeParity", 0x260, 4, 4, 0x1, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        Property("m_playerAnimMeleeStartTime", 0x264, 4, 32, 0x0, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        SendQuaternion_14034FC80("m_playerLocalGravityBlendStartRotation", 0x298, 16, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendQuaternion_14034FC80("m_playerLocalGravityBlendEndRotation", 0x2a8, 16, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_playerLocalGravityBlendEndDirection", 0x2b8, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_playerLocalGravityBlendStartTime", 0x2c4, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_playerLocalGravityBlendEndTime", 0x2c8, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        SendFloat_14034F860("m_playerLocalGravityBlendStrength", 0x2cc, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_playerLocalGravityStrength", 0x2d0, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        Property("m_playerLocalGravityType", 0x2d4, 4, 32, 0x0, nullptr, 0, 128, 0.0f, 0.0f, 0.0f),
        SendVector_14034FA00("m_playerLocalGravityPoint", 0x2d8, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_playerLocalGravityLineStart", 0x2e4, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_playerLocalGravityLineEnd", 0x2f0, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_playerLocalGravityEntity", 0x2fc, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f),
        Property("m_playerLocalGravityLineStartEntity", 0x300, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f),
        Property("m_playerLocalGravityLineEndEntity", 0x304, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f),
        Property("m_playerFloatLookStartTime", 0x308, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        Property("m_playerFloatLookEndTime", 0x30c, 4, 32, 0x80000, nullptr, 9, 128, 0.0f, 0.0f, 0.0f),
        SendFloat_14034F860("m_wallrunLatestFloorHeight", 0x310, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_groundNormal", 0x314, 12, -1, 4, 0.0f, -121121.125f, nullptr, 64),
        SendBool_140E05EF0("m_continuousUseBlocked", 0x320, 1, 0, 128),
        Property("m_useEnt", 0x324, 4, 24, 0x1, Proxy_140E05E90, 0, 96, 0.0f, 0.0f, 0.0f)
    };
    ConstructTable_140350580(&SendTable_1427BB1B0, props + 1, 114, "DT_Local");
    return 1;
}
