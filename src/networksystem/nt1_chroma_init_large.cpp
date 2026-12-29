// Source Engine networksystem: Chroma_Init implementation.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <windows.h>

namespace
{
extern "C" bool g_ChromaAvailable_16705BA5B;
extern "C" bool g_ChromaActive_16705BA5A;
extern "C" FARPROC g_ChromaInit_14B38B6F0;
extern "C" FARPROC g_ChromaUnInit_14B38B730;
extern "C" FARPROC g_QueryDevice_14B38B710;
extern "C" FARPROC g_ChromaLinkEffect_14B38B718;
extern "C" FARPROC g_HeadsetEffect_14B38B6F8;
extern "C" FARPROC g_KeyboardEffect_14B38B708;
extern "C" FARPROC g_MouseEffect_14B38B720;
extern "C" FARPROC g_MousepadEffect_14B38B740;
extern "C" FARPROC g_KeypadEffect_14B38B748;
extern "C" FARPROC g_CreateEffect_14B38B738;
extern "C" FARPROC g_SetEffect_14B38B728;
extern "C" FARPROC g_DeleteEffect_14B38B700;
extern "C" FARPROC g_KeyboardCreate_141719970;
extern "C" FARPROC g_MouseCreate_141719988;
extern "C" FARPROC g_HeadsetCreate_1417199A0;
extern "C" FARPROC g_MousepadCreate_1417199B8;
extern "C" FARPROC g_KeypadCreate_1417199D0;
extern "C" FARPROC g_ChromaLinkCreate_1417199E8;
extern "C" byte g_ChromaOwner_16709DDF8[];

extern "C" void RegisterChromaEffects_1402B4EC0();
extern "C" void FillChromaEffect_1402B6AC0(byte*, const float*, const float*);
extern "C" void QueueChromaEvent_1402B64C0(void*, void*, const void*, float, float);

__forceinline bool Resolve(HMODULE module, const char* name, FARPROC& function)
{
    function = GetProcAddress(module, name);
    return function != nullptr;
}
}

// @decomp va=0x1402b8b30 symbol=Chroma_Init status=cleaned name=Chroma_Init subsys=network
extern "C" DECOMP_NOINLINE void Chroma_Init()
{
    g_ChromaAvailable_16705BA5B = false;
    g_ChromaActive_16705BA5A = false;
    const auto module = LoadLibraryA("RzChromaSDK64.dll");
    if (!module ||
        !Resolve(module, "Init", g_ChromaInit_14B38B6F0) ||
        !Resolve(module, "UnInit", g_ChromaUnInit_14B38B730) ||
        !Resolve(module, "QueryDevice", g_QueryDevice_14B38B710) ||
        !Resolve(module, "CreateChromaLinkEffect", g_ChromaLinkEffect_14B38B718) ||
        !Resolve(module, "CreateHeadsetEffect", g_HeadsetEffect_14B38B6F8) ||
        !Resolve(module, "CreateKeyboardEffect", g_KeyboardEffect_14B38B708) ||
        !Resolve(module, "CreateMouseEffect", g_MouseEffect_14B38B720) ||
        !Resolve(module, "CreateMousepadEffect", g_MousepadEffect_14B38B740) ||
        !Resolve(module, "CreateKeypadEffect", g_KeypadEffect_14B38B748) ||
        !Resolve(module, "CreateEffect", g_CreateEffect_14B38B738) ||
        !Resolve(module, "SetEffect", g_SetEffect_14B38B728) ||
        !Resolve(module, "DeleteEffect", g_DeleteEffect_14B38B700))
        return;

    g_KeyboardCreate_141719970 = g_KeyboardEffect_14B38B708;
    g_MouseCreate_141719988 = g_MouseEffect_14B38B720;
    g_HeadsetCreate_1417199A0 = g_HeadsetEffect_14B38B6F8;
    g_MousepadCreate_1417199B8 = g_MousepadEffect_14B38B740;
    g_KeypadCreate_1417199D0 = g_KeypadEffect_14B38B748;
    g_ChromaLinkCreate_1417199E8 = g_ChromaLinkEffect_14B38B718;
    RegisterChromaEffects_1402B4EC0();

    float colors[6];
    _mm_storeu_ps(colors, _mm_setr_ps(1.0f, 0.17f, 0.1f, 0.3f));
    colors[4] = colors[5] = 0.0f;
    byte effect[1024];
    FillChromaEffect_1402B6AC0(effect, colors, colors + 3);
    QueueChromaEvent_1402B64C0(g_ChromaOwner_16709DDF8, nullptr, effect, 1.0f, 1.0f);
    g_ChromaAvailable_16705BA5B = true;
}
