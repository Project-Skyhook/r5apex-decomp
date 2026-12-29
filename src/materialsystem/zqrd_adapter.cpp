#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
static FORCEINLINE void Copy(char* dst, const char* src)
{
    size_t i = 0;
    do
    {
        dst[i] = src[i];
    } while (src[i++]);
}
struct Settings
{
    char path[260];
    char pathId[68];
    void* output;
    int vendorId, deviceId;
    u64 reserved;
    s64 memory, videoMemory;
    union { __m128i storage; struct { void* data; u64 allocated; }; };
    s64 grow;
    int count;
    void* elements;
    FORCEINLINE void Purge()
    {
        if (grow >= 0)
        {
            if (data)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = InitAllocator_140462930();
                g_Allocator_14D40B538->Free(data);
                data = nullptr;
            }
            allocated = 0;
        }
    }
};
struct Memory { u32 length, load; u64 total, other[6]; };
struct Adapter { byte name[512]; int vendor, device; byte pad[28]; };
struct MaterialSystem { byte pad[0x8f8]; int adapter; };
extern "C" Adapter g_Adapters_163F0EA70[];
extern "C" u64 g_VideoBytes_163F0F300[];
extern "C" u32 g_CurrentAdapter_163F0F324;
extern "C" __declspec(dllimport) int GlobalMemoryStatusEx(Memory*);
extern "C" bool LoadHardwareSettings_1403662E0(Settings*);
}

// @decomp va=0x1403c9b50 symbol=LoadAdapterSettings_1403C9B50 status=cleaned name=LoadAdapterSettings subsys=rendering
extern "C" DECOMP_NOINLINE bool LoadAdapterSettings_1403C9B50(MaterialSystem* self, void*, void* output)
{
    Adapter adapter = g_Adapters_163F0EA70[self->adapter];
    Memory status;
    Settings settings;
    settings.storage = _mm_setzero_si128();
    settings.grow = 0;
    settings.count = 0;
    Copy(settings.path, "..\\cfg\\dxsupport.cfg");
    Copy(settings.pathId, "GAME");
    settings.vendorId = adapter.vendor;
    settings.deviceId = adapter.device;
    settings.output = output;
    status.length = sizeof(status);
    GlobalMemoryStatusEx(&status);
    settings.memory = status.total >> 20;
    settings.videoMemory = int(g_VideoBytes_163F0F300[g_CurrentAdapter_163F0F324] >> 20);
    bool ok = LoadHardwareSettings_1403662E0(&settings);
    settings.count = 0;
    settings.Purge();
    settings.Purge();
    return ok;
}

