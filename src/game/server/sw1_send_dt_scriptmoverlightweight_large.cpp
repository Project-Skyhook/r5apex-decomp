// Server send init dt script mover lightweight.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace Send_DT_ScriptMoverLightweight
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
            if (codec <= 2 || options == 0x4000c)
                size = width;
            bits = nbits;
            if (codec > 2 && options != 0x4000c)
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
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" void Proxy_14034F6E0();
extern "C" void Proxy_140C29520();
extern "C" void Proxy_140C296C0();
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" Table g_Table_142389E40;

static DECOMP_NOINLINE void ConstructTable_140350580(Table* table, Property* props, int count, const char* name)
{
    table->flags &= 0xfc;
    table->name = name;
    table->data = nullptr;
    table->properties = props;
    table->count = count;
    table->precalc = nullptr;
    table->state = 0;
    table->index = -1;
    for (int i = 0; i < count; ++i)
        props[i].owner = table;
    table->storage[1] = 0;
    table->storage[0] = 0;
    table->storage[2] = 0;
    table->storage[4] = 0;
    table->storage[3] = 0;
    table->storage[5] = 0;
}
}
using namespace Send_DT_ScriptMoverLightweight;

// @decomp va=0x140c297d0 symbol=SendInit_DT_ScriptMoverLightweight status=cleaned name=SendInit_DT_ScriptMoverLightweight subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_ScriptMoverLightweight()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_useNonPhysicsMoveInterpolation", 0x15e0, 1, 1, 0x1, Proxy_14034F770, 0, 128),
        Property("m_moveModeNonPhysics", 0x14dc, 4, 3, 0x1, nullptr, 0, 128),
        Property("m_moveModeIsLocal", 0x14e0, 1, 1, 0x1, Proxy_14034F770, 0, 128),
        SendVector_14034FA00("m_moveToStartPos", 0x1014e4, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_moveToEndPos", 0x1014f0, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_moveToTimeStart", 0x14fc, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_moveToTimeEnd", 0x1500, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_moveToTimeEaseIn", 0x1504, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_moveToTimeEaseOut", 0x1508, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendVector_14034FA00("m_moveVelocity", 0x10150c, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_moveGravity", 0x101518, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_trainStartTime", 0x1524, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_trainStopTime", 0x1528, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_trainStartDistance", 0x152c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainCurrentNode", 0x1530, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_trainStopNode", 0x1534, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_trainInitialSpeed", 0x1538, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainGoalSpeed", 0x153c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainAcceleration", 0x1540, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainLastNode", 0x1544, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_trainLastDistance", 0x1548, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainLastSpeed", 0x154c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainFollowMover", 0x1550, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_trainFollowDistance", 0x1554, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendArray_140350190("m_trainBreadcrumb", 0x1558, 4, 8, Property("m_trainBreadcrumb", 0x1558, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        Property("m_trainBreadcrumbBegin", 0x1578, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_trainBreadcrumbCount", 0x157c, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_trainAutoRollStrength", 0x1580, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainAutoRollLookAheadDistance", 0x1584, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainAutoRollMax", 0x1588, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_moverNetworkCellX", 0x15e4, 4, 6, 0x1, Proxy_140CE0880, 0, 32),
        Property("m_moverNetworkCellY", 0x15e8, 4, 6, 0x1, Proxy_140CE0910, 0, 32),
        Property("m_moverNetworkCellZ", 0x15ec, 4, 6, 0x1, Proxy_140CE09A0, 0, 32),
        Property("m_moverNetworkLocalOrigin", 0x5015f0, 12, 11, 0x2000, Proxy_140C29520, 2, 32, 0.0f, -121121.125f, 2047.0f),
        SendVector_14034FA00("m_moverNetworkLinearVelocity", 0x3015fc, 12, 512, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_rotateModeNonPhysics", 0x158c, 4, 3, 0x1, nullptr, 0, 128),
        Property("m_scriptNameIndex", 0x240, 4, 12, 0x1, nullptr, 0, 128),
        Property("m_rotateModeIsLocal", 0x1590, 1, 1, 0x1, Proxy_14034F770, 0, 128),
        Property("m_rotateToTimeStart", 0x15ac, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_rotateToTimeEnd", 0x15b0, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_RotateToAnglesStart", 0x101594, 12, 32, 0x4000c, Proxy_14034F6E0, 2, 128, 0.0f, 360.0f, 11930465.0f),
        Property("m_RotateToAnglesEnd", 0x1015a0, 12, 32, 0x4000c, Proxy_14034F6E0, 2, 128, 0.0f, 360.0f, 11930465.0f),
        Property("m_rotateToTimeEaseIn", 0x15b4, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_rotateToTimeEaseOut", 0x15b8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendVector_14034FA00("m_rotateAxis", 0x1015bc, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_rotateSpeed", 0x15c8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_moverNetworkLocalAngles", 0x301608, 12, 17, 0x40008, Proxy_140C296C0, 2, 1, 0.0f, 359.99725341796875f, 364.0888977050781f),
        SendVector_14034FA00("m_moverNetworkAngularVelocity", 0x1614, 12, 512, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_parentAttachmentType", 0x2f8, 4, 1, 0x1, nullptr, 0, 128),
        Property("m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr, 0, 128),
        Property("m_parentAttachmentHitbox", 0x300, 4, 8, 0x1, nullptr, 0, 128),
        Property("m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr, 0, 128),
        Property("m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780, 0, 128),
        SendFloat_14034F860("m_fadeDist", 0x5c4, 4, 0, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_fEffects", 0xc8, 4, 16, 0x1, nullptr, 0, 128),
        Property("m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr, 0, 128)
    };
    ConstructTable_140350580(&g_Table_142389E40, props + 1, 57, "DT_ScriptMoverLightweight");
    return 1;
}
