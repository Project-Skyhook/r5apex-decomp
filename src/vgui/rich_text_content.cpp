#include "tier0/platform.h"
#include <malloc.h>
#include <string.h>

namespace
{
using WideText = const wchar_t*;
struct RichTextCommon
{
    struct Methods
    {
        void* pad00[251];
        void (*SetTextWide)(RichTextCommon*, WideText);
        void* pad7E0[31];
        WideText (*LookupLocalized)(RichTextCommon*, const char*, wchar_t*, int);
    }* methods;
};
extern "C" __declspec(dllimport) int MultiByteToWideChar(u32, u32, const char*, int, wchar_t*, int);
}

// @decomp va=0x1404de700 symbol=RichTextCommon_SetText status=cleaned name=vgui::RichTextCommon::SetText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_SetText(RichTextCommon* self, const char* text)
{
    if (text[0] == '#')
    {
        wchar_t buf[1024];
        buf[0] = 0;

        const wchar_t* loc = self->methods->LookupLocalized(self, text, buf, sizeof(buf));
        self->methods->SetTextWide(self, loc);
    }
    else
    {
        size_t len = strlen(text);
        wchar_t* wbuf = (wchar_t*)_alloca(((len + 1) * sizeof(wchar_t) + 15) & ~size_t(15));
        size_t bytes = (len + 1) * sizeof(wchar_t);
        size_t cch = bytes / sizeof(wchar_t);
        wbuf[0] = 0;

        MultiByteToWideChar(65001, 0, text, -1, wbuf, (s32)cch);
        wbuf[cch - 1] = 0;
        self->methods->SetTextWide(self, wbuf);
    }
}
