// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: GetZiplineDataMap implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140FCFB30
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

extern "C" byte methods_1415A2B28[];

struct VectorOps
{
    void* methods;
    VectorOps() : methods(methods_1415A2B28) { (void)__readeflags(); }
};

static FORCEINLINE void* SaveOps()
{
    static VectorOps ops;
    return &ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172C4B0;
extern "C" Map g_Map_14172C530;
extern "C" void Input_140FD3A50();
}
using namespace EntityFields_140FCFB30;

// @decomp va=0x140fcfb30 symbol=GetZiplineDataMap status=cleaned name=GetZiplineDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetZiplineDataMap(char* storage)
{
    static Names names = { "CZipline", 8, nullptr, 0, 0, 0 };
    g_Map_14172C4B0.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_ziplinePhysics", 0xb10, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172C530, 848, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ziplineMaterialIndex", 0xe60, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_prevZipline", 0xe64, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_nextZipline", 0xe68, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_detachEndOnUse", 0xe6c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_dropToBottom", 0xe6d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineAutoDetachDistance", 0xe70, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ziplineVerticalPushOffInDirectionX", 0xe74, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ziplineVerticalPreserveVelocity", 0xe75, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineWidth", 0xe78, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ziplineEnabled", 0xe7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplineRestPositions", 0xe80, 16, 2, nullptr, nullptr, nullptr, nullptr, 192, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numZiplineRestPositions", 0xf40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineFadeDist", 0xf44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineSpeedScale", 0xf48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_detachEndOnSpawn", 0xf4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numZiplinePoints", 0xf50, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplinePositions", 0xf54, 16, 2, nullptr, nullptr, nullptr, nullptr, 192, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineDistances", 0x1014, 15, 2, nullptr, nullptr, nullptr, nullptr, 60, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ziplineRestingEnabled", 0x1050, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_initialZiplineRestPositions", 0x1058, 1, 2, nullptr, SaveOps(), nullptr, nullptr, 232, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_restStartTime", 0x1140, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_breakable", 0x1144, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_breakableBasePosition", 0x1148, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "ZiplineThink"), 0, 1, 32, nullptr, nullptr, Input_140FD3A50 },
    };
    g_Map_14172C4B0.count = 25;
    g_Map_14172C4B0.fields = fields + 1;
    return &g_Map_14172C4B0;
}
