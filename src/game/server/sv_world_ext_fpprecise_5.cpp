// @decomp-flags /fp:precise
#include "game/server/lag_history_movement.h"

using namespace LagHistory;
struct LagCompensation { Vector Movement(Player* p); };

// @decomp va=0x140de4bd0 symbol=?Movement@LagCompensation@@QEAA?AUVector@LagHistory@@PEAUPlayer@3@@Z status=cleaned name=?Movement@LagCompensation@@QEAA?AUVector@LagHistory@@PEAUPlayer@3@@Z subsys=server_and_world
Vector LagCompensation::Movement(Player* p)
{
    Vector result;
    ComputeMovement(&result, p);
    return result;
}
