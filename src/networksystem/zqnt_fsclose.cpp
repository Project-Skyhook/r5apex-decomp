// @decomp-ltcg
#include "tier0/platform.h"
#include <windows.h>
#include <intrin.h>
namespace
{
struct ProfileEntry
{
    byte reserved[8];
    const char* name;
    int depth;
    byte pad14[4];
    bool nested;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[0x88 / 8];
        void (*Shutdown)(MaterialSystem*);
        void* reserved1[(0x400 - 0x90) / 8];
        void (*RunOnRenderThread)(MaterialSystem*, void (*)());
    }* methods;
};
struct WindowSystem
{
    struct Methods
    {
        void* reserved[9];
        void (*Destroy)(WindowSystem*, void**);
    }* methods;
};
struct Client
{
    struct Methods
    {
        void* reserved;
        void (*Close)(Client*);
    }* methods;
};
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" WindowSystem* g_Windows_14D40B350;
extern "C" Client g_Client_14180A080;
extern "C" void* g_MainWindowState_14B383388;
extern "C" HWND g_MainWindow_141741E60;
extern "C" HINSTANCE g_AppInstance_141741E68;
extern "C" bool g_ExternalWindow_141741E8A;
extern "C" void* g_RenderWindow_141741E98;
extern "C" volatile int g_ProfileEntryCount_16069FA80;
extern "C" ProfileEntry** volatile g_ProfileEntries_16069FA90;
extern "C" void FlushRenderWindow_1402803A0();
extern "C" void CGame_DetachFromWindow_140299470();

static FORCEINLINE int CompareName(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

static DECOMP_NOINLINE int FileSystemCompare_140466D30(const char* left, const char* right)
{
    return CompareName(left, right);
}

}

// @decomp va=0x140343be0 symbol=ShutdownGameFileSystem_140343BE0 status=cleaned name=ShutdownGameFileSystem subsys=network
extern "C" DECOMP_NOINLINE void ShutdownGameFileSystem_140343BE0()
{
    if (g_MainWindowState_14B383388)
    {
        g_MaterialSystem_14D40B378->methods->RunOnRenderThread(g_MaterialSystem_14D40B378, FlushRenderWindow_1402803A0);
        if (!g_ExternalWindow_141741E8A)
        {
            CGame_DetachFromWindow_140299470();
            if (g_MainWindow_141741E60)
            {
                DestroyWindow(g_MainWindow_141741E60);
                g_MainWindow_141741E60 = nullptr;
            }
            UnregisterClassW(L"Respawn001", g_AppInstance_141741E68);
        }
        else
        {
            g_MainWindow_141741E60 = nullptr;
            g_ExternalWindow_141741E8A = false;
        }
    }

    if (g_RenderWindow_141741E98)
        g_Windows_14D40B350->methods->Destroy(g_Windows_14D40B350, &g_RenderWindow_141741E98);
    g_AppInstance_141741E68 = nullptr;
    g_MaterialSystem_14D40B378->methods->Shutdown(g_MaterialSystem_14D40B378);

    constexpr const char* scopeName = "COM_ShutdownFileSystem()";
    int count = g_ProfileEntryCount_16069FA80;
    if (count)
    {
        int i = 0;
        if (count > 0)
        {
            ProfileEntry* entry;
            int depth;
            auto* cursor = g_ProfileEntries_16069FA90;
            do
            {
                entry = *cursor;
                depth = _mm_cvtsi128_si32(_mm_cvtsi32_si128(entry->depth));
                if (depth)
                    break;
                ++i;
                ++cursor;
            } while (i < count);

            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(depth)) && FileSystemCompare_140466D30(entry->name, scopeName) && !entry->nested)
            {
                static_cast<volatile ProfileEntry*>(entry)->nested = true;
                count = g_ProfileEntryCount_16069FA80;
            }
        }

        if (count > 0)
        {
            auto* cursor = g_ProfileEntries_16069FA90;
            for (int j = 0; j < count; ++j, ++cursor)
            {
                auto* profile = *cursor;
                if (!CompareName(profile->name, scopeName))
                {
                    --profile->depth;
                    break;
                }
            }
        }
    }
    return g_Client_14180A080.methods->Close(&g_Client_14180A080);
}

extern "C" __declspec(dllexport) int FileSystemCompareNames(const char* a, const char* b)
{
    return FileSystemCompare_140466D30(a, b);
}
