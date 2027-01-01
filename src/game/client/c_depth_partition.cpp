// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include <algorithm>

#include "tier0/platform.h"

// Keep the record fields together when partitioning visible items by depth.
namespace ClientDepthOrder
{
struct Point
{
    float x, y, z;

    FORCEINLINE void Copy(const Point& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

struct Record
{
    u64 key;
    float depth;
    Point position;
    int index, serial;
    byte flags;

    FORCEINLINE Record& operator=(const Record& other)
    {
        key = other.key;
        depth = other.depth;
        position.Copy(other.position);
        index = other.index;
        serial = other.serial;
        flags = other.flags;
        return *this;
    }
};

struct Less
{
    bool operator()(const Record& a, const Record& b) const
    {
        return a.depth < b.depth;
    }
};
}

// @decomp va=0x1409017e0 symbol=??$_Partition_by_median_guess_unchecked@PEAURecord@ClientDepthOrder@@ULess@2@@std@@YA?AU?$pair@PEAURecord@ClientDepthOrder@@PEAU12@@0@PEAURecord@ClientDepthOrder@@0ULess@3@@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<ClientDepthOrder::Record,Less> subsys=client_entities
template std::pair<ClientDepthOrder::Record*, ClientDepthOrder::Record*>
std::_Partition_by_median_guess_unchecked(
    ClientDepthOrder::Record*, ClientDepthOrder::Record*, ClientDepthOrder::Less);
