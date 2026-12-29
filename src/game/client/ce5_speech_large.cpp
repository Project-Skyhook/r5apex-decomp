#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: QueueSpeech.
// ---------------------------------------------------------------------------

namespace ClientSpeech
{
using namespace ScriptBinding;
struct Voice;
struct VoiceStatus { u32 padding[3]; u32 state; byte data[0x30]; };
struct VoiceMethods
{
    void* reserved[0xb0/8];
    long (*GetStatus)(Voice*, VoiceStatus*, void*);
};
struct Voice { VoiceMethods* methods; };
struct Message { char text[256]; u32 flags; };

extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const void*, void*, u32, const void*, void**);
extern "C" const byte g_VoiceClass_1412EF648[], g_VoiceInterface_1412EF638[];
extern "C" Voice* g_Voice_14D4DCF90;
extern "C" int g_Mode_1666EDE40;
extern "C" u32 g_Write_1693B4C88, g_Read_1693B4C8C;
extern "C" Message g_Messages_1693B4CA0[];
extern "C" unsigned g_Flags_1685B4A64;
extern "C" void Speak_14091D210(const char*);
extern "C" void CopyText_1411BD6D0(char*, const char*, u64);

static FORCEINLINE bool Initialize()
{
    if (g_Voice_14D4DCF90)
        return true;
    if (CoCreateInstance(g_VoiceClass_1412EF648, nullptr, 23, g_VoiceInterface_1412EF638,
                         reinterpret_cast<void**>(&g_Voice_14D4DCF90)) < 0)
    {
        g_Voice_14D4DCF90 = nullptr;
        return false;
    }
    return g_Voice_14D4DCF90 != nullptr;
}

static FORCEINLINE bool Idle()
{
    bool idle = false;
    if (g_Voice_14D4DCF90)
    {
        VoiceStatus status;
        g_Voice_14D4DCF90->methods->GetStatus(g_Voice_14D4DCF90, &status, nullptr);
        idle = status.state == 1;
        _ReadWriteBarrier();
    }
    return idle;
}

static FORCEINLINE void Submit(const char* text)
{
    if (g_Mode_1666EDE40 == 1 || !Initialize())
        return;
    if (g_Read_1693B4C8C == g_Write_1693B4C88 && Idle())
    {
        Speak_14091D210(text);
        g_Flags_1685B4A64 = 0;
        return;
    }
    u32 next = (g_Write_1693B4C88 + 1) & 127;
    if (next == g_Read_1693B4C8C)
        return;
    CopyText_1411BD6D0(g_Messages_1693B4CA0[g_Write_1693B4C88].text, text, 256);
    g_Messages_1693B4CA0[g_Write_1693B4C88].flags = 0;
    g_Write_1693B4C88 = next;
}

// @decomp va=0x1407aeeb0 symbol=QueueSpeech_1407AEEB0 status=cleaned name=QueueSpeech subsys=client_entities
extern "C" DECOMP_NOINLINE int QueueSpeech_1407AEEB0(VM* vm)
{
    Submit(vm->args[1].stringObject + 0x40);
    return Finish(vm, 0);
}
}
