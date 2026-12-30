#include <intrin.h>
#include "tier0/memalloc.h"

namespace
{
struct DrawCommand
{
    int font;
    short x;
    short y;
    unsigned short character;
    unsigned char type;
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
};

struct HudMessageRenderer
{
    byte reservedBeforeFont[0x4d8];
    int font;
    DrawCommand* commands;
    long long capacity;
    long long storageFlags;
    int commandCount;
};

struct Surface
{
    struct Methods
    {
        void* reservedBeforeFont[0xb0 / 8];
        void (*SetTextFont)(Surface*, int);
        void* reservedBeforeColor[(0xc8 - 0xb8) / 8];
        void (*SetTextColor)(Surface*, int, int, int, int);
        void (*SetTextPosition)(Surface*, int, int);
        void* reservedBeforeDraw[(0x118 - 0xd8) / 8];
        void (*DrawCharacter)(Surface*, unsigned short);
        void* reservedBeforeCharacterWidths[(0x2d8 - 0x120) / 8];
        void (*GetCharacterWidths)(Surface*, int, int, int&, int&, int&);
    }* methods;
};
}
extern "C" Surface* g_Surface_14D40B3B0;

// @decomp va=0x140728610 symbol=DrawHudMessageCommands_140728610 status=cleaned name=DrawHudMessageCommands subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawHudMessageCommands_140728610(HudMessageRenderer* hud)
{
    int x = 0;
    int y = 0;
    auto* surface = g_Surface_14D40B3B0;
    surface->methods->SetTextFont(surface, hud->font);

    const ptrdiff_t count = hud->commandCount;
    for (ptrdiff_t i = 0; i < count; ++i)
    {
        const DrawCommand& command = hud->commands[i];
        switch (command.type)
        {
        case 1:
            x = command.x;
            y = command.y;
            break;
        case 2:
            if (hud->font)
            {
                int a, b, c;
                surface = g_Surface_14D40B3B0;
                surface->methods->GetCharacterWidths(surface, hud->font, command.character, a, b, c);
                if (command.character > ' ')
                {
                    surface = g_Surface_14D40B3B0;
                    surface->methods->SetTextColor(surface, command.red, command.green, command.blue, command.alpha);
                    surface = g_Surface_14D40B3B0;
                    surface->methods->SetTextPosition(surface, x, y);
                    surface = g_Surface_14D40B3B0;
                    surface->methods->DrawCharacter(surface, command.character);
                }
                x += a + b + c;
            }
            break;
        case 3:
        {
            surface = g_Surface_14D40B3B0;
            const int font = command.font;
            hud->font = font;
            surface->methods->SetTextFont(surface, font);
            break;
        }
        }
    }

    static_cast<volatile HudMessageRenderer*>(hud)->commandCount = 0;
    u64 hudValue;
    _addcarry_u64(0, reinterpret_cast<u64>(hud), 0, &hudValue);
    hud = reinterpret_cast<HudMessageRenderer*>(hudValue);
    if (hud->storageFlags >= 0)
    {
        auto* commands = hud->commands;
        if (commands)
        {
            auto* allocator = g_pMemAlloc_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                commands = hud->commands;
                g_pMemAlloc_14D40B538 = allocator;
            }
            allocator->FreeImpl(commands);
            hud->commands = nullptr;
        }
        hud->capacity = 0;
    }
}
