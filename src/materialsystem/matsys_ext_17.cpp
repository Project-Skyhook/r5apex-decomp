// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include "vscript/script_numeric.h"
#include <functional>

// --- Merged from rd2_find_named_entry.cpp ---
namespace src_u0 {
// Source Engine materialsystem: FindNamedEntry implementation.


namespace
{
struct NamedEntry
{
    const char* name;
    byte reserved[16];
    size_t capacity;
};

struct NamedArray
{
    const NamedEntry* entries;
    byte reserved[16];
    int count;
};
}

// @decomp va=0x140427480 symbol=FindNamedEntry_140427480 status=cleaned name=FindNamedEntry subsys=rendering
extern "C" DECOMP_NOINLINE int FindNamedEntry_140427480(const NamedArray& array, const char* name)
{
    for (int index = 0; index < array.count; ++index)
    {
        const NamedEntry& entry = array.entries[index];
        const char* entryName = "";
        if (entry.capacity)
            entryName = entry.name;
        if (strcmp(name, entryName) == 0)
            return index;
    }
    return -1;
}
} // namespace src_u0

// --- Merged from rd2_fixed_array_free.cpp ---
namespace src_u1 {
// Source Engine materialsystem: RFixedArray_FreeSlot implementation.


namespace
{
struct FixedArray
{
    u32 head;
    u32 tail;
    u32 stride;
    u32 capacity;
    byte* storage;
    u32 used;
};

static FORCEINLINE u32 SlotRange(u32 capacity)
{
    unsigned long highest;
    const u32 width = _BitScanReverse(&highest, capacity - 1) ? highest + 1 : 0;
    return 1u << (width + 1);
}

static FORCEINLINE u32& Slot(FixedArray* array, u32 index)
{
    return *reinterpret_cast<u32*>(array->storage + array->stride * index);
}
}

// @decomp va=0x140436450 symbol=RFixedArray_FreeSlot status=cleaned name=RFixedArray_FreeSlot subsys=rendering
extern "C" DECOMP_NOINLINE void RFixedArray_FreeSlot(FixedArray* array, u32 handle)
{
    const u32 capacity = array->capacity;
    const u32 range = SlotRange(capacity);
    const u32 mask = range - 1;
    const u32 index = handle & mask;
    Slot(array, index) = (handle & ~mask) + range + capacity;
    u32* tail = array->head == capacity ? &array->head : &Slot(array, array->tail);
    *tail = (*tail & ~mask) | index;
    --array->used;
    array->tail = index;
}
} // namespace src_u1

// --- Merged from rd2_format_grouped_int.cpp ---
namespace src_u2 {
// Source Engine materialsystem: FormatGroupedInteger implementation.

extern "C" void ReverseBytes_1411592CC(char*, char*);

// @decomp va=0x140437180 symbol=FormatGroupedInteger_140437180 status=cleaned name=FormatGroupedInteger subsys=rendering
extern "C" DECOMP_NOINLINE char* FormatGroupedInteger_140437180(char* out, s64 value)
{
    *out = 0;
    u64 magnitude = value < 0 ? 0ull - static_cast<u64>(value) : value;
    int length;
    if (magnitude == 0)
    {
        *out = '0';
        length = 1;
    }
    else
    {
        int digits = 0;
        *out = static_cast<char>(magnitude % 10 + '0');
        magnitude /= 10;
        length = 1;
        if (magnitude)
        {
            char* cursor = out + 1;
            do
            {
                ++digits;
                if (digits % 3 == 0)
                {
                    ++length;
                    *cursor++ = ',';
                }
                ++length;
                *cursor++ = static_cast<char>(magnitude % 10 + '0');
                magnitude /= 10;
            } while (magnitude);
        }
    }
    if (value < 0)
        out[length++] = '-';
    char* end = out + length;
    ReverseBytes_1411592CC(out, end);
    *end = 0;
    return out;
}
} // namespace src_u2

// --- Merged from rd2_free_value_large.cpp ---
namespace src_u3 {
// Source Engine materialsystem: FreeValue implementation.


namespace
{
struct Allocator
{
    void* (*alloc)(Allocator*, size_t);
    void (*free)(Allocator*, void*);
};

struct StringHeader
{
    Allocator* allocator;
    long refs;
    int size;
};
struct Node;
struct Value
{
    unsigned type, count;
    union
    {
        void* data;
        char* string;
        char** strings;
        Value* values;
        Node* node;
        Node** nodes;
    };
};

static FORCEINLINE void Release(char* string)
{
    if (!string)
        return;
    StringHeader* header = reinterpret_cast<StringHeader*>(string) - 1;
    if (_InterlockedExchangeAdd(&header->refs, -1) == 1)
        header->allocator->free(header->allocator, header);
}
}
extern "C" void FreeNodes_1404447E0(Node*&, Allocator*);

// @decomp va=0x140444890 symbol=FreeValue_140444890 status=cleaned name=FreeValue subsys=rendering
extern "C" DECOMP_NOINLINE void FreeValue_140444890(Value* value, Allocator* allocator)
{
    if (value->type & 0x1000)
    {
        if (value->type == 0x1004)
        {
            for (size_t i = value->count; i; )
                FreeValue_140444890(&value->values[--i], allocator);
        }
        else if (value->type == 0x1008)
        {
            for (size_t i = value->count; i; )
                FreeNodes_1404447E0(value->nodes[--i], allocator);
        }
        else if (value->type == 0x1002)
        {
            for (size_t i = value->count; i; )
                Release(value->strings[--i]);
        }
        if (value->data)
            allocator->free(allocator, value->data);
        value->count = 0;
        value->data = nullptr;
    }
    else if (value->type == 8)
        FreeNodes_1404447E0(value->node, allocator);
    else if (value->type == 2 && value->string)
    {
        Release(value->string);
        value->string = nullptr;
    }
}
} // namespace src_u3

// --- Merged from rd2_log_luminance_update.cpp ---
namespace src_u4 {
// Source Engine materialsystem: Logluminance::CShader::UpdateLogLuminanceShader implementation.

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[43];
        u16 (*GetHandle)(Texture*, int);
    }* methods;
};
struct MapData
{
    void* data;
    u32 rowPitch, depthPitch;
};
struct Context
{
    struct Methods
    {
        void* slots[14];
        int (*Map)(Context*, void*, unsigned, unsigned, unsigned, MapData*);
        void (*Unmap)(Context*, void*, unsigned);
    }* methods;
};
struct DrawState
{
    byte reserved[16];
    void* buffer;
    byte reserved2[96];
    u16 handle;
};
struct Pair
{
    float x, y;
};
struct Parameters
{
    byte reserved[24];
    int frame;
    byte padding[12];
    Texture* texture;
    Pair transform[3];
    u32 luminance;
};
struct MaterialSystem
{
    struct Methods
    {
        void* slots[111];
        Texture* (*FindTexture)(MaterialSystem*, const char*, bool);
    }* methods;
};
struct TextureEntry
{
    byte reserved[24];
    void* view;
    byte padding[56];
};
extern "C" Context* g_Context_14D3F7F10;
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" s16 g_TexBase_141322F68;
extern "C" s16 g_CurTex_14D3F7F30;
extern "C" u16 g_FullFrameHandleBase_141322DF8;
extern "C" TextureEntry** g_TexturePages_167200588;
}

// @decomp va=0x1404213d0 symbol=UpdateLogLuminanceShader_1404213D0 status=cleaned name=Logluminance::CShader::UpdateLogLuminanceShader subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateLogLuminanceShader_1404213D0(void*, const Parameters* params, DrawState* __restrict state)
{
    const u64 relative = static_cast<u32>(g_CurTex_14D3F7F30 - g_TexBase_141322F68);
    if (g_TexturePages_167200588[relative >> 7][relative & 127].view &&
        params->texture == g_MaterialSystem_14D40B378->methods->FindTexture(g_MaterialSystem_14D40B378, "_rt_FullFrameFB", true))
    {
        state->handle = static_cast<u16>(g_FullFrameHandleBase_141322DF8 + 32);
    }
    else
    {
        Texture* texture = params->texture;
        state->handle = texture->methods->GetHandle(texture, 0);
    }

    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        *static_cast<u32*>(mapped.data) = params->luminance;
    }
    return g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
} // namespace src_u4

// --- Merged from rd2_modulate_large.cpp ---
namespace src_u5 {
// Source Engine materialsystem: Modulate::CShader::Modulate implementation.

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[43];
        u16 (*GetHandle)(Texture*, int);
    }* methods;
};
struct MapData
{
    void* data;
    u32 rowPitch, depthPitch;
};
struct Context
{
    struct Methods
    {
        void* slots[14];
        int (*Map)(Context*, void*, unsigned, unsigned, unsigned, MapData*);
        void (*Unmap)(Context*, void*, unsigned);
    }* methods;
};
struct DrawState
{
    byte reserved[16];
    void* buffer;
    byte reserved2[96];
    u16 handle;
};
struct Pair
{
    float x, y;
};
struct Parameters
{
    byte reserved[24];
    int frame;
    byte padding[12];
    Texture* texture;
    Pair transform[3];
};
extern "C" Context* g_Context_14D3F7F10;
}

// @decomp va=0x1404216e0 symbol=Modulate_1404216E0 status=cleaned name=Modulate::CShader::Modulate subsys=rendering
extern "C" DECOMP_NOINLINE void Modulate_1404216E0(void*, const Parameters* params, DrawState* __restrict state)
{
    Texture* texture = params->texture;
    state->handle = texture->methods->GetHandle(texture, params->frame);
    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<Pair*>(mapped.data);
        union
        {
            Pair pair;
            u64 bits;
        } packed;
        packed.pair = params->transform[0];
        reinterpret_cast<volatile u64*>(out)[0] = packed.bits;
        packed.pair = params->transform[1];
        reinterpret_cast<volatile u64*>(out)[1] = packed.bits;
        packed.pair = params->transform[2];
        reinterpret_cast<volatile u64*>(out)[2] = packed.bits;
        reinterpret_cast<volatile u64*>(out)[3] = 0x3f800000ull;
        reinterpret_cast<volatile u32*>(out)[8] = 0;
    }
    g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
} // namespace src_u5

// --- Merged from rd2_open_input_device.cpp ---
namespace src_u6 {
// Source Engine materialsystem: OpenInputDevice implementation.

namespace
{
struct SRWLock { void* state; };
struct Buffer
{
    SRWLock lock;
    byte padding[120];
};
struct InputDevice
{
    Buffer read;
    Buffer write;
    void* readThread;
    void* writeThread;
};
struct ThreadArguments
{
    Buffer* read;
    Buffer* write;
    void* file;
};
struct Timeouts
{
    unsigned long interval;
    unsigned long readMultiplier;
    unsigned long readConstant;
    unsigned long writeMultiplier;
    unsigned long writeConstant;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void* OpenInputReadHandle_14043A1F0(char*);
extern "C" unsigned long ReadInputReports_14043A690(ThreadArguments*);
extern "C" unsigned long WriteInputReports_14043A7A0(ThreadArguments*);
extern "C" __declspec(dllimport) void* CreateFileA(const char*, unsigned long, unsigned long, void*, unsigned long, unsigned long, void*);
extern "C" __declspec(dllimport) int CloseHandle(void*);
extern "C" __declspec(dllimport) int SetCommTimeouts(void*, Timeouts*);
extern "C" __declspec(dllimport) void InitializeSRWLock(SRWLock*);
extern "C" __declspec(dllimport) void* CreateThread(void*, size_t, unsigned long (*)(ThreadArguments*), ThreadArguments*, unsigned long, unsigned long*);

static FORCEINLINE ThreadArguments* AllocateArguments()
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    void* memory = allocator->Allocate(sizeof(ThreadArguments));
    return memory ? new (memory) ThreadArguments{} : nullptr;
}
}

// @decomp va=0x14043aa30 symbol=OpenInputDevice_14043AA30 status=cleaned name=OpenInputDevice subsys=rendering
extern "C" DECOMP_NOINLINE bool OpenInputDevice_14043AA30(InputDevice* device)
{
    char path[256];
    void* read = OpenInputReadHandle_14043A1F0(path);
    void* invalid = reinterpret_cast<void*>(~uintptr_t{0});
    if (read == invalid)
        return false;
    void* write = CreateFileA(path, 0x40000000, 3, nullptr, 3, 0, nullptr);
    if (write == invalid)
    {
        CloseHandle(read);
        return false;
    }

    Timeouts timeouts{};
    timeouts.readConstant = 100;
    timeouts.writeConstant = 100;
    SetCommTimeouts(read, &timeouts);
    SetCommTimeouts(write, &timeouts);
    memset(&device->read, 0, sizeof(Buffer));
    memset(&device->write, 0, sizeof(Buffer));
    InitializeSRWLock(&device->read.lock);
    InitializeSRWLock(&device->write.lock);

    ThreadArguments* arguments = AllocateArguments();
    arguments->read = &device->read;
    arguments->write = &device->write;
    arguments->file = read;
    device->readThread = CreateThread(nullptr, 65536, ReadInputReports_14043A690, arguments, 65536, nullptr);
    arguments = AllocateArguments();
    arguments->read = &device->read;
    arguments->write = &device->write;
    arguments->file = write;
    device->writeThread = CreateThread(nullptr, 65536, WriteInputReports_14043A7A0, arguments, 65536, nullptr);
    return true;
}
} // namespace src_u6

// --- Merged from rd2_open_input_read.cpp ---
namespace src_u7 {
// Source Engine materialsystem: OpenInputReadHandle implementation.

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
} // namespace src_u7

// --- Merged from rd2_print_crash_module.cpp ---
namespace src_u8 {
// Source Engine materialsystem: PrintCrashModule implementation.

namespace
{
struct DiagnosticOutput;
struct Module;
extern "C" __declspec(dllimport) int GetModuleHandleExA(unsigned long, const char*, Module**);
extern "C" __declspec(dllimport) unsigned long GetModuleFileNameA(Module*, char*, unsigned long);
extern "C" void PrintDiagnostic_14043BC70(DiagnosticOutput*, const char*, ...);
extern "C" u8 g_ModuleLookupFailed_167ED85B1;
extern "C" u8 g_MainModuleStatus_167ED85B2;
extern "C" char g_CrashModuleName_167ED85B3[255];
extern "C" char g_CrashModulePath_167ED86B2[512];
extern "C" byte __ImageBase[];

static FORCEINLINE char* Basename(char* path)
{
    char* last = path;
    if (*path)
    {
        do
        {
            if (*path == '\\' || *path == '/')
                last = path + 1;
            ++path;
        } while (*path);
    }
    return last;
}

static FORCEINLINE void RemoveFileExtension(char* name)
{
    char* extension = nullptr;
    char ch = *static_cast<volatile char*>(name);
    while (ch)
    {
        if (ch == '.')
            extension = name;
        else if (ch == '\\' || ch == '/')
            extension = nullptr;
        ch = *++name;
    }
    *(extension ? extension : name) = 0;
}

static FORCEINLINE void CacheModuleName(char* name)
{
    size_t i = 0;
    char ch = g_CrashModuleName_167ED85B3[0] = name[0];
    while (ch)
    {
        ++i;
        if (i == 255)
        {
            // Reserve a terminator and remove any partial UTF-8 code point.
            char* last = g_CrashModuleName_167ED85B3 + 253;
            const u8 trailing = static_cast<u8>(*last);
            last[1] = 0;
            u32 continuation = 0;
            if ((trailing & 0xc0) == 0x80)
            {
                do
                    ++continuation;
                while ((static_cast<u8>(last[-static_cast<ptrdiff_t>(continuation)]) & 0xc0) == 0x80);
            }
            char* lead = last - continuation;
            const u32 required = (0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3;
            if (continuation != required)
                *lead = 0;
            break;
        }
        ch = g_CrashModuleName_167ED85B3[i] = name[i];
    }
}
}

// @decomp va=0x140447630 symbol=PrintCrashModule_140447630 status=cleaned name=PrintCrashModule subsys=rendering
extern "C" DECOMP_NOINLINE void PrintCrashModule_140447630(DiagnosticOutput* output, const char* address, bool cacheName)
{
    Module* module;
    if (!GetModuleHandleExA(6, address, &module))
    {
        PrintDiagnostic_14043BC70(output, "\t!!!unknown-module!!!: %p\n", address);
        goto fail;
    }
    {
        const auto relativeAddress = reinterpret_cast<uintptr_t>(address) - reinterpret_cast<uintptr_t>(module);
        const auto* offset = reinterpret_cast<const void*>(relativeAddress);
        const unsigned long length = GetModuleFileNameA(module, g_CrashModulePath_167ED86B2, sizeof(g_CrashModulePath_167ED86B2));
        if (length - 1 <= 510)
        {
            char* name = Basename(g_CrashModulePath_167ED86B2);
            RemoveFileExtension(name);
            PrintDiagnostic_14043BC70(output, "\t%s: %p\n", name, offset);
            if (!g_MainModuleStatus_167ED85B2 && module == reinterpret_cast<Module*>(__ImageBase))
                g_MainModuleStatus_167ED85B2 = cacheName + 1;
            if (cacheName)
                CacheModuleName(name);
            return;
        }
        PrintDiagnostic_14043BC70(output, "\tmodule@%p: %p\n", module, offset);
    }
fail:
    auto& first = *static_cast<volatile char*>(g_CrashModuleName_167ED85B3);
    unsigned previous = static_cast<unsigned char>(first);
    g_ModuleLookupFailed_167ED85B1 = 1;
    previous = cacheName ? 0 : previous;
    first = static_cast<char>(previous);
}
} // namespace src_u8

// --- Merged from rd2_process_pending_large.cpp ---
namespace src_u9 {
// Source Engine materialsystem: ProcessPending implementation.

namespace
{
struct Lock;
extern "C" u64 g_Pending_167ED7BC0;
extern "C" u16 g_Read_167ED7C6C;
extern "C" u16 g_Write_167ED7C6E;
extern "C" Lock g_RenderLock_167ED7BE0;
extern "C" unsigned g_MainThread_1641E443C;
extern "C" bool g_LockHeld_167208B0C;
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();
extern "C" bool TryLock_14045C0A0(Lock*);
extern "C" bool WaitForLock_14045C070(Lock*);
extern "C" bool Help_14045BAC0(bool (*)(Lock*), Lock*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(bool (*)(Lock*), Lock*, u64, u64, void*, bool);
extern "C" void Release_14045C1E0(Lock*);
extern "C" void Update_140441220();
}

// @decomp va=0x140441400 symbol=ProcessPending_140441400 status=cleaned name=ProcessPending subsys=rendering
extern "C" DECOMP_NOINLINE void ProcessPending_140441400()
{
    if (!g_Pending_167ED7BC0 && g_Read_167ED7C6C == g_Write_167ED7C6E)
        return;
    if (!TryLock_14045C0A0(&g_RenderLock_167ED7BE0) &&
        !Help_14045BAC0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0))
    {
        HelpOrSleep_14045A1D0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0, nullptr, true);
    }
    Update_140441220();
    if (GetCurrentThreadId() == g_MainThread_1641E443C && g_LockHeld_167208B0C)
    {
        g_LockHeld_167208B0C = false;
        Release_14045C1E0(&g_RenderLock_167ED7BE0);
    }
    Release_14045C1E0(&g_RenderLock_167ED7BE0);
}
} // namespace src_u9

// --- Merged from rd2_read_input_reports.cpp ---
namespace src_u10 {
// Source Engine materialsystem: ReadInputReports implementation.

namespace
{
struct SRWLock
{
    void* state;
};
struct InputState
{
    SRWLock lock;
    byte reserved[77];
    byte stopped;
};
struct ReportBuffer
{
    SRWLock lock;
    byte reserved[56];
    byte report[16];
    byte complete;
};
struct InputThread
{
    InputState* input;
    ReportBuffer* output;
    void* file;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(SRWLock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(SRWLock*);
extern "C" __declspec(dllimport) int ReadFile(void*, void*, unsigned, unsigned*, void*);
extern "C" __declspec(dllimport) unsigned SleepEx(unsigned, int);
extern "C" void DecodeInputReport_14043A4C0(const byte*, unsigned, byte*);

static FORCEINLINE byte ReadStopped(InputState* const* input)
{
    AcquireSRWLockExclusive(&(*input)->lock);
    InputState* state = *input;
    const byte stopped = state->stopped;
    ReleaseSRWLockExclusive(&state->lock);
    return stopped;
}
}

// @decomp va=0x14043a690 symbol=ReadInputReports_14043A690 status=cleaned name=ReadInputReports subsys=rendering
extern "C" DECOMP_NOINLINE unsigned ReadInputReports_14043A690(InputThread* thread)
{
    unsigned count = 0;
    u8 previous = 0xff;
    byte stopped = ReadStopped(&thread->input);
    while (!stopped)
    {
        unsigned bytesRead = 0;
        byte report[64];
        if (!ReadFile(thread->file, report, sizeof(report), &bytesRead, nullptr))
            break;

        const u8 sequence = report[7] >> 2;
        if (sequence != previous)
        {
            ++count;
            AcquireSRWLockExclusive(&thread->output->lock);
            DecodeInputReport_14043A4C0(report, count, thread->output->report);
            ReleaseSRWLockExclusive(&thread->output->lock);
        }
        previous = sequence;
        SleepEx(0, 0);
        stopped = ReadStopped(&thread->input);
    }
    AcquireSRWLockExclusive(&thread->output->lock);
    thread->output->complete = 1;
    ReleaseSRWLockExclusive(&thread->output->lock);
    return 0;
}
} // namespace src_u10

// --- Merged from rd2_read_operator_large.cpp ---
namespace src_u11 {
// Source Engine materialsystem: ReadOperator implementation.

namespace
{
struct Parser
{
    const char* cursor;
    byte reserved[56];
    unsigned flags;
    byte padding[6];
    bool prefix;
    int nesting[3];
};
struct Token
{
    unsigned kind;
    unsigned length;
    int prefix;
};
struct Operator
{
    byte kind;
    byte first, firstKind;
    byte second, secondKind;
    byte third, thirdKind;
};
extern "C" const Operator g_Operators_14171BB60[];
extern "C" bool Error_140443880(Parser*, Token*, const char*, const char*, ...);
}

// @decomp va=0x140444000 symbol=ReadOperator_140444000 status=cleaned name=ReadOperator subsys=rendering
extern "C" DECOMP_NOINLINE bool ReadOperator_140444000(Parser* parser, Token* token, const char* p)
{
    if (static_cast<unsigned char>(*p) >= 127)
        return Error_140443880(parser, token, p, "Got an unexpected ASCII value");
    int c = *p++;
    int index = c - 33;
    index -= ((index >> 5) & 3) * 26 + (((48 - c) >> 31) & 10);
    const Operator& op = g_Operators_14171BB60[index];
    token->kind = op.kind;
    if (*p)
    {
        if (*p == op.first)
        {
            token->kind = op.firstKind;
            ++p;
            if (token->kind == 10 && p[1] == '.')
            {
                token->kind = 11;
                ++p;
            }
        }
        else if (*p == op.second)
        {
            token->kind = op.secondKind;
            ++p;
        }
        else if (*p == op.third)
        {
            token->kind = op.thirdKind;
            ++p;
            if (*p == '=')
            {
                if (token->kind == 34)
                {
                    token->kind = 57;
                    ++p;
                }
                else if (token->kind == 35)
                {
                    token->kind = 58;
                    ++p;
                }
            }
        }
    }
    token->prefix = parser->prefix || (parser->flags & 256);
    unsigned bracket = token->kind - 14;
    if (bracket < 6)
        parser->nesting[bracket >> 1] += 1 - 2 * (bracket & 1);
    parser->cursor = p;
    parser->prefix = token->kind != 15 && token->kind != 17;
    return true;
}
} // namespace src_u11

// --- Merged from rd2_read_prefix_large.cpp ---
namespace src_u12 {
// Source Engine materialsystem: ReadPrefix implementation.


namespace
{
struct Stream
{
    byte reserved[0x2a0];
    size_t offset;
    void* storage;
    const byte* source;
    byte state[0x298];
    size_t available;
    byte* output;
    void* context;
    bool (*next)(Stream*, size_t&);
};

static FORCEINLINE void Copy(Stream* stream, size_t count)
{
    memcpy(stream->output, stream->source, count);
    stream->source += count;
    stream->offset += count;
    stream->available -= count;
    stream->output += count;
}
extern "C" bool Resume_1404425D0(Stream*, size_t&);
extern "C" bool Continue_14043E2A0(Stream*, size_t&);
}

// @decomp va=0x140442630 symbol=ReadPrefix_140442630 status=cleaned name=ReadPrefix subsys=rendering
extern "C" DECOMP_NOINLINE bool ReadPrefix_140442630(Stream* stream, size_t& remaining)
{
    size_t total = remaining;
    size_t count = 2;
    if (total < count)
    {
        if (!total)
            return false;
        count = total;
    }
    size_t available = stream->available;
    if (count <= available)
    {
        Copy(stream, count);
        if (total < 2)
        {
            stream->next = Resume_1404425D0;
            remaining = 0;
            return false;
        }
        stream->next = Continue_14043E2A0;
        remaining = total - count;
        return Continue_14043E2A0(stream, remaining);
    }
    Copy(stream, available);
    stream->next = Resume_1404425D0;
    remaining = total - available;
    return false;
}
} // namespace src_u12

// --- Merged from rd2_register_path_names.cpp ---
namespace src_u13 {
// Source Engine materialsystem: Render_RegisterPathNames implementation.

namespace
{
using namespace ScriptNumeric;

struct PathTable
{
    void* owner;
    const char** names;
    size_t count;
};
extern "C" PathTable* Paths_14D40B2C0;
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" int NewSlot_141064250(VM*, int);
}

// @decomp va=0x1404473a0 symbol=Render_RegisterPathNames_1404473A0 status=cleaned name=Render_RegisterPathNames subsys=rendering
extern "C" __declspec(noinline) void Render_RegisterPathNames_1404473A0(VM* vm)
{
    Value result;
    for (unsigned i = 0; i < Paths_14D40B2C0->count; ++i)
    {
        const char* path = Paths_14D40B2C0->names[i];
        const char* name = path;
        while (*path)
        {
            if (*path == '\\' || *path == '/')
                name = path + 1;
            ++path;
        }
        result.tag = 0x05000002;
        PushString_141061A50(vm, name, -1);
        result.object = nullptr;
        result.integer = i;
        PushValue(vm, result);
        NewSlot_141064250(vm, -3);
    }
}
} // namespace src_u13

// --- Merged from rd2_register_shutdown_callback.cpp ---
namespace src_u14 {
// Source Engine materialsystem: RegisterShutdownCallback implementation.

namespace
{
using Callback = std::function<void()>;
struct Registration
{
    int priority;
    // Initialize the storage before constructing the callback.
    Callback callback = (memset(this, 0, sizeof(Registration)), Callback{});
    Registration* next;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" Registration* g_ShutdownCallbacks_14D40B2B0;
}

// @decomp va=0x14043ac50 symbol=RegisterShutdownCallback_14043AC50 status=cleaned name=RegisterShutdownCallback subsys=rendering
extern "C" DECOMP_NOINLINE void RegisterShutdownCallback_14043AC50(void*, Callback callback)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_Allocator_14D40B538 = allocator;
    }

    void* memory = allocator->Allocate(sizeof(Registration));
    Registration* node = memory ? new (memory) Registration : nullptr;
    node->priority = 5000;
    node->callback = callback;
    node->next = nullptr;

    Registration** link = &g_ShutdownCallbacks_14D40B2B0;
    while (link)
    {
        Registration* existing = *link;
        if (!existing || existing->priority > node->priority)
        {
            if (existing)
                node->next = existing;
            *link = node;
            break;
        }
        link = &existing->next;
    }
}
} // namespace src_u14

// --- Merged from rd2_release_resource_large.cpp ---
namespace src_u15 {
// Source Engine materialsystem: ReleaseResource implementation.


namespace
{
struct Resource
{
    void* data;
    void* context;
    u8 type;
};
struct Handler
{
    void (*release)(void*);
    byte reserved[56];
};

extern "C" Handler g_Handlers_16723FB48[];
extern "C" u32 g_ResourceFreeHead_167D40B30;
extern "C" u32 g_ResourceFreeTail_167D40B34;
extern "C" u32 g_ResourceStride_167D40B38;
extern "C" u32 g_ResourceCapacity_167D40B3C;
extern "C" byte* g_ResourceStorage_167D40B40;
extern "C" u32 g_ResourceUsed_167D40B48;

static FORCEINLINE u32& Slot(u32 index)
{
    return *reinterpret_cast<u32*>(g_ResourceStorage_167D40B40 + index * g_ResourceStride_167D40B38);
}
}

// @decomp va=0x1404406c0 symbol=ReleaseResource_1404406C0 status=cleaned name=ReleaseResource subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseResource_1404406C0(Resource* resource, u32 handle)
{
    auto release = g_Handlers_16723FB48[resource->type].release;
    if (release)
        release(resource->data);

    const u32 capacity = g_ResourceCapacity_167D40B3C;
    unsigned long highest;
    const u32 width = _BitScanReverse(&highest, capacity - 1) ? highest + 1 : 0;
    const u32 range = 1u << (width + 1);
    const u32 mask = range - 1;
    const u32 index = handle & mask;
    Slot(index) = (handle & ~mask) + range + capacity;
    u32* tail = g_ResourceFreeHead_167D40B30 == capacity
        ? &g_ResourceFreeHead_167D40B30
        : reinterpret_cast<u32*>(g_ResourceStorage_167D40B40 + g_ResourceStride_167D40B38 * g_ResourceFreeTail_167D40B34);
    *tail = (*tail & ~mask) | index;
    --g_ResourceUsed_167D40B48;
    g_ResourceFreeTail_167D40B34 = index;
}
} // namespace src_u15

// --- Merged from rd2_render_scratch_destroy.cpp ---
namespace src_u16 {
// Source Engine materialsystem: DestroyRenderScratch implementation.

namespace
{
struct Allocator
{
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* memory;
    s64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                Allocator* allocator = g_Allocator_14D40B538;
                if (!allocator)
                {
                    allocator = CreateGlobalMemAlloc_140462930();
                    g_Allocator_14D40B538 = allocator;
                }
                allocator->Free(memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};

struct ScratchVector
{
    Storage storage;
    int count;
    int reserved;
};

struct RenderScratch
{
    Storage storage;
    u64 size;
    ScratchVector nested;
    ScratchVector entries;
    ScratchVector vertices;
    void* vertexBase;
};

extern "C" void ClearNestedStorage_1401E2E60(ScratchVector*);
}

// @decomp va=0x1404298b0 symbol=DestroyRenderScratch_1404298B0 status=cleaned name=DestroyRenderScratch subsys=rendering
extern "C" DECOMP_NOINLINE void DestroyRenderScratch_1404298B0(RenderScratch* __restrict self)
{
    self->vertices.count = 0;
    self->vertices.storage.Purge();
    self->vertexBase = self->vertices.storage.memory;
    self->vertices.storage.Purge();
    self->entries.count = 0;
    self->entries.storage.Purge();
    self->entries.storage.Purge();
    ClearNestedStorage_1401E2E60(&self->nested);
    self->nested.storage.Purge();
    self->nested.storage.Purge();
    self->size = 0;
    self->storage.Purge();
}
} // namespace src_u16

// --- Merged from rd2_render_state_large.cpp ---
namespace src_u17 {
// Source Engine materialsystem: UpdateRenderState implementation.

namespace
{
struct Lock;
extern "C" Lock g_RenderLock_167ED7BE0;
extern "C" unsigned g_MainThread_1641E443C;
extern "C" bool g_LockHeld_167208B0C;
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();
extern "C" bool TryLock_14045C0A0(Lock*);
extern "C" bool WaitForLock_14045C070(Lock*);
extern "C" bool Help_14045BAC0(bool (*)(Lock*), Lock*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(bool (*)(Lock*), Lock*, u64, u64, void*, bool);
extern "C" void Release_14045C1E0(Lock*);
extern "C" void Update_1404409A0();
}

// @decomp va=0x140441170 symbol=UpdateRenderState_140441170 status=cleaned name=UpdateRenderState subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateRenderState_140441170()
{
    if (!TryLock_14045C0A0(&g_RenderLock_167ED7BE0) &&
        !Help_14045BAC0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0))
    {
        HelpOrSleep_14045A1D0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0, nullptr, true);
    }
    Update_1404409A0();
    if (GetCurrentThreadId() == g_MainThread_1641E443C && g_LockHeld_167208B0C)
    {
        g_LockHeld_167208B0C = false;
        Release_14045C1E0(&g_RenderLock_167ED7BE0);
    }
    Release_14045C1E0(&g_RenderLock_167ED7BE0);
}
} // namespace src_u17

// --- Merged from rd2_rson_error_location.cpp ---
namespace src_u18 {
// Source Engine materialsystem: RSON_ReportErrorLocation implementation.

extern "C" const char* FormatLocation_140437B60(const char*, ...);

// @decomp va=0x140444af0 symbol=RSON_ReportErrorLocation status=cleaned name=RSON_ReportErrorLocation subsys=rendering
extern "C" DECOMP_NOINLINE const char* RSON_ReportErrorLocation(const char* path, const char* text, u32 offset)
{
    u32 line = 1;
    u32 column = 1;
    for (u32 pos = 0; pos != offset; ++pos)
    {
        const char ch = text[pos];
        if (ch == '\n')
        {
            ++line;
            column = 1;
        }
        else if (ch == '\t')
        {
            column = (column & ~3u) + 5;
        }
        else
        {
            ++column;
        }
    }
    return FormatLocation_140437B60("%s(%u,%u)", path, line, column);
}
} // namespace src_u18

// --- Merged from rd2_rson_find_node_large.cpp ---
namespace src_u19 {
// Source Engine materialsystem: FindNode implementation.

namespace
{
struct Node;
struct Value
{
    unsigned type;
    unsigned count;
    union
    {
        const byte* bytes;
        Node* node;
        Node** nodes;
        Value* values;
    };
};

struct Node
{
    const char* name;
    Value value;
    Node* next;
};
}
extern "C" bool FindNode_140444B50(const void*, const Node*, const unsigned*&);
extern "C" bool FindValue_140444CC0(const void*, const Value*, const unsigned*&);

static FORCEINLINE bool Search(const void* address, const Value* value, const unsigned*& location)
{
    if (address == &value->bytes)
        return true;
    if (!(value->type & 0x1000))
    {
        if (value->type == 8)
            return FindNode_140444B50(address, value->node, location);
        ++location;
        return false;
    }
    if (value->type == 0x1004)
    {
        for (size_t i = 0; i < value->count; ++i)
        {
            const Value* item = &value->values[i];
            if (address == item || FindValue_140444CC0(address, item, location))
                return true;
        }
        return false;
    }
    if (value->type == 0x1008)
    {
        for (size_t i = 0; i < value->count; ++i)
        {
            if (FindNode_140444B50(address, value->nodes[i], location))
                return true;
        }
        return false;
    }
    size_t offset = static_cast<const byte*>(address) - value->bytes;
    if (offset < value->count)
    {
        location += static_cast<unsigned>(offset);
        return true;
    }
    location += value->count;
    return false;
}

// @decomp va=0x140444b50 symbol=FindNode_140444B50 status=cleaned name=FindNode subsys=rendering
extern "C" DECOMP_NOINLINE bool FindNode_140444B50(const void* address, const Node* node, const unsigned*& location)
{
    for (; node; node = node->next)
    {
        if (address == node || address == node->name)
            return true;
        ++location;
        if (address == &node->value || Search(address, &node->value, location))
            return true;
    }
    return false;
}
} // namespace src_u19

// --- Merged from rd2_rson_find_value_large.cpp ---
namespace src_u20 {
// Source Engine materialsystem: FindValue implementation.

namespace
{
struct Node;
struct Value
{
    unsigned type;
    unsigned count;
    union
    {
        const byte* bytes;
        Node* node;
        Node** nodes;
        Value* values;
    };
};

struct Node
{
    const char* name;
    Value value;
    Node* next;
};
}
extern "C" bool FindNode_140444B50(const void*, const Node*, const unsigned*&);
extern "C" bool FindValue_140444CC0(const void*, const Value*, const unsigned*&);

// @decomp va=0x140444cc0 symbol=FindValue_140444CC0 status=cleaned name=FindValue subsys=rendering
extern "C" DECOMP_NOINLINE bool FindValue_140444CC0(const void* address, const Value* value, const unsigned*& location)
{
    if (address == &value->bytes)
        return true;
    if (!(value->type & 0x1000))
    {
        if (value->type == 8)
            return FindNode_140444B50(address, value->node, location);
        ++location;
        return false;
    }
    if (value->type == 0x1004)
    {
        for (size_t i = 0; i < value->count; ++i)
        {
            const Value* item = &value->values[i];
            if (address == item || FindValue_140444CC0(address, item, location))
                return true;
        }
        return false;
    }
    if (value->type == 0x1008)
    {
        for (size_t i = 0; i < value->count; ++i)
        {
            if (FindNode_140444B50(address, value->nodes[i], location))
                return true;
        }
        return false;
    }
    size_t offset = static_cast<const byte*>(address) - value->bytes;
    if (offset < value->count)
    {
        location += static_cast<unsigned>(offset);
        return true;
    }
    location += value->count;
    return false;
}
} // namespace src_u20

// --- Merged from rd2_rson_format_value.cpp ---
namespace src_u21 {
// Source Engine materialsystem: RSON_FormatValue implementation.

namespace
{
struct RsonNode;
struct RsonValue
{
    int type;
    u32 count;
    union
    {
        void* pointer;
        const char* string;
        s64 signedValue;
        u64 unsignedValue;
        double realValue;
        RsonNode* node;
        RsonValue* values;
        RsonNode** nodes;
        const char** strings;
        s64* integers;
        u64* words;
        double* reals;
    } data;
};

extern "C" char* TLS_FormatAppend_140437D00(const char*, ...);
extern "C" void RSON_FormatObject_140444F50(RsonNode*, int);
}

// @decomp va=0x140444fe0 symbol=RSON_FormatValue_140444FE0 status=cleaned name=RSON_FormatValue subsys=rendering
extern "C" DECOMP_NOINLINE void RSON_FormatValue_140444FE0(RsonValue* value, int depth)
{
    switch (value->type)
    {
    case 1:
        TLS_FormatAppend_140437D00("null");
        break;
    case 2:
        TLS_FormatAppend_140437D00("\"%s\"", value->data.string);
        break;
    case 8:
        if (depth > 0)
            TLS_FormatAppend_140437D00("{...}");
        else
            RSON_FormatObject_140444F50(value->data.node, depth);
        break;
    case 16:
        TLS_FormatAppend_140437D00(value->data.unsignedValue ? "true" : "false");
        break;
    case 32:
    case 64:
        TLS_FormatAppend_140437D00("%li", value->data.signedValue);
        break;
    case 128:
        TLS_FormatAppend_140437D00("%lu", value->data.unsignedValue);
        break;
    case 256:
        TLS_FormatAppend_140437D00("%g", value->data.realValue);
        break;
    case 0x1001:
    case 0x1002:
    case 0x1004:
    case 0x1008:
    case 0x1010:
    case 0x1020:
    case 0x1040:
    case 0x1080:
    case 0x1100:
        if (depth > 0)
        {
            TLS_FormatAppend_140437D00("[...]");
            break;
        }
        TLS_FormatAppend_140437D00("[");
        for (u32 i = 0; i < value->count && i < 3; ++i)
        {
            if (i)
                TLS_FormatAppend_140437D00(", ");
            switch (value->type)
            {
            case 0x1001:
                TLS_FormatAppend_140437D00("null");
                break;
            case 0x1002:
                TLS_FormatAppend_140437D00("\"%s\"", value->data.strings[i]);
                break;
            case 0x1004:
                RSON_FormatValue_140444FE0(value->data.values + i, depth + 1);
                break;
            case 0x1008:
            {
                RsonValue element;
                element.type = 8;
                element.data.node = value->data.nodes[i];
                RSON_FormatValue_140444FE0(&element, depth + 1);
                break;
            }
            case 0x1010:
                TLS_FormatAppend_140437D00(value->data.words[i] ? "true" : "false");
                break;
            case 0x1020:
            case 0x1040:
                TLS_FormatAppend_140437D00("%li", value->data.integers[i]);
                break;
            case 0x1080:
                TLS_FormatAppend_140437D00("%lu", value->data.words[i]);
                break;
            case 0x1100:
                TLS_FormatAppend_140437D00("%g", value->data.reals[i]);
                break;
            }
        }
        if (value->count > 3)
            TLS_FormatAppend_140437D00(", ...");
        TLS_FormatAppend_140437D00("]");
        break;
    }
}
} // namespace src_u21

// --- Merged from rd2_screenspace_update.cpp ---
namespace src_u22 {
// Source Engine materialsystem: screenspace_general::CShader::UpdateScreenSpaceShader implementation.

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[43];
        u16 (*GetHandle)(Texture*, int);
    }* methods;
};

struct MapData
{
    void* data;
    u32 rowPitch;
    u32 depthPitch;
};

struct Context
{
    struct Methods
    {
        void* slots[14];
        int (*Map)(Context*, void*, u32, u32, u32, MapData*);
        void (*Unmap)(Context*, void*, u32);
    }* methods;
};

struct DrawState
{
    u64 reserved;
    u64 flags;
    void* buffer;
    byte padding[96];
    u16 handles[4];
};

struct Parameters
{
    byte reserved[40];
    Texture* baseTexture;
    byte padding[24];
    u32 constants[20];
    byte padding2[8];
    Texture* textures[4];
    byte padding3[80];
    u32 textureFlags[4];
};

extern "C" Context* g_Context_14D3F7F10;
}

// @decomp va=0x1404235d0 symbol=UpdateScreenSpaceShader_1404235D0 status=cleaned name=screenspace_general::CShader::UpdateScreenSpaceShader subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateScreenSpaceShader_1404235D0(void*, const Parameters* params, DrawState* __restrict state)
{
    state->flags &= ~0xfull;
    for (size_t i = 0; i < 4; ++i)
    {
        Texture* texture = i == 0 ? params->baseTexture : params->textures[i];
        if (texture)
        {
            state->handles[i] = texture->methods->GetHandle(texture, 0);
            if (params->textureFlags[i])
                state->flags |= 1ull << i;
        }
        else
        {
            state->handles[i] = 0;
        }
    }
    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<u32*>(mapped.data);
        for (size_t index = 0; index < 20; ++index)
            out[index] = params->constants[index];
    }
    return g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
} // namespace src_u22

// --- Merged from rd2_sky_draw.cpp ---
namespace src_u23 {
// Source Engine materialsystem: Sky::CShader::DrawSkyShader implementation.

namespace
{
struct DrawState
{
    byte reserved[8];
    u32 combo;
    u32 padding;
    void* constantBuffer;
    byte padding2[96];
    u16 textureHandle;
};

struct HandleNode
{
    u16 reserved;
    u16 option;
    u32 padding;
    void** shader;
    u8 flags;
    byte padding2[15];
};

struct ShaderRecord
{
    u16 handle;
    u16 variants[23];
};

struct Context
{
    struct Methods
    {
        void* reserved[7];
        void (*SetVsConstants)(Context*, u32, u32, void* const*);
        void* slot8;
        void (*SetPsShader)(Context*, void*, void*, u32);
        void* slot10;
        void (*SetVsShader)(Context*, void*, void*, u32);
        void* slots12[4];
        void (*SetPsConstants)(Context*, u32, u32, void* const*);
    }* methods;
};

extern "C" s16 g_ActiveShaderRecord_163FE9008;
extern "C" ShaderRecord g_ShaderRecords_163F18FCE[];
extern "C" HandleNode** g_ShaderPages_163F15228;
extern "C" u64 g_ShaderPageMeta_163F15234;
extern "C" void* g_CurrentVsShader_163F151D8;
extern "C" void* g_CurrentPsShader_163F151D0;
extern "C" u8 g_ShaderVariant_14171A08A;
extern "C" u64 g_ShaderVariantMask_14171AE78;
extern "C" Context* g_Context_14D3F7F10;
extern "C" bool Shader_SelectPS_1404189A0(int, int, u8*);
extern "C" void Shader_BindTextures_1404132D0(const u16*, size_t);
}

// @decomp va=0x140423de0 symbol=DrawSkyShader_140423DE0 status=cleaned name=Sky::CShader::DrawSkyShader subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawSkyShader_140423DE0(void*, void*, void*, DrawState* state)
{
    const u16 handle = g_ShaderRecords_163F18FCE[g_ActiveShaderRecord_163FE9008].handle;
    u8 variant = 0xff;
    void* shader;
    if (handle == 0xffff)
    {
        shader = nullptr;
    }
    else
    {
        const u64 meta = g_ShaderPageMeta_163F15234;
        const int shift = static_cast<s32>(meta) >> 27;
        const s64 mask = static_cast<s64>(static_cast<s32>(static_cast<u32>(meta) << 5)) >> 5;
        const HandleNode& node = g_ShaderPages_163F15228[static_cast<u64>(handle) >> shift][static_cast<u64>(mask) & handle];
        void** shaders = node.shader;
        shader = shaders[0];
        if (node.flags & 2)
            shader = nullptr;
        else
            variant = *reinterpret_cast<u8*>(shaders + node.option);
    }

    if (g_CurrentVsShader_163F151D8 != shader)
    {
        g_CurrentVsShader_163F151D8 = shader;
        g_Context_14D3F7F10->methods->SetVsShader(g_Context_14D3F7F10, shader, nullptr, 0);
    }
    if (variant != g_ShaderVariant_14171A08A)
    {
        g_ShaderVariant_14171A08A = variant;
        g_ShaderVariantMask_14171AE78 = ~0ull;
    }
    if (Shader_SelectPS_1404189A0(0, 0, nullptr))
        g_Context_14D3F7F10->methods->SetPsShader(g_Context_14D3F7F10, g_CurrentPsShader_163F151D0, nullptr, 0);
    Shader_BindTextures_1404132D0(&state->textureHandle, 1);
    g_Context_14D3F7F10->methods->SetVsConstants(g_Context_14D3F7F10, 0, 1, &state->constantBuffer);
    g_Context_14D3F7F10->methods->SetPsConstants(g_Context_14D3F7F10, 0, 1, &state->constantBuffer);
    return state->combo;
}
} // namespace src_u23
