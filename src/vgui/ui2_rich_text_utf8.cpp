// Source Engine vgui: vgui::RichTextCommon::GetRichTextUtf8 implementation.
#include "tier0/platform.h"

namespace
{
struct RichText
{
    struct Methods
    {
        void* reserved[242];
        void (*GetWideText)(RichText*, int, wchar_t*, int);
    }* methods;
};
extern "C" __declspec(dllimport) int WideCharToMultiByte(unsigned, unsigned, const wchar_t*, int, char*, int, const char*, int*);
}

// @decomp va=0x1404ded50 symbol=GetRichTextUtf8_1404DED50 status=cleaned name=vgui::RichTextCommon::GetRichTextUtf8 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GetRichTextUtf8_1404DED50(RichText* self, int start, char* output, int capacity)
{
    wchar_t wide[4096];
    const s64 size = capacity;
    self->methods->GetWideText(self, start, wide, sizeof(wide));
    if (size > 0)
        output[0] = 0;
    WideCharToMultiByte(65001, 0, wide, -1, output, capacity, nullptr, nullptr);
    if (size > 0)
        output[size - 1] = 0;
}
