// Server ?movement@lag compensation@@qeaa?au vector@lag history@@peau player@3@@z.
// @decomp-flags /fp:precise
#include <intrin.h>
namespace LagHistory
{
struct Vector { float x, y, z; };
struct Globals { char pad[0x10]; float time; char gap[0x30]; float interval; };
extern Globals* gpGlobals_14D4EC368;
struct ConVar { char pad[0x6c]; int ticks; };
extern ConVar* g_Offset_1427B6DB8;
struct Command { char pad[8]; float time; };
struct Sample { float time; Vector movement; };
struct Player
{
    char pad[0x234];
    unsigned flags;
    char gap[0x6578 - 0x238];
    Command* cmd;
    char gap2[0x769c - 0x6580];
    Sample history[16];
    int head, reserved;
    Vector movement;
};
extern Vector g_Zero_167215060;
extern bool g_Active_169582EEC;
extern float g_Override_169582EE8;
extern float g_Time_14D4ED1E8;
}
using namespace LagHistory;
struct LagCompensation { Vector Movement(Player* p); };

// @decomp va=0x140de4bd0 symbol=?Movement@LagCompensation@@QEAA?AUVector@LagHistory@@PEAUPlayer@3@@Z status=cleaned name=?Movement@LagCompensation@@QEAA?AUVector@LagHistory@@PEAUPlayer@3@@Z subsys=server_and_world
Vector LagCompensation::Movement(Player* p)
{
    float time = p->cmd->time + g_Offset_1427B6DB8->ticks * gpGlobals_14D4EC368->interval;
    if (static_cast<unsigned char>(p->flags >> 7) & 1)
        return g_Zero_167215060;
    Vector movement = {0,0,0};
    float previous = g_Active_169582EEC ? g_Override_169582EE8 :
        (g_Time_14D4ED1E8 != 0 ? g_Time_14D4ED1E8 : gpGlobals_14D4EC368->time);
    const Vector* delta = &p->movement;
    if (time >= previous)
        return movement;
    {
        for (int i = 0; i < 16; ++i)
        {
            int index = (p->head + 15 - i) % 16;
            float sampleTime = p->history[index].time;
            if (time > sampleTime)
            {
                float t = (time - previous) / (sampleTime - previous);
                movement.x += delta->x * t;
                movement.y += delta->y * t;
                movement.z += delta->z * t;
                return movement;
            }
            movement.x += delta->x;
            movement.y += delta->y;
            movement.z += delta->z;
            previous = sampleTime;
            delta = &p->history[index].movement;
        }
        movement.x += delta->x;
        movement.y += delta->y;
        movement.z += delta->z;
    }
    return movement;
}
