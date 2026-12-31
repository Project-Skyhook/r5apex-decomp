// @decomp-flags /d2SSAOptimizerCFG-
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct IInputVtbl
{
    u8 m_pad00[0xA8];
    u64 (*GetAppModalSurface)(void* self);
    u8 m_padB0[0x08];
    void (*ReleaseAppModalSurface)(void* self);
};

struct IInput
{
    IInputVtbl* vtbl;
};

struct IEngineVtbl
{
    u8 m_pad00[0xB8];
    void (*StopAudio)(void* self, void* handle);
};

struct IEngine
{
    IEngineVtbl* vtbl;
};

struct VideoPanelVtbl
{
    u64 (*GetVPanel)(void* self);
    u8 m_pad08[0x2A8];
    void (*OnStopped)(void* self);
    u8 m_pad2B8[0x4D0];
    void (*ResetState)(void* self);
};

struct VideoPanel
{
    VideoPanelVtbl* vtbl;
    u8 m_pad08[0x2E0];
    void* audioHandle;
    u8 m_pad2F0[0x10];
    u64 streamType;
    u8 m_pad308[0x104];
    char stopSound[0x100];
};

extern "C" IInput* g_pVGuiInput_14D40B3B8;
extern "C" IEngine* g_pEngine_14D415040;
extern "C" s32 g_SoundRequestEvent_1655B9644;
extern "C" void Sound_SetName_14095B480(const char* name);
extern "C" u64 CommitSound_140956660(u16 type);
}

// @decomp va=0x140751760 symbol=VideoPanel_Stop_140751760 status=cleaned name=VideoPanel::vfunc_263 subsys=client_entities
extern "C" DECOMP_NOINLINE void VideoPanel_Stop_140751760(VideoPanel* self)
{
    self->vtbl->ResetState(self);
    const u64 modal = g_pVGuiInput_14D40B3B8->vtbl->GetAppModalSurface(g_pVGuiInput_14D40B3B8);
    const u64 panel = self->vtbl->GetVPanel(self);
    if (modal == panel)
        g_pVGuiInput_14D40B3B8->vtbl->ReleaseAppModalSurface(g_pVGuiInput_14D40B3B8);

    const u64 type = self->streamType;
    u64 checked;
    _addcarry_u64(0, type, 0, &checked);
    if (type != 0 && checked != 1)
        g_pEngine_14D415040->vtbl->StopAudio(g_pEngine_14D415040, self->audioHandle);

    const char* stopSound = PointerOps::ThroughCarry(self->stopSound);
    if (*stopSound)
    {
        g_SoundRequestEvent_1655B9644 = 2;
        Sound_SetName_14095B480(stopSound);
        CommitSound_140956660(2);
    }

    return self->vtbl->OnStopped(self);
}
