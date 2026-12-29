#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD forwarders: CHudSubtitles, VideoPanel, and community chat reset.
// ---------------------------------------------------------------------------

extern "C" void Sub_1404C9400(void* self, void* data); // 0x1404c9400
extern "C" void Sub_1404C98C0(void* self, void* data); // 0x1404c98c0
extern "C" void Sub_14078E990(u8 event, const char* text); // 0x14078e990

// @decomp va=0x1406fa8f0 symbol=CHudSubtitles_Forward_1406FA8F0 status=cleaned name=CHudSubtitles::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHudSubtitles_Forward_1406FA8F0(void* self, void* data)
{
    Sub_1404C98C0(self, data);
}

// @decomp va=0x1407504d0 symbol=VideoPanel_Forward_1407504D0 status=cleaned name=VideoPanel::vfunc_101 subsys=client_entities
extern "C" DECOMP_NOINLINE void VideoPanel_Forward_1407504D0(void* self, void* data)
{
    Sub_1404C9400(self, data);
}

// @decomp va=0x140936460 symbol=CHorizontalCommunityChatRoomList_ResetChat_140936460 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_109 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHorizontalCommunityChatRoomList_ResetChat_140936460(byte* self)
{
    self[0x35d] = 0;
    *reinterpret_cast<s64*>(self + 0x350) = -1;
    self[0x360] = 0;
    Sub_14078E990(8, nullptr);
}
