// Filesystem: implements ImeGetDefaultBounds, FileSearchFirst, WaitForInputMessages, VoiceCodecReset, and 2 more.
#include "tier0/platform.h"
extern "C" __declspec(dllimport) void* FindFirstFileExA(const char*, int, void*, int, void*, unsigned);
extern "C" __declspec(dllimport) unsigned MsgWaitForMultipleObjects(unsigned, void*, int, unsigned, unsigned);
extern "C" unsigned Localize_FindIndex_1403A57C0(void*, const char*);
struct InputRect { int left, top, right, bottom; };
// @decomp va=0x14039cff0 symbol=ImeGetDefaultBounds status=cleaned name=ImeGetDefaultBounds subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int ImeGetDefaultBounds(void*, int, int, InputRect* bounds, int* clipped)
{
    if (bounds)
        *bounds = {0, 0, 1, 1};
    if (clipped)
        *clipped = 0;
    return 0;
}
// @decomp va=0x14038e3b0 symbol=FileSearchFirst status=cleaned name=FileSearchFirst subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* FileSearchFirst(void*, const char* pattern, void* data)
{
    return FindFirstFileExA(pattern, 1, data, 0, nullptr, 0);
}
// @decomp va=0x14039ef30 symbol=WaitForInputMessages status=cleaned name=WaitForInputMessages subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void WaitForInputMessages(u8* self, int timeout)
{
    MsgWaitForMultipleObjects(1, self + 0x17c8, 0, timeout >= 0 ? timeout : -1, 0x1cbf);
}
// @decomp va=0x140364f60 symbol=VoiceCodecReset status=cleaned name=VoiceCodecReset subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool VoiceCodecReset(void*** self)
{
    using Control = void(*)(void*, int, void*);
    reinterpret_cast<Control>((*reinterpret_cast<void***>(self[2]))[10])(self[2], 26, nullptr);
    reinterpret_cast<Control>((*reinterpret_cast<void***>(self[3]))[11])(self[3], 26, nullptr);
    return true;
}
// @decomp va=0x1403a5780 symbol=LocalizeFindValueSafe status=cleaned name=LocalizeFindValueSafe subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const wchar_t* LocalizeFindValueSafe(u8* self, const char* token)
{
    unsigned index = Localize_FindIndex_1403A57C0(self, token);
    if (index != ~0u)
    {
        const u8* table = *reinterpret_cast<u8**>(self + 0x50);
        int offset = *reinterpret_cast<const int*>(table + u64(index) * 32 + 16);
        const wchar_t* result = *reinterpret_cast<wchar_t**>(self + 0xa0) + offset;
        if (result)
            return result;
    }
    return L"";
}
// @decomp va=0x1403aa3e0 symbol=CountActiveColorLookups status=cleaned name=CountActiveColorLookups subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CountActiveColorLookups(u8* self)
{
    int count = 0;
    for (int i = 0; i < *reinterpret_cast<int*>(self + 32); ++i)
    {
        if (i >= 3 || (*reinterpret_cast<float***>(self + 8))[i][7] <= 0.0f)
            break;
        ++count;
    }
    return count;
}

