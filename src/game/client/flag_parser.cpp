#include "game/shared/flag_parser.h"

using namespace FlagParser;

extern "C" FlagTree g_FlagTree_1647CCF48;
extern "C" const char* g_FlagNames_14131A3A0[8];
extern "C" const char* g_FlagKeys_1685A00A0[];
extern "C" int g_FlagKeyCount_16859D65C;

// @decomp va=0x1408dfbf0 symbol=GetFlagsFromString_Internal status=cleaned name=GetFlagsFromString_Internal subsys=client_entities
extern "C" unsigned GetFlagsFromString_Internal(uint16 type, const char* text, const char* context, const char* field) {
    return Parse<false>(type, text, context, field, g_FlagTree_1647CCF48,
                        g_FlagNames_14131A3A0, g_FlagKeys_1685A00A0, g_FlagKeyCount_16859D65C);
}
