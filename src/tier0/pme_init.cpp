#include "tier0/pointer_bits.h"
// Engine: Initializes the global PME performance-counter driver singleton.

#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

extern "C"
{
    typedef void* HANDLE;
    typedef unsigned long DWORD;
    typedef int BOOL;
    typedef char CHAR;
    typedef const char* LPCSTR;

    struct OSVERSIONINFOA
    {
        DWORD dwOSVersionInfoSize;
        DWORD dwMajorVersion;
        DWORD dwMinorVersion;
        DWORD dwBuildNumber;
        DWORD dwPlatformId;
        CHAR szCSDVersion[128];
    };

    __declspec(dllimport) BOOL __stdcall GetVersionExA(OSVERSIONINFOA* lpVersionInformation);
    __declspec(dllimport) HANDLE __stdcall CreateFileA(
        LPCSTR lpFileName,
        DWORD dwDesiredAccess,
        DWORD dwShareMode,
        void* lpSecurityAttributes,
        DWORD dwCreationDisposition,
        DWORD dwFlagsAndAttributes,
        HANDLE hTemplateFile);
    __declspec(dllimport) BOOL __stdcall DeviceIoControl(
        HANDLE hDevice,
        DWORD dwIoControlCode,
        void* lpInBuffer,
        DWORD nInBufferSize,
        void* lpOutBuffer,
        DWORD nOutBufferSize,
        DWORD* lpBytesReturned,
        void* lpOverlapped);
}

struct PME;
extern "C" void sub_140466500(PME*);

struct MemAllocVtbl
{
    void* slot0;
    void* (*Alloc)(void*, size_t);
};

struct MemAllocRaw
{
    MemAllocVtbl* vtable;
};

#pragma pack(push, 1)
struct DriverCmd
{
    u32 reg;
    u64 value;
};
#pragma pack(pop)

struct PME
{
    u8 pad0[0x20];
    u32 vendor;
    u8 pad24[0x24];
    u32 cpuid;
    u8 pad4C[0x14];
    HANDLE hDevice;
    u8 bDriverLoaded;
    u8 pad69[7];
    u64 q70;

    __forceinline void Open()
    {
        sub_140466500(this);
        hDevice = nullptr;
        bDriverLoaded = 0;
        q70 = 0;

        if (vendor <= 1)
        {
            OSVERSIONINFOA osvi;
            osvi.dwOSVersionInfoSize = sizeof(osvi);
            GetVersionExA(&osvi);

            if (osvi.dwPlatformId == 2)
                hDevice = CreateFileA("\\\\.\\GDPERF", 0x80000000u, 0, nullptr, 3, 0x80u, nullptr);
            else
                hDevice = CreateFileA("\\\\.\\GDPERF.VXD", 0x80000000u, 0, nullptr, 3, 0x80u, nullptr);

            if (hDevice != reinterpret_cast<HANDLE>(static_cast<u64>(-1)))
            {
                bDriverLoaded = 1;
                if (vendor == 0 && (cpuid & 0xF00u) == 0x600u)
                {
                    DriverCmd cmd1;
                    cmd1.reg = 0x186;
                    cmd1.value = 0x470079;
                    DWORD bytesReturned;
                    DeviceIoControl(hDevice, 0x9C406400u, &cmd1, 12, nullptr, 0, &bytesReturned, nullptr);

                    if (bDriverLoaded && (cpuid & 0xF00u) == 0x600u)
                    {
                        DriverCmd cmd2;
                        cmd2.reg = 0x187;
                        cmd2.value = 0x470079;
                        DWORD bytesReturned2;
                        DeviceIoControl(hDevice, 0x9C406400u, &cmd2, 12, nullptr, 0, &bytesReturned2, nullptr);
                    }
                }
            }
        }
        else
        {
            bDriverLoaded = 0;
        }
    }
};
static_assert(sizeof(PME) == 0x78, "PME size");

extern "C" MemAllocRaw* g_Global_14D40B538;
extern "C" PME* g_Global_14D40BAD8;
extern "C" MemAllocRaw* CreateGlobalMemAlloc();

// @decomp va=0x1404669c0 symbol=Func_1404669C0 status=cleaned name=PME::Init subsys=engine_core
extern "C" DECOMP_NOINLINE PME* Func_1404669C0()
{
    if (!g_Global_14D40BAD8)
    {
        if (!g_Global_14D40B538)
            g_Global_14D40B538 = CreateGlobalMemAlloc();

        PME* pme = static_cast<PME*>(g_Global_14D40B538->vtable->Alloc(g_Global_14D40B538, 0x78));
        if (pme)
        {
            pme->Open();
            g_Global_14D40BAD8 = pme;
            return pme;
        }
        g_Global_14D40BAD8 = nullptr;
        return PointerOps::ThroughSimd(pme);
    }
    return g_Global_14D40BAD8;
}
