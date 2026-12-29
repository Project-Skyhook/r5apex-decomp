// @decomp-flags /GA
// Source Engine: Cached command-line flag queries (-tools, -fnf, -qa, -notimeout, -unbuffered_io).
#include "tier0/platform.h"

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

// @decomp va=0x1408d4e40 symbol=CommandLine_CachedTools_8D4E40 status=cleaned name=CommandLine_CachedTools_8D4E40 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CommandLine_CachedTools_8D4E40()
{
    static const bool enabled = []() {
        CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        return cmd->CheckParm("-tools", nullptr) != nullptr;
    }();
    return enabled;
}

// @decomp va=0x1408d4ec0 symbol=CommandLine_CachedFnf_8D4EC0 status=cleaned name=CommandLine_CachedFnf_8D4EC0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CommandLine_CachedFnf_8D4EC0()
{
    static const bool enabled = []() {
        CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        return cmd->CheckParm("-fnf", nullptr) != nullptr;
    }();
    return enabled;
}

// @decomp va=0x1408d4f40 symbol=CommandLine_CachedQa_8D4F40 status=cleaned name=CommandLine_CachedQa_8D4F40 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CommandLine_CachedQa_8D4F40()
{
    static const bool enabled = []() {
        CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        return cmd->CheckParm("-qa", nullptr) != nullptr;
    }();
    return enabled;
}

// @decomp va=0x140c68180 symbol=CommandLine_CachedTools_C68180 status=cleaned name=CommandLine_CachedTools_C68180 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CommandLine_CachedTools_C68180()
{
    static const bool enabled = []() {
        CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        return cmd->CheckParm("-tools", nullptr) != nullptr;
    }();
    return enabled;
}

// @decomp va=0x140c68200 symbol=CommandLine_CachedFnf_C68200 status=cleaned name=CommandLine_CachedFnf_C68200 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CommandLine_CachedFnf_C68200()
{
    static const bool enabled = []() {
        CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        return cmd->CheckParm("-fnf", nullptr) != nullptr;
    }();
    return enabled;
}

// @decomp va=0x140c68280 symbol=CommandLine_CachedQa_C68280 status=cleaned name=CommandLine_CachedQa_C68280 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CommandLine_CachedQa_C68280()
{
    static const bool enabled = []() {
        CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        return cmd->CheckParm("-qa", nullptr) != nullptr;
    }();
    return enabled;
}

extern "C" const u8* g_Timeout_1417333F8;

// @decomp va=0x140211220 symbol=CommandLine_GetTimeout_211220 status=cleaned name=CommandLine_GetTimeout_211220 subsys=engine_core
extern "C" DECOMP_NOINLINE float CommandLine_GetTimeout_211220()
{
    static const bool disabled = []() {
        CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        return cmd->FindParm("-notimeout") != 0;
    }();
    if (disabled)
        return 999999.0f;
    return *reinterpret_cast<const float*>(g_Timeout_1417333F8 + 0x68);
}

extern "C" const u8* g_Timeout_141733498;

// @decomp va=0x1402112c0 symbol=CommandLine_GetTimeout_2112C0 status=cleaned name=CommandLine_GetTimeout_2112C0 subsys=engine_core
extern "C" DECOMP_NOINLINE float CommandLine_GetTimeout_2112C0()
{
    static const bool disabled = []() {
        CommandLine* cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        return cmd->FindParm("-notimeout") != 0;
    }();
    if (disabled)
        return 999999.0f;
    return *reinterpret_cast<const float*>(g_Timeout_141733498 + 0x68);
}

extern "C" __declspec(dllimport) char* __stdcall GetCommandLineA();
extern "C" const char* FindSubstring_14047C870(const char*, const char*);

// @decomp va=0x14038dc60 symbol=CommandLine_UnbufferedIO_38DC60 status=cleaned name=CommandLine_UnbufferedIO_38DC60 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CommandLine_UnbufferedIO_38DC60()
{
    static const bool enabled = []() {
        return FindSubstring_14047C870(GetCommandLineA(), "-unbuffered_io") != nullptr;
    }();
    return enabled;
}
