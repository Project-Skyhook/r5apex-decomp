// Source Engine networksystem: TextureList_OnCommand implementation.
#include "tier0/platform.h"

namespace TextureCommands
{
struct Toggle
{
    bool (**vtable)(Toggle*);
};

struct Preview
{
    void (**vtable)(Preview*);
    byte pad[0x2c8];
    bool showAlpha;
};

struct Panel
{
    void (**vtable)(Panel*, bool, bool);
    byte pad[0x3b0];
    void* list;
    Preview* preview;
    byte reserved[48];
    Toggle* showAlpha;
    Toggle* warnings;
};

extern "C" bool g_ThumbWarnings_141718562;
extern "C" void Close_1404A70D0(Panel*, const char*);
extern "C" void Copy_1402890D0(void*);
extern "C" void Update_1402CDB20();

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}
using namespace TextureCommands;

// @decomp va=0x1402cc700 symbol=TextureList_OnCommand_1402CC700 status=cleaned name=TextureList_OnCommand subsys=network
extern "C" DECOMP_NOINLINE void TextureList_OnCommand_1402CC700(Panel* panel, const char* command)
{
    if (!Compare_140466D30(command, "Close"))
        return Close_1404A70D0(panel, command);

    if (Compare_140466D30(command, "Collapse"))
    {
        if (!Compare_140466D30(command, "ShowAlpha"))
        {
            auto* toggle = panel->showAlpha;
            bool show = toggle->vtable[287](toggle);
            Preview* preview = panel->preview;
            preview->showAlpha = show;
            preview->vtable[5](preview);
            return;
        }
        if (!Compare_140466D30(command, "ThumbWarnings"))
        {
            auto* toggle = panel->warnings;
            g_ThumbWarnings_141718562 = toggle->vtable[287](toggle);
            return;
        }
        if (Compare_140466D30(command, "ViewThumbnails"))
        {
            if (!Compare_140466D30(command, "CopyToClipboard"))
                return Copy_1402890D0(panel->list);
            Update_1402CDB20();
        }
    }
    panel->vtable[72](panel, false, false);
}
