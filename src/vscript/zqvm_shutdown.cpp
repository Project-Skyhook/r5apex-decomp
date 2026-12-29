// Origin SDK: shuts down the OriginSDK session and cleans up resources.
// @decomp-flags /EHsc /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace OriginShutdown
{
    struct Entry { Entry* left; byte pad[24]; size_t key; };
    struct SDK
    {
        u64 state;
        Entry* head;
        size_t count;
        byte rest[0x28];
        byte mutex[0x50];
        byte gap[0x50];
        byte channel[0xd0];
        byte transport[0x68];
        byte transportMutex[0x50];
        byte padding[0xd8];
        byte queue[0x28];
    };
    extern int Lock_141159080(void*);
    extern int Unlock_1411590E0(void*);
    extern void Throw_141158BA8(int);
    extern int Notify_1410D99E0(SDK*, bool);
    extern bool Connected_1410E8BB0(void*);
    extern void Disconnect_1410B0140(SDK*);
    extern void ClearChannel_1410F9860(void*);
    extern void ClearQueue_1410B1C00(void*);
    extern void ClearCallbacks_1410D01F0(SDK*);
    extern void Release_1410A9340(SDK*, size_t);
    extern "C" int g_ShutdownLine_1417100D0;
    extern "C" const char* OriginErrorText_1410E8530(int);
    extern "C" int OriginReport_1410E8560(int, const char*, const char*, int, const char*);

    struct Guard
    {
        void* mutex;
        Guard(void* m, bool save = false)
        {
            if (save)
                *reinterpret_cast<void* volatile*>(&mutex) = m;
            mutex = m;
            if (int e = Lock_141159080(m))
                [=]() noexcept { Throw_141158BA8(e); }();
        }
        ~Guard() { if (int e = Unlock_1411590E0(mutex)) Throw_141158BA8(e); }
    };

    FORCEINLINE int Report(int code, int line)
    {
        return OriginReport_1410E8560(code, OriginErrorText_1410E8530(code),
            R"(c:\depot\r5dev\thirdparty\origin-10.6.2.7\src\impl\originsdkimpl.cpp)",
            line, "Origin::OriginSDK::Shutdown");
    }

    // @decomp va=0x1410affa0 symbol=OriginShutdownSDK status=cleaned name=Origin::OriginSDK::Shutdown subsys=squirrel_vm
    extern "C" int OriginShutdownSDK(SDK* sdk)
    {
        if (Notify_1410D99E0(sdk, true))
        {
            Report(0x400a0010, g_ShutdownLine_1417100D0 + 5);
            Notify_1410D99E0(sdk, false);
        }
        if (Connected_1410E8BB0(sdk->transport))
        {
            bool leaked = false;
            Disconnect_1410B0140(sdk);
            ClearChannel_1410F9860(sdk->channel);
            {
                Guard lock(sdk->transportMutex);
                ClearQueue_1410B1C00(sdk->queue);
            }
            ClearCallbacks_1410D01F0(sdk);
            {
                Guard lock(sdk->mutex, true);
                while (sdk->count > 0)
                {
                    leaked = true;
                    u64 rawHead;
                    _addcarry_u64(0, reinterpret_cast<u64>(sdk->head), 0, &rawHead);
                    auto head = reinterpret_cast<Entry*>(rawHead);
                    auto left = head->left;
                    Release_1410A9340(sdk, left->key);
                }
            }
            if (leaked)
                return Report(0xa3010003, g_ShutdownLine_1417100D0 + 37);
            return Report(0, g_ShutdownLine_1417100D0 + 39);
        }
        return Report(0xa0010000, g_ShutdownLine_1417100D0 + 42);
    }
}
