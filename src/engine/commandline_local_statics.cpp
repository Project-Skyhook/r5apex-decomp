// @decomp-flags /GA /std:c++20 /d2ssa-sdsu-trees-
#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int*);
extern "C" void _Init_thread_footer(int*);

namespace {
struct CommandLine
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual const char* CheckParm(const char*, const char**);
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual int FindParm(const char*);
};
}

extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;

// @decomp va=0x1408d4e40 symbol=CommandLine_CachedTools_8D4E40 status=matched name=sub_1408d4e40 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CommandLine_CachedTools_8D4E40()
{
    static int guard;
    static bool enabled;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
            enabled = cmd->CheckParm("-tools", nullptr) != nullptr;
            _Init_thread_footer(&guard);
        }
    }
    return enabled;
}

// @decomp va=0x1408d4ec0 symbol=CommandLine_CachedFnf_8D4EC0 status=matched name=sub_1408d4ec0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CommandLine_CachedFnf_8D4EC0()
{
    static int guard;
    static bool enabled;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
            enabled = cmd->CheckParm("-fnf", nullptr) != nullptr;
            _Init_thread_footer(&guard);
        }
    }
    return enabled;
}

// @decomp va=0x1408d4f40 symbol=CommandLine_CachedQa_8D4F40 status=matched name=sub_1408d4f40 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CommandLine_CachedQa_8D4F40()
{
    static int guard;
    static bool enabled;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
            enabled = cmd->CheckParm("-qa", nullptr) != nullptr;
            _Init_thread_footer(&guard);
        }
    }
    return enabled;
}

// @decomp va=0x140c68180 symbol=CommandLine_CachedTools_C68180 status=matched name=sub_140c68180 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CommandLine_CachedTools_C68180()
{
    static int guard;
    static bool enabled;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
            enabled = cmd->CheckParm("-tools", nullptr) != nullptr;
            _Init_thread_footer(&guard);
        }
    }
    return enabled;
}

// @decomp va=0x140c68200 symbol=CommandLine_CachedFnf_C68200 status=matched name=sub_140c68200 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CommandLine_CachedFnf_C68200()
{
    static int guard;
    static bool enabled;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
            enabled = cmd->CheckParm("-fnf", nullptr) != nullptr;
            _Init_thread_footer(&guard);
        }
    }
    return enabled;
}

// @decomp va=0x140c68280 symbol=CommandLine_CachedQa_C68280 status=matched name=sub_140c68280 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CommandLine_CachedQa_C68280()
{
    static int guard;
    static bool enabled;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
            enabled = cmd->CheckParm("-qa", nullptr) != nullptr;
            _Init_thread_footer(&guard);
        }
    }
    return enabled;
}

extern "C" const u8* g_Timeout_1417333F8;

// @decomp va=0x140211220 symbol=CommandLine_GetTimeout_211220 status=matched name=sub_140211220 subsys=engine_core
extern "C" DECOMP_NOINLINE float CommandLine_GetTimeout_211220()
{
    static int guard;
    static bool disabled;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
            disabled = cmd->FindParm("-notimeout") != 0;
            _Init_thread_footer(&guard);
        }
    }
    if (disabled)
        return 999999.0f;
    return *reinterpret_cast<const float*>(g_Timeout_1417333F8 + 0x68);
}

extern "C" const u8* g_Timeout_141733498;

// @decomp va=0x1402112c0 symbol=CommandLine_GetTimeout_2112C0 status=matched name=sub_1402112c0 subsys=engine_core
extern "C" DECOMP_NOINLINE float CommandLine_GetTimeout_2112C0()
{
    static int guard;
    static bool disabled;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
            disabled = cmd->FindParm("-notimeout") != 0;
            _Init_thread_footer(&guard);
        }
    }
    if (disabled)
        return 999999.0f;
    return *reinterpret_cast<const float*>(g_Timeout_141733498 + 0x68);
}

extern "C" __declspec(dllimport) char* __stdcall GetCommandLineA();
extern "C" const char* FindSubstring_14047C870(const char*, const char*);

// @decomp va=0x14038dc60 symbol=CommandLine_UnbufferedIO_38DC60 status=matched name=sub_14038dc60 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CommandLine_UnbufferedIO_38DC60()
{
    static int guard;
    static bool enabled;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            enabled = FindSubstring_14047C870(GetCommandLineA(), "-unbuffered_io") != nullptr;
            _Init_thread_footer(&guard);
        }
    }
    return enabled;
}
