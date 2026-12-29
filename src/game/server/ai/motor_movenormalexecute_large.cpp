// Server CAI_Motor normal movement execution handler.
#include "tier0/platform.h"
struct LocalMove
{
    byte pad[48];
    int navigation;
};

struct MoveTrace
{
    byte data[64];
};

struct Motor;
struct MoveHandler;
struct HandlerOps
{
    void* pad[4];
    void (*OnFailed)(MoveHandler*, const LocalMove*, MoveTrace*, int, int*);
};
struct MoveHandler
{
    HandlerOps* ops;
};
struct MotorOps
{
    void* pad[16];
    int (*Ground)(Motor*, const LocalMove*, MoveTrace*);
    int (*Fly)(Motor*, const LocalMove*, MoveTrace*);
};
struct Motor
{
    MotorOps* ops;
    void* owner;
    MoveHandler handler;
    byte pad[0x80];
    float interval;
};

// @decomp va=0x140f053c0 symbol=CAI_Motor_MoveNormalExecute status=cleaned name=CAI_Motor::MoveNormalExecute subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CAI_Motor_MoveNormalExecute(Motor* motor, const LocalMove* move)
{
    MoveTrace trace = {};
    int status;
    if (move->navigation == 0 || move->navigation == 4)
        status = motor->ops->Ground(motor, move, &trace);
    else
        status = motor->ops->Fly(motor, move, &trace);
    static const int results[] = { -97, 0, -98, -99, -99, 0 };
    int result = results[status];
    if (result)
    {
        motor->handler.ops->OnFailed(&motor->handler, move, &trace, status, &result);
        motor->interval = 0;
    }
    return result;
}
