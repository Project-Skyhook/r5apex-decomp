#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Config { int width, height; };
struct Buffer { void* pad; byte* data; u32 offset; };
using ShowFn = int (*)(void*, int);
struct ShowCommand { ShowFn fn; int* result; void* window; int value; };
struct Allocator { void* (*alloc)(Allocator*, size_t, size_t); };
struct Pool
{
    void* (*alloc)(Pool*);
    void (*free)(Pool*, void*);
    u32 count, stride, shift, used;
    size_t alignment;
    void* memory;
    Allocator* allocator;
};
struct alignas(16) Asset
{
    u32 type, version;
    const char* name;
    __m128i reserved;
    u64 flags;
    Pool* pool;
    u32 size, stride, alignment, mode;
};
extern "C"
{
void* Create_140298C40(Config*);
void Warning_140464C60(const char*, ...);
void Setup_140299F00(void*);
void Setup_1402993B0();
extern int Width_141741E80, Height_141741E84;
extern void* Window_141741E60;
extern ShowFn ShowWindow_141296C38;
extern Buffer* (*Reserve_14C1DF318)(void (*)(), int, int);
extern void (*Commit_14C1DF328)(int);
extern void (*Submit_14C1DF330)();
void Playback_1402A0940();
extern Object* Materials_14D40B378;
extern Allocator Memory_14171C180;
extern Pool TablePool_16705B868, LcdPool_1666EDE48;
extern Asset Table_16723FCF0, Lcd_16723FBF0;
extern byte TableState_167ED8477, LcdState_167ED8473;
void* Alloc_14043BF30(Pool*);
void Free_14043C0F0(Pool*, void*);
void Complete_140297D30();
}
static FORCEINLINE void Register(Pool& pool, Asset& asset, byte& state, const char* name,
    u32 type, u32 count, u32 size, u32 alignment)
{
    pool.alloc = Alloc_14043BF30;
    pool.free = Free_14043C0F0;
    pool.count = count;
    pool.stride = size;
    unsigned long shift;
    pool.shift = _BitScanReverse(&shift, alignment) ? shift : -1;
    pool.used = 0;
    pool.alignment = 8;
    pool.memory = Memory_14171C180.alloc(&Memory_14171C180, 64, 8);
    pool.allocator = &Memory_14171C180;

    asset.type = type;
    asset.version = type == 0x6c627464 ? 1 : 0;
    asset.name = name;
    // Keep each clear local to its registration across allocator calls.
    asset.reserved = type == 0x6c627464 ? _mm_setzero_si128() : _mm_set1_epi32(0);
    asset.flags = 0;
    asset.pool = &pool;
    asset.size = size;
    asset.stride = size;
    asset.alignment = alignment;
    asset.mode = 2;
    state = 0;
}
}

// @decomp va=0x140299100 symbol=GameWindow_140299100 status=cleaned name=GameWindow subsys=engine_core
extern "C" DECOMP_NOINLINE bool GameWindow_140299100(Config* config)
{
    auto* window = Create_140298C40(config);
    if (!window)
    {
        Warning_140464C60("Fatal Error:  Unable to create game window!");
        return false;
    }
    Setup_140299F00(window);
    Setup_1402993B0();
    int h = config->height, w = config->width;
    Width_141741E80 = w;
    Height_141741E84 = h;
    {
        void* hwnd = Window_141741E60;
        int result;
        auto* buffer = Reserve_14C1DF318(Playback_1402A0940, sizeof(ShowCommand), alignof(ShowCommand) - 1);
        auto* cmd = reinterpret_cast<ShowCommand*>(buffer->data + buffer->offset);
        // The final argument occupies a full command slot, including padding.
        memset(reinterpret_cast<byte*>(cmd) + offsetof(ShowCommand, value), 0, sizeof(u64));
        cmd->fn = ShowWindow_141296C38;
        cmd->result = &result;
        cmd->window = hwnd;
        cmd->value = 10;
        Commit_14C1DF328(sizeof(ShowCommand));
        Submit_14C1DF330();
    }
    if (!Call<0x78, bool>(Materials_14D40B378, window, config))
        return false;

    Register(TablePool_16705B868, Table_16723FCF0, TableState_167ED8477, "datatable", 0x6c627464, 40, 40, 8);
    Register(LcdPool_1666EDE48, Lcd_16723FBF0, LcdState_167ED8473, "LCD screen effect", 0x64636c72, 20, 48, 4);
    Complete_140297D30();
    return true;
}
