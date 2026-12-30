#include "tier0/platform.h"

namespace
{
template<class Char>
struct LocaleString
{
    Char* value;
    Char initial;

    void Init()
    {
        value = nullptr;
        initial = 0;
    }
};

struct LocaleInfo
{
    u64 lock;
    LocaleString<char> dates, times;
    LocaleString<wchar_t> wideDates, wideTimes;
    LocaleString<char> oldName, newName;
};

struct LocaleError
{
    void* methods;
    const char* message;
    bool ownsMessage;
};

extern "C" {
    void Enter_1411595C8(void* lock, int kind);
    void InitInfo_14115F5E8(LocaleInfo*, const char*);
    void* StdFacet_Ctor_M3(void* error, const char* message);
    extern const byte g_LocaleErrorInfo_14170B4F0[];
    __declspec(noreturn) void ThrowException_14119FE08(void*, const void*);
}
}

// @decomp va=0x140401740 symbol=LocaleInfo_Init status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE LocaleInfo* LocaleInfo_Init(LocaleInfo* info, const char* name)
{
    Enter_1411595C8(&info->lock, 0);
    info->dates.Init();
    info->times.Init();
    info->wideDates.Init();
    info->wideTimes.Init();
    info->oldName.Init();
    info->newName.Init();
    if (!name)
    {
        LocaleError error;
        StdFacet_Ctor_M3(&error, "bad locale name");
        ThrowException_14119FE08(&error, g_LocaleErrorInfo_14170B4F0);
    }
    InitInfo_14115F5E8(info, name);
    return info;
}
