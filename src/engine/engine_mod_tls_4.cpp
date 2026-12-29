// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}



namespace
{
struct Guid { u32 a; u16 b, c; byte data[8]; };
struct Object { void** methods; };
template<int Offset, class... Args> static FORCEINLINE int Call(Object* obj, Args... args)
{
    return reinterpret_cast<int (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj,args...);
}
struct Version { u32 size, major, minor; byte data[144]; };
#pragma pack(push, 1)
struct Format { u16 format, channels; u32 rate, bytes; u16 align, bits, size; };
#pragma pack(pop)
struct Description
{
    u64 sizeAndFlags;
    u32 bytes, reserved;
    Format* format;
    u32 effects;
    void* fx;
};
struct Caps { u32 size, flags, bytes, reserved; };
struct Position { u32 offset; void* event; };
struct Capture
{
    void** methods;
    void* dll;
    Object* device;
    Object* buffer;
    void* event;
    u32 bytes;
};
using Create = int (*)(const Guid*, Object**, void*);
extern "C"
{
    __declspec(dllimport) void* LoadLibraryA(const char*);
    __declspec(dllimport) Create GetProcAddress(void*, const char*);
    __declspec(dllimport) int GetVersionExA(Version*);
    __declspec(dllimport) void* CreateEventA(void*, int, int, const char*);
    __declspec(dllimport) int CoCreateInstance(const Guid*, void*, u32, const Guid*, Object**);
    void Shutdown_1402A4930(Capture*);
    int AtExit_14117FCD8(void (*)());
    void Release_141213FC0();
    extern const Guid g_DeviceClass_14133C290, g_DeviceInterface_14133C2A0;
    extern const Guid g_Default_1412D6EB0, g_Notify_1412D6EC0;
    extern Object* g_Enumerator_142865530;
    extern byte g_Listener_142865520[];
}

struct Init
{
    Init()
    {
        if (CoCreateInstance(&g_DeviceClass_14133C290, nullptr, 1, &g_DeviceInterface_14133C2A0, &g_Enumerator_142865530) >= 0)
            Call<0x30>(g_Enumerator_142865530, g_Listener_142865520);
        AtExit_14117FCD8(Release_141213FC0);
    }
};

static FORCEINLINE bool UpdatedAudio()
{
    Version v = {};
    v.size = sizeof(v);
    return GetVersionExA(&v) && (v.major > 6 || (v.major == 6 && v.minor >= 1));
}
}

// @decomp va=0x1402a4690 symbol=VoiceInit_1402A4690 status=cleaned name=VoiceRecord_DSound::Init subsys=engine_core
extern "C" DECOMP_NOINLINE bool VoiceInit_1402A4690(Capture* self, int rate)
{
    Shutdown_1402A4930(self);
    static Init init;
    Format format = {1, 1, u32(rate), u32(rate * 2), 2, 16, sizeof(Format)};
    self->dll = LoadLibraryA("dsound.dll");
    if (self->dll)
    {
        Create create = GetProcAddress(self->dll, "DirectSoundCaptureCreate");
        if (create && create(!UpdatedAudio() ? &g_Default_1412D6EB0 : nullptr, &self->device, nullptr) >= 0)
        {
            Description desc = {};
            desc.sizeAndFlags = sizeof(desc);
            desc.format = &format;
            desc.bytes = 44100;
            if (Call<0x18>(self->device, &desc, &self->buffer, nullptr) >= 0)
            {
                Caps caps = {};
                caps.size = sizeof(caps);
                if (Call<0x18>(self->buffer, &caps) >= 0)
                {
                    self->bytes = caps.bytes;
                    self->event = CreateEventA(nullptr, false, false, nullptr);
                    if (self->event)
                    {
                        Position pos = {desc.bytes - 1, self->event};
                        Object* notify;
                        if (Call<0>(self->buffer, &g_Notify_1412D6EC0, &notify) >= 0)
                        {
                            int status = Call<0x18>(notify, 1, &pos);
                            Call<0x10>(notify);
                            if (status >= 0)
                                return Call<0x48>(self->buffer, 1) >= 0;
                        }
                    }
                }
            }
        }
    }
    Shutdown_1402A4930(self);
    return false;
}
