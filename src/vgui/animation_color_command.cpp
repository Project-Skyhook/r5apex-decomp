#include "tier0/platform.h"

namespace
{
struct Color { byte r, g, b, a; };
struct Key
{
    u16 type, symbol;
    float color[4];
    int mode;
    float parameter, delay, duration;
    int reserved[2];
};
struct SymbolTable;
extern "C" SymbolTable g_AnimTable_141F0A400;
extern "C" u16* FindAnimSymbol_140480280(SymbolTable*, u16*, const char*);
extern "C" void AnimReset_140487C80(void*, void*, u16, u16);
extern "C" void AnimAddKey_140488060(void*, void*, int, Key*);
}

// @decomp va=0x140487870 symbol=AnimController_StartColorCommand status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void AnimController_StartColorCommand(void* self, void* panel, const char* command, Color color, float delay, float duration, int mode, float parameter)
{
    u16 symbol;
    u16 index = *FindAnimSymbol_140480280(&g_AnimTable_141F0A400, &symbol, command);
    AnimReset_140487C80(self, panel, index, 0xffff);
    Key key = {};

    key.type = 0;
    key.symbol = index;
    key.color[0] = float(color.r);
    key.color[1] = float(color.g);
    key.color[2] = float(color.b);
    key.color[3] = float(color.a);
    key.mode = mode;
    key.parameter = parameter;
    key.delay = delay;
    key.duration = duration;
    AnimAddKey_140488060(self, panel, 0, &key);
}
