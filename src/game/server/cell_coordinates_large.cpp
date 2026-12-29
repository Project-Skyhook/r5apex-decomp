// Server entity spatial cell coordinate update helper.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;

static FORCEINLINE void NetworkStateChanged(u8* self)
{
    int index = *reinterpret_cast<u16*>(self + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + short(index) + 32, 0x200);
}

template<class T>
static FORCEINLINE void Set(u8* self, int offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
    {
        NetworkStateChanged(self);
        field = value;
    }
}
}

static FORCEINLINE int CellIndex(float coordinate, int cellSize)
{
    if (coordinate < 0.0f)
        return int(coordinate + 65536.0f) / cellSize;
    return int(coordinate) / cellSize + 65536 / cellSize;
}

// @decomp va=0x140d028a0 symbol=UpdateCellCoordinates_140D028A0 status=cleaned name=UpdateCellCoordinates subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateCellCoordinates_140D028A0(u8* self)
{
    int cellSize = *reinterpret_cast<int*>(self + 0x540);
    const float* origin = reinterpret_cast<float*>(self + 0x554);
    int x = CellIndex(origin[0], cellSize);
    int y = CellIndex(origin[1], cellSize);
    int z = CellIndex(origin[2], cellSize);
    Set(self, 0x548, x);
    Set(self, 0x54c, y);
    Set(self, 0x550, z);
}
