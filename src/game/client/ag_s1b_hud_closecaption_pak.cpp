// CHudCloseCaption::TryLoadSubtitlesPak loader.
#include "tier0/platform.h"

namespace HudCloseCaptionPakImpl
{
struct CHudCloseCaption
{
    u8 m_pad00[0x2CC];
    s32 m_nPakHandle;  // +0x2CC
    u64 m_nReserved;   // +0x2D0
    void* m_pPakData;  // +0x2D8
};

extern "C" u8 g_PakSystem_14171C180;
extern "C" void FormatPath_140709320(char* out, const char* fmt, const char* lang);
extern "C" void FormatPakName_1407094F0(char* out, const char* fmt, const char* lang);
extern "C" s32 LoadRPak_140441C60(const char* pakName, void* pakSys, s32 priority, s32 flags);
extern "C" void* LoadSubtitlesAligned_14046CD60(const char* path);
extern "C" void* LoadSubtitlesUnaligned_14046CD70(const char* path);
} // namespace HudCloseCaptionPakImpl

using namespace HudCloseCaptionPakImpl;

// @decomp va=0x1406f9cc0 symbol=HudCloseCaption_TryLoadSubtitlesPak_1406F9CC0 status=cleaned name=CHudCloseCaption::TryLoadSubtitlesPak subsys=client_entities
extern "C" DECOMP_NOINLINE void HudCloseCaption_TryLoadSubtitlesPak_1406F9CC0(
    CHudCloseCaption* self, const char* lang, bool highPriority)
{
    char fullPath[80];
    char pakName[64];

    FormatPath_140709320(fullPath, "subtitles/subtitles_%s.rpak", lang);
    FormatPakName_1407094F0(pakName, "subtitles_%s.rpak", lang);

    self->m_nPakHandle = LoadRPak_140441C60(pakName, &g_PakSystem_14171C180, (highPriority ? 2 : 0) + 3, 0);
    self->m_nReserved = 0;

    using LoadFn = void* (*)(const char*);
    LoadFn fn = ((reinterpret_cast<uintptr_t>(fullPath) & 3) != 0)
        ? &LoadSubtitlesUnaligned_14046CD70
        : &LoadSubtitlesAligned_14046CD60;
    self->m_pPakData = fn(fullPath);
}
