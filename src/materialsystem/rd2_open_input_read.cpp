// Source Engine materialsystem: OpenInputReadHandle implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Guid { unsigned long data1; unsigned short data2, data3; unsigned char data4[8]; };
struct DeviceInterface
{
    unsigned long size;
    Guid classGuid;
    unsigned long flags;
    uintptr_t reserved;
};
struct DeviceInterfaceDetail
{
    unsigned long size;
    char path[252];
};
struct HidAttributes
{
    unsigned long size;
    unsigned short vendor, product, version;
};
// The required-size output uses the second argument home slot.
struct RequiredSizeStorage
{
    unsigned long size, unused;
};
struct HidCaps
{
    unsigned short usage, usagePage, inputLength, outputLength;
    unsigned short otherFields[28];
};
extern "C" unsigned short g_ControllerProductIds_141367768[2];
extern "C" void CopyName_1401F9C10(char*, const char*, size_t);
extern "C" __declspec(dllimport) void HidD_GetHidGuid(Guid*);
extern "C" __declspec(dllimport) void* SetupDiGetClassDevsA(const Guid*, const char*, void*, unsigned long);
extern "C" __declspec(dllimport) int SetupDiEnumDeviceInterfaces(void*, void*, const Guid*, unsigned long, DeviceInterface*);
extern "C" __declspec(dllimport) int SetupDiGetDeviceInterfaceDetailA(void*, DeviceInterface*, DeviceInterfaceDetail*, unsigned long, unsigned long*, void*);
extern "C" __declspec(dllimport) int SetupDiDestroyDeviceInfoList(void*);
extern "C" __declspec(dllimport) void* CreateFileA(const char*, unsigned long, unsigned long, void*, unsigned long, unsigned long, void*);
extern "C" __declspec(dllimport) int CloseHandle(void*);
extern "C" __declspec(dllimport) unsigned char HidD_GetAttributes(void*, HidAttributes*);
extern "C" __declspec(dllimport) unsigned char HidD_GetPreparsedData(void*, void**);
extern "C" __declspec(dllimport) long HidP_GetCaps(void*, HidCaps*);
extern "C" __declspec(dllimport) unsigned char HidD_FreePreparsedData(void*);
}

// @decomp va=0x14043a1f0 symbol=OpenInputReadHandle_14043A1F0 status=cleaned name=OpenInputReadHandle subsys=rendering
extern "C" DECOMP_NOINLINE void* OpenInputReadHandle_14043A1F0(char* path, RequiredSizeStorage required)
{
    void* const invalid = reinterpret_cast<void*>(~uintptr_t{0});
    {
        Guid guid;
        HidD_GetHidGuid(&guid);
        void* devices = SetupDiGetClassDevsA(&guid, nullptr, nullptr, 18);
        if (devices == invalid)
            goto failure;

        bool found = false;
        DeviceInterface info{};
        info.size = sizeof(info);
        for (unsigned long index = 0; SetupDiEnumDeviceInterfaces(devices, nullptr, &guid, index, &info); ++index)
        {
            required.size = 0;
            DeviceInterfaceDetail detail{};
            detail.size = 8;
            if (!SetupDiGetDeviceInterfaceDetailA(devices, &info, &detail, sizeof(detail), &required.size, nullptr))
                continue;
            void* candidate = CreateFileA(detail.path, 0x80000000, 3, nullptr, 3, 0, nullptr);
            if (candidate == invalid)
                continue;
            HidAttributes attributes{};
            attributes.size = sizeof(attributes);
            HidD_GetAttributes(candidate, &attributes);
            CloseHandle(candidate);
            if (attributes.vendor != 0x054c)
                continue;
            for (unsigned int product = 0; product < 2; ++product)
            {
                if (attributes.product == g_ControllerProductIds_141367768[product])
                {
                    if (path)
                        CopyName_1401F9C10(path, detail.path, 256);
                    found = true;
                    break;
                }
            }
            if (found)
                break;
        }
        SetupDiDestroyDeviceInfoList(devices);
        if (!found)
            goto failure;
    }

    {
        void* read = CreateFileA(path, 0x80000000, 3, nullptr, 3, 0, nullptr);
        if (read == invalid)
            goto failure;
        bool supported = false;
        void* preparsed;
        if (HidD_GetPreparsedData(read, &preparsed))
        {
            HidCaps caps;
            if (HidP_GetCaps(preparsed, &caps) == 0x110000 && caps.inputLength == 64 && caps.outputLength == 32)
                supported = true;
            HidD_FreePreparsedData(preparsed);
        }
        if (!supported)
        {
            CloseHandle(read);
            read = invalid;
        }
        return read;
    }
failure:
    return invalid;
}
