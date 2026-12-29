// Source Engine: Classifies BSP map lump indices as selected or excluded.
#include "tier0/platform.h"

// @decomp va=0x140257cf0 symbol=IsSelectedMapLump_140257CF0 status=cleaned name=IsSelectedMapLump subsys=engine_core
extern "C" DECOMP_NOINLINE bool IsSelectedMapLump_140257CF0(unsigned lump)
{
    switch (lump)
    {
    case 0:
    case 2:
    case 4:
    case 14:
    case 24:
    case 35:
    case 36:
    case 40:
    case 42:
    case 54:
    case 55:
    case 80:
    case 81:
    case 82:
    case 83:
    case 85:
    case 102:
    case 122:
    case 123:
    case 125:
        return false;
    case 1:
    case 3:
    case 5:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 30:
    case 37:
    case 38:
    case 39:
    case 71:
    case 72:
    case 73:
    case 74:
    case 79:
    case 98:
    case 99:
    case 100:
    case 101:
    case 103:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
    case 109:
    case 110:
    case 111:
    case 112:
    case 113:
    case 114:
    case 115:
    case 116:
    case 117:
    case 118:
    case 119:
    case 120:
    case 121:
    case 124:
    case 126:
    case 127:
        return true;
    }
    return false;
}
