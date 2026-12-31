#include "game/shared/flag_parser.h"

using namespace FlagParser;

extern "C" FlagTree g_FlagTree_1657893A8;
extern "C" const char* g_FlagNames_14131B1C0[8];
extern "C" const char* g_FlagKeys_169509720[];
extern "C" int g_FlagKeyCount_16950CFB8;

// @decomp va=0x140c71530 symbol=ParseFlags_140C71530 status=cleaned name=ParseFlags subsys=server_and_world
extern "C" int ParseFlags_140C71530(uint16 type, const char* text, const char* context, const char* field) {
    return Parse<true>(type, text, context, field, g_FlagTree_1657893A8,
                        g_FlagNames_14131B1C0, g_FlagKeys_169509720, g_FlagKeyCount_16950CFB8);
}
