// @decomp-flags /homeparams
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace SurfaceStartup
{
// The constructor reuses its first argument slot for the parsed icon ID.
union IconRequest
{
    u64 value;
    unsigned long id;
};
struct VersionInfo
{
    u32 size, major, minor, build, platform;
    char description[128];
};
struct WindowClass
{
    u32 style;
    s64 (*callback)(void*, u32, u64, s64);
    int classExtra, windowExtra;
    void* instance;
    void* icon;
    void* cursor;
    void* background;
    const char* menu;
    const char* name;
};
struct Surface
{
    void* methods[3];
    void (*destroy)();
    __m128i storage;
    u64 allocated;
    u32 head, invalid;
    void* tree;
    byte pad[32];
    void* data;
    __m128i vector;
    int count;
    void* context;
    VersionInfo version;
    bool modern;
    void* entries;
    __m128i slots;
    int size;
    int reserved;
    int state;
    byte gap[12];
    void* window;
    bool active, enabled, visible;
    u32 values[2];
    void* parent;
    void (*compare)();
    __m128i pool;
    u64 used;
    int index, limit;
    s64 handle;
    void* memory;
    bool pending;
    byte pad2[3];
    bool busy;
    void* panel;
    bool locked;
    u32 coords[2];
    void (*less)();
    void* link;
    __m128i buffer;
    u32 start, end;
    void* root;
};
static_assert(offsetof(Surface, version) == 0x90 && offsetof(Surface, pool) == 0x180 && sizeof(Surface) == 0x200, "Surface layout");
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};

extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" Surface System_1641E5540;
extern "C" byte Methods_141398E90[], Methods_141398460[], Methods_141398670[];
extern "C" void Destroy_1401B3420();
// The two container comparators share one implementation.
extern "C" void Compare_140206820();
extern "C" void CompareKeys_140206820();
extern "C" s64 WindowProc_140519350(void*, u32, u64, s64);
extern "C" void* Cursors_167F4FDA8[14];
extern "C" WindowClass Class_14D410980;
extern "C" u32 Shutdown_14D4109C8;
extern "C" bool Flag_16721506E;
extern "C" const char* GetEnvironment_1411BB8F0(const char*);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" __declspec(dllimport) void* LoadCursorA(void*, const char*);
extern "C" __declspec(dllimport) void* LoadIconA(void*, const char*);
extern "C" __declspec(dllimport) void* GetModuleHandleA(const char*);
extern "C" __declspec(dllimport) u16 RegisterClassA(const WindowClass*);
extern "C" __declspec(dllimport) u32 RegisterWindowMessageA(const char*);
extern "C" __declspec(dllimport) int CoInitialize(void*);
extern "C" __declspec(dllimport) int GetVersionExA(VersionInfo*);
}
using namespace SurfaceStartup;

// @decomp va=0x1405137b0 symbol=ConstructSurface_1405137B0 status=cleaned name=ConstructWin32Surface subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Surface* ConstructSurface_1405137B0(IconRequest request)
{
    Surface& s = System_1641E5540;
    s.allocated = 0;
    s.methods[0] = Methods_141398E90;
    s.methods[1] = Methods_141398460;
    s.methods[2] = Methods_141398670;
    s.destroy = Destroy_1401B3420;
    __m128i zero = _mm_xor_si128(s.storage, s.storage);
    s.storage = zero;
    s.head = 0xffff;
    s.invalid = -1;
    s.tree = nullptr;
    s.data = nullptr;
    s.vector = zero;
    s.count = 0;
    s.entries = nullptr;
    s.slots = zero;
    s.size = 0;
    s.compare = Compare_140206820;
    s.pool = _mm_set_epi32(0,128,0,0);
    s.used = 0;

    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    s.pool.m128i_u64[0] = reinterpret_cast<u64>(Memory_14D40B538->Alloc(0x2c00));
    s.memory = reinterpret_cast<void*>(s.pool.m128i_u64[0]);
    s.index = -1;
    s.limit = 0;
    s.less = CompareKeys_140206820;
    s.handle = -1;
    s.busy = false;
    s.panel = nullptr;
    s.locked = false;
    s.coords[0] = 0;
    s.coords[1] = 0;
    s.link = nullptr;
    s.buffer = _mm_xor_si128(s.buffer, s.buffer);
    s.start = 0xffff;
    s.end = -1;
    s.root = nullptr;
    s.context = nullptr;
    s.parent = nullptr;

    Cursors_167F4FDA8[0] = nullptr;
    Cursors_167F4FDA8[1] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f00));
    Cursors_167F4FDA8[2] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f01));
    Cursors_167F4FDA8[3] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f02));
    Cursors_167F4FDA8[4] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f8a));
    Cursors_167F4FDA8[5] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f03));
    Cursors_167F4FDA8[6] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f04));
    Cursors_167F4FDA8[7] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f82));
    Cursors_167F4FDA8[8] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f83));
    Cursors_167F4FDA8[9] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f84));
    Cursors_167F4FDA8[10] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f85));
    Cursors_167F4FDA8[11] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f86));
    Cursors_167F4FDA8[12] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f88));
    Cursors_167F4FDA8[13] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f89));

    WindowClass& wc = Class_14D410980;
    memset(&wc, 0, sizeof(wc));
    wc.callback = WindowProc_140519350;
    wc.style = 11;
    wc.instance = GetModuleHandleA(nullptr);

    unsigned long icon = 101;
    if (const char* value = GetEnvironment_1411BB8F0("__STEAM_BOOTSTRAPPER_ICON_ID__"))
    {
        request.id = 0;
        if (Scan_1401DBD60(value, "%lu", &request.id) == 1 && request.id > icon)
            icon = request.id;
    }
    wc.icon = LoadIconA(wc.instance, reinterpret_cast<const char*>(static_cast<u16>(icon)));
    wc.name = "Surface";
    RegisterClassA(&wc);
    Shutdown_14D4109C8 = RegisterWindowMessageA("ShutdownValvePlatform");

    Flag_16721506E = false;
    s.pending = false;
    s.state = 0;
    s.window = nullptr;
    s.active = true;
    s.enabled = true;
    s.visible = true;

    CoInitialize(nullptr);
    s.version.size = sizeof(s.version);
    GetVersionExA(&s.version);
    s.modern = s.version.major >= 5;
    s.values[0] = 0;
    s.values[1] = 0;
    return &s;
}
