// Server CNPC_Bullseye datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace CNPC_BullseyeDataMap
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
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};


extern "C" Map g_Map_14172AF80;
extern "C" Map g_Map_14172BF70;
extern "C" byte g_Ops_14238CE08[];
extern "C" void BullseyeThink_140F511C0();
extern "C" void InputTargeted_140F51790();
extern "C" void InputReleased_140F517F0();

static __forceinline void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}

// @decomp va=0x140f4fe00 symbol=GetBullseyeDataMap_140F4FE00 status=cleaned name=GetBullseyeDataMap subsys=particles
extern "C" Map* GetBullseyeDataMap_140F4FE00(char* storage)
{
    static Names names = { "CNPC_Bullseye", 13, nullptr, 0, 0, 0 };
    g_Map_14172BF70.parent = &g_Map_14172AF80;
    static Field fields[] =
    {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hPainPartner", 0x6650, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnTargeted", 0x6658, 1, 22, "OnTargeted", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnReleased", 0x6680, 1, 22, "OnReleased", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flMinDistValidEnemy", 0x66a8, 1, 6, "mindist", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPerfectAccuracy", 0x66ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fieldOfViewCos", 0x15f8, 1, 4, "minangle", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAlwaysTransmitToClient", 0x66ad, 1, 6, "alwaystransmit", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "BullseyeThink"), 0, 1, 32, nullptr, nullptr, BullseyeThink_140F511C0 },
        { 0, "InputTargeted", 0, 1, 8, "InputTargeted", nullptr, InputTargeted_140F51790 },
        { 0, "InputReleased", 0, 1, 8, "InputReleased", nullptr, InputReleased_140F517F0 },
    };
    g_Map_14172BF70.count = 10;
    g_Map_14172BF70.fields = fields + 1;
    return &g_Map_14172BF70;
}
}
