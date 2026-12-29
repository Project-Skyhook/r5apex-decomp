// Server send init dt player anim view entity data.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace Send_DT_Player_AnimViewEntityData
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
extern "C" Table SendTable_1427AB940;
}
using namespace Send_DT_Player_AnimViewEntityData;

// @decomp va=0x140dcaee0 symbol=SendInit_DT_Player_AnimViewEntityData status=cleaned name=SendInit_DT_Player_AnimViewEntityData subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_Player_AnimViewEntityData()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "animViewEntityHandle", 0x8, 4, 24, 0x10001, Proxy_140E05E90, 0, 96 },
        { "animViewEntityAngleLerpInDuration", 0xc, 4, 0, 0x10004, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "animViewEntityOriginLerpInDuration", 0x10, 4, 0, 0x10004, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "animViewEntityLerpOutDuration", 0x14, 4, 0, 0x10004, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "animViewEntityStabilizePlayerEyeAngles", 0x18, 1, 1, 0x10001, Proxy_14034F770 },
        { "animViewEntityThirdPersonCameraParity", 0x1c, 4, 4, 0x10001, nullptr },
        SendArray_140350190("animViewEntityThirdPersonCameraAttachment", 0x20, 4, 6, Property("animViewEntityThirdPersonCameraAttachment", 0x20, 4, 32, 0x10000, nullptr), Proxy_14034F7D0, 128),
        { "animViewEntityNumThirdPersonCameraAttachments", 0x38, 4, 32, 0x10000, nullptr },
        { "animViewEntityThirdPersonCameraVisibilityChecks", 0x3c, 1, 1, 0x10001, Proxy_14034F770 },
        { "animViewEntityDrawPlayer", 0x3d, 1, 1, 0x10001, Proxy_14034F770 },
        { "fovTarget", 0x40, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "fovSmoothTime", 0x44, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "animViewEntityParity", 0x48, 4, 4, 0x10001, nullptr }
    };
    auto& table = SendTable_1427AB940;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 13;
    table.name = "DT_Player_AnimViewEntityData";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 14; ++i)
        props[i].owner = &table;
    return 1;
}
