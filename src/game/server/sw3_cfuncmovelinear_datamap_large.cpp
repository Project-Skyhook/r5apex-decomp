// Server CFuncMoveLinear datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace CFuncMoveLinearDataMap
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

static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141728090;
extern "C" Map g_Map_14172AEC0;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_140D53230();
extern "C" void Input_140D535D0();
extern "C" void Input_140D536B0();
extern "C" void Input_140D53790();
extern "C" void Input_140D53930();

// @decomp va=0x140d52ca0 symbol=GetFuncMoveLinearDataMap status=cleaned name=GetFuncMoveLinearDataMap subsys=server_and_world
extern "C" Map* GetFuncMoveLinearDataMap(char* storage)
{
    static Names names = { "CFuncMoveLinear", 15, nullptr, 0, 0, 0 };
    g_Map_141728090.parent = &g_Map_14172AEC0;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecMoveDir", 0xb90, 1, 6, "movedir", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 19, "m_soundStart", 0xba0, 1, 6, "StartSound", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 19, "m_soundStop", 0xba8, 1, 6, "StopSound", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 19, "m_currentSound", 0xbb0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flBlockDamage", 0xbb8, 1, 6, "BlockDamage", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flStartPosition", 0xbbc, 1, 6, "StartPosition", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flMoveDistance", 0xbc0, 1, 6, "MoveDistance", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputOpen", 0x0, 1, 8, "Open", nullptr, Input_140D535D0, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputClose", 0x0, 1, 8, "Close", nullptr, Input_140D536B0, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "InputSetPosition", 0x0, 1, 8, "SetPosition", nullptr, Input_140D53790, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "InputSetSpeed", 0x0, 1, 8, "SetSpeed", nullptr, Input_140D53930, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnFullyOpen", 0xbc8, 1, 22, "OnFullyOpen", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnFullyClosed", 0xbf0, 1, 22, "OnFullyClosed", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "StopMoveSound"), 0x0, 1, 32, nullptr, nullptr, Input_140D53230 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_141728090.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_141728090.fields = &fields[1];
    }
    else
    {
        g_Map_141728090.count = 1;
        g_Map_141728090.fields = fields;
    }
    return &g_Map_141728090;
}
}
