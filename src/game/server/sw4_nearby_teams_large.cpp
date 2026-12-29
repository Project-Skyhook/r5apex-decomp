// Server nearby allies, nearby allyscore, nearby enemies, and related helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace NearbyTeams
{
struct Team
{
    float enemies[3], allies[3];
    float enemyScore[3], allyScore[3];
};
struct Area
{
    byte pad[0xb50];
    Team teams[32];
};
extern unsigned teamCount_165C56478;
extern int Range_140E15750(const char*);
extern void Recalculate_140E16EB0(Area*);
extern void Error_1408DDB70(const char*, ...);
}
using namespace NearbyTeams;

// @decomp va=0x140e17540 symbol=NearbyAllies_140E17540 status=cleaned name=NearbyAllies subsys=server_and_world
extern "C" DECOMP_NOINLINE float NearbyAllies_140E17540(Area* area, int team, const char* range)
{
    int index = Range_140E15750(range);
    if (unsigned(team) >= teamCount_165C56478)
    {
        Error_1408DDB70("NumNearbyAllies: team %d is invalid", team);
        return area->teams[0].allies[index];
    }
    Recalculate_140E16EB0(area);
    return reinterpret_cast<Area*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(area) + team * sizeof(Team))))->teams[0].allies[index];
}

// @decomp va=0x140e175c0 symbol=NearbyAllyscore_140E175C0 status=cleaned name=NearbyAllyscore subsys=server_and_world
extern "C" DECOMP_NOINLINE float NearbyAllyscore_140E175C0(Area* area, int team, const char* range)
{
    int index = Range_140E15750(range);
    if (unsigned(team) >= teamCount_165C56478)
    {
        Error_1408DDB70("NumNearbyAllies: team %d is invalid", team);
        return area->teams[0].allyScore[index];
    }
    Recalculate_140E16EB0(area);
    return reinterpret_cast<Area*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(area) + team * sizeof(Team))))->teams[0].allyScore[index];
}

// @decomp va=0x140e17640 symbol=NearbyEnemies_140E17640 status=cleaned name=NearbyEnemies subsys=server_and_world
extern "C" DECOMP_NOINLINE float NearbyEnemies_140E17640(Area* area, int team, const char* range)
{
    int index = Range_140E15750(range);
    if (unsigned(team) >= teamCount_165C56478)
    {
        Error_1408DDB70("NumNearbyAllies: team %d is invalid", team);
        return area->teams[0].enemies[index];
    }
    Recalculate_140E16EB0(area);
    return reinterpret_cast<Area*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(area) + team * sizeof(Team))))->teams[0].enemies[index];
}

// @decomp va=0x140e176c0 symbol=NearbyEnemyscore_140E176C0 status=cleaned name=NearbyEnemyscore subsys=server_and_world
extern "C" DECOMP_NOINLINE float NearbyEnemyscore_140E176C0(Area* area, int team, const char* range)
{
    int index = Range_140E15750(range);
    if (unsigned(team) >= teamCount_165C56478)
    {
        Error_1408DDB70("NumNearbyAllies: team %d is invalid", team);
        return area->teams[0].enemyScore[index];
    }
    Recalculate_140E16EB0(area);
    return reinterpret_cast<Area*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(area) + team * sizeof(Team))))->teams[0].enemyScore[index];
}
