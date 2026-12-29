// Server AI weapon attachment point resolution helper.
#include <string.h>

static __forceinline void Copy(char* dest, const char* src)
{
    while ((*dest++ = *src++) != 0) {}
}

// @decomp va=0x140ed65f0 symbol=AI_ResolveAttachment_140ED65F0 status=cleaned name=AI_ResolveAttachment subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_ResolveAttachment_140ED65F0(void*, char* attachment, int hand)
{
    if (!strcmp(attachment, "addon_baseshooter"))
    {
        switch (hand)
        {
        case 0:
            Copy(attachment, "anim_attachment_lh");
            break;
        case 1:
            Copy(attachment, "anim_attachment_rh");
            break;
        default:
            Copy(attachment, "");
            break;
        }
    }
    else
        Copy(attachment, "");
}
