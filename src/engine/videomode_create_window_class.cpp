// Source Engine: CVideoMode_Common::CreateWindowClass registers the game window class and creates the main HWND.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct WindowConfig
{
    s32 width;       // +0x00
    s32 height;      // +0x04
    u8 pad08[0xc];
    u8 flags;        // +0x14
    u8 pad15[0x27];
};
static_assert(sizeof(WindowConfig) == 0x3c, "WindowConfig size");

struct CommandBuffer
{
    u8 pad00[8];
    u8* base;      // +0x08
    u32 position;  // +0x10
};

struct QueuedCreateWindow
{
    void* (*fn)(WindowConfig*); // +0x00
    void** resultOut;           // +0x08
    WindowConfig config;        // +0x10
    u32 pad4C;                  // +0x4c
};
static_assert(sizeof(QueuedCreateWindow) == 0x50, "QueuedCreateWindow size");

struct KeyValues
{
    unsigned symbol : 24;
    unsigned low : 8;
    char* text;
    wchar_t* wide;
    s64 value;
    size_t reserved;
    union
    {
        unsigned flags;
        struct
        {
            u8 type, options;
            u16 high;
        };
    };
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    size_t extra;
};
static_assert(sizeof(KeyValues) == 0x50, "KeyValues size");

struct KeySystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Alloc)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* slots[7];
        int (*GetSymbol)(KeySystem*, int*, const char*, bool);
    }* methods;
};

struct BaseFileSystem
{
    void* pad;
};

struct FileSystem
{
    struct VTable
    {
        void* pad0[0x130 / 8];
        void* (*RelativePathToFullPath)(FileSystem*, const char*, char*, int); // +0x130
        void* pad138[0x48 / 8];
        void (*FixSlashes)(FileSystem*, char*);                                // +0x180
    }* vtable;
    BaseFileSystem base; // +0x08
};

struct CommandLine
{
    struct VTable
    {
        void* pad0[0x40 / 8];
        int (*ParmValue)(CommandLine*, const char*, int); // +0x40
    }* vtable;
};

struct WndClassExW
{
    u32 cbSize;
    u32 style;
    void* lpfnWndProc;
    s32 cbClsExtra;
    s32 cbWndExtra;
    void* hInstance;
    void* hIcon;
    void* hCursor;
    void* hbrBackground;
    const wchar_t* lpszMenuName;
    const wchar_t* lpszClassName;
    void* hIconSm;
};
static_assert(sizeof(WndClassExW) == 0x50, "WndClassExW size");

struct Rect
{
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};
}

extern "C" int (*g_IsQueued_14C1DF2F8)();
extern "C" CommandBuffer* (*g_Reserve_14C1DF318)(void (*)(), int, int);
extern "C" void (*g_Commit_14C1DF328)(int);
extern "C" void (*g_Flush_14C1DF330)();
extern "C" void Queue_InvokeBlock_1402A0910();

extern "C" KeySystem g_Keys_141F105C0;
extern "C" FileSystem* g_FileSystem_14171A598;
extern "C" void* g_hInstance_141741E68;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" u8 g_CommandLineReady_167208B0D;

extern "C" void* g_DefWindowProcW_141296CB8;
extern "C" void* (*g_LoadCursorW_141296AA0)(void*, const wchar_t*);
extern "C" void* (*g_LoadImageW_141296CA0)(void*, const char*, u32, s32, s32, u32);
extern "C" void* (*g_GetModuleHandleW_1412968C8)(const wchar_t*);
extern "C" void* (*g_LoadIconW_141296B00)(void*, const wchar_t*);
extern "C" int (*g_UnregisterClassW_141296C50)(const wchar_t*, void*);
extern "C" u16 (*g_RegisterClassExW_141296C40)(const WndClassExW*);
extern "C" int (*g_GetSystemMetrics_141296C58)(int);
extern "C" int (*g_AdjustWindowRectEx_141296CB0)(Rect*, u32, int, u32);
extern "C" int (*g_MultiByteToWideChar_141296900)(u32, u32, const char*, int, wchar_t*, int);
extern "C" void* (*g_CreateWindowExW_141296C60)(u32, const wchar_t*, const wchar_t*, u32, int, int, int, int, void*, void*, void*, void*);

extern "C" bool LoadFromFile_140473670(KeyValues*, BaseFileSystem*, const char*, const char*, void*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void DestroyKeyValues_140473210(KeyValues*);
extern "C" char* strncpy_1411BD6D0(char*, const char*, size_t);

// @decomp va=0x140298c40 symbol=CVideoMode_Common__CreateWindowClass_140298C40 status=cleaned name=CVideoMode_Common::CreateWindowClass subsys=engine_core
extern "C" DECOMP_NOINLINE void* CVideoMode_Common__CreateWindowClass_140298C40(WindowConfig* config)
{
    if (g_IsQueued_14C1DF2F8())
    {
        void* result;
        alignas(16) WindowConfig copy = *config;
        CommandBuffer* buf = g_Reserve_14C1DF318(Queue_InvokeBlock_1402A0910, sizeof(QueuedCreateWindow), 7);
        QueuedCreateWindow* cmd = reinterpret_cast<QueuedCreateWindow*>(buf->base + buf->position);
        memset(cmd, 0, sizeof(QueuedCreateWindow));
        cmd->fn = CVideoMode_Common__CreateWindowClass_140298C40;
        cmd->resultOut = &result;
        cmd->config = copy;
        g_Commit_14C1DF328(sizeof(QueuedCreateWindow));
        g_Flush_14C1DF330();
        return result;
    }
    else
    {
        char title[256];
    title[0] = '\0';

    KeyValues* kv = g_Keys_141F105C0.methods->Alloc(&g_Keys_141F105C0, sizeof(KeyValues));
    if (kv)
    {
        kv->symbol = 0;
        reinterpret_cast<u8*>(kv)[3] = 0;
        kv->flags = 0;
        kv->child = nullptr;
        kv->peer = nullptr;
        kv->chain = nullptr;
        kv->text = nullptr;
        kv->wide = nullptr;
        kv->value = 0;
        int sym = -1;
        int code = g_Keys_141F105C0.methods->GetSymbol(&g_Keys_141F105C0, &sym, "ModInfo", true);
        kv->symbol = sym;
        reinterpret_cast<u8*>(kv)[3] = static_cast<u8>(code);
        kv->high = static_cast<u16>(code >> 8);
    }
    else
    {
        kv = nullptr;
    }

    BaseFileSystem* baseFs = g_FileSystem_14171A598 ? &g_FileSystem_14171A598->base : nullptr;
    if (LoadFromFile_140473670(kv, baseFs, "gameinfo.txt", nullptr, nullptr))
    {
        const char* name = GetString_140474AE0(kv, "game", "");
        strncpy_1411BD6D0(title, name, sizeof(title));
        title[sizeof(title) - 1] = '\0';
    }
    if (title[0] == '\0')
    {
        strncpy_1411BD6D0(title, "Respawn Entertainment", sizeof(title));
        title[sizeof(title) - 1] = '\0';
    }
    if (kv)
    {
        DestroyKeyValues_140473210(kv);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, kv);
    }

    WndClassExW wc;
    memset(&wc, 0, sizeof(wc));
    wc.hInstance = g_hInstance_141741E68;
    wc.lpfnWndProc = g_DefWindowProcW_141296CB8;
    wc.cbSize = sizeof(wc);
    wc.style = 0x28;
    wc.lpszClassName = L"Respawn001";
    wc.hCursor = g_LoadCursorW_141296AA0(nullptr, reinterpret_cast<const wchar_t*>(0x7f00));

    char iconPath[260];
    if (g_FileSystem_14171A598->vtable->RelativePathToFullPath(g_FileSystem_14171A598, "resource/game_x64.ico", iconPath, sizeof(iconPath)))
    {
        g_FileSystem_14171A598->vtable->FixSlashes(g_FileSystem_14171A598, iconPath);
        wc.hIcon = g_LoadImageW_141296CA0(nullptr, iconPath, 1, 0, 0, 0x50);
    }
    else
    {
        wc.hIcon = g_LoadIconW_141296B00(g_GetModuleHandleW_1412968C8(nullptr), reinterpret_cast<const wchar_t*>(0x65));
    }

    g_UnregisterClassW_141296C50(L"Respawn001", g_hInstance_141741E68);
    g_RegisterClassExW_141296C40(&wc);

    bool borderless = (config->flags & 2) != 0;
    u32 style = borderless ? 0x84000000u : 0x84ca0000u;
    u32 exStyle = borderless ? 0x40000u : 0x40300u;
    s32 height = config->height;
    s32 width = config->width;
    int screenW = g_GetSystemMetrics_141296C58(0);
    int screenH = g_GetSystemMetrics_141296C58(1);

    Rect rc;
    rc.left = (screenW - width) / 2;
    rc.top = (screenH - height) / 2;
    rc.right = rc.left + width;
    rc.bottom = rc.top + height;
    g_AdjustWindowRectEx_141296CB0(&rc, style, 0, exStyle);

    CommandLine* cmdLine = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    int defX = rc.left > 0 ? rc.left : 0;
    int x = cmdLine->vtable->ParmValue(cmdLine, "-x", defX);
    CommandLine* cmdLine2 = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    int y = cmdLine2->vtable->ParmValue(cmdLine2, "-y", rc.top > 0 ? rc.top : 0);

    wchar_t wTitle[512];
    int winW = rc.right - rc.left;
    int winH = rc.bottom - rc.top;
    g_MultiByteToWideChar_141296900(65001, 0, title, -1, wTitle, 512);
        return g_CreateWindowExW_141296C60(exStyle, L"Respawn001", wTitle, style, x, y, winW, winH, nullptr, nullptr, g_hInstance_141741E68, nullptr);
    }
}
