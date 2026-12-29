#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CBaseHudChatInputLine::vfunc_139 (LayoutHudChatInput).
// ---------------------------------------------------------------------------

namespace
{
struct Panel;

struct ChatInputLine
{
    struct Methods
    {
        void* (*GetHandle)(ChatInputLine*);
    }* methods;
    byte reserved[0x280 - 8];
    Panel* input;
    Panel* prompt;
};

struct Panel
{
    struct Methods
    {
        void* reserved[241];
        void (*GetContentSize)(Panel*, int*, int*);
    }* methods;
};

struct PanelManager
{
    struct Methods
    {
        void* reserved[12];
        void (*GetSize)(PanelManager*, void*, int*, int*);
    }* methods;
};

extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Sub_1404C91E0(void*);
extern "C" void SetBounds_1404C3930(Panel*, int x, int y, int width, int height);
}

// @decomp va=0x1406f25c0 symbol=LayoutHudChatInput status=cleaned name=CBaseHudChatInputLine::vfunc_139 subsys=client_entities
extern "C" DECOMP_NOINLINE void LayoutHudChatInput(ChatInputLine* line)
{
    Sub_1404C91E0(line);
    auto* manager = g_PanelManager_14D40B358;
    auto* managerMethods = manager->methods;
    const auto handle = line->methods->GetHandle(line);

    int width;
    int height;
    int inputWidth;
    int inputHeight;
    managerMethods->GetSize(manager, handle, &width, &height);
    line->input->methods->GetContentSize(line->input, &inputWidth, &inputHeight);
    SetBounds_1404C3930(line->input, 0, 0, inputWidth, height);

    const int promptX = inputWidth + 2;
    SetBounds_1404C3930(line->prompt, promptX, 0, width - promptX, height);
}
