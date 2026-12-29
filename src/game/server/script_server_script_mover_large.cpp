// Squirrel server script bindings registered on the CScriptMover class.
#include "game/shared/script_class_registration.h"

namespace
{
using namespace ScriptClasses;
using Method = void (*)();
struct Member
{
    Method method;
    int adjustment;
};
using Binder = void (*)(Entry*, void*, Member);

extern "C" int Append_140697E40(Entry** list);
extern "C" Descriptor g_Class_142388610;
extern "C" Descriptor g_Class_1423A31D8;
extern "C" Descriptor g_Class_1427BC300;
extern "C" bool g_Registered_16A313DE8;

extern "C" void Bind_140698EA0(Entry*, void*, Member);
extern "C" void Bind_1406993D0(Entry*, void*, Member);
extern "C" void Bind_1406995A0(Entry*, void*, Member);
extern "C" void Bind_1406997E0(Entry*, void*, Member);
extern "C" void Bind_140699C90(Entry*, void*, Member);
extern "C" void Bind_14069BB60(Entry*, void*, Member);
extern "C" void Bind_14069C040(Entry*, void*, Member);
extern "C" void Bind_1409B13C0(Entry*, void*, Member);
extern "C" void Bind_140A61C80(Entry*, void*, Member);
extern "C" void Bind_140C7CA30(Entry*, void*, Member);
extern "C" void Bind_140C7CAD0(Entry*, void*, Member);
extern "C" void Bind_140C7CBA0(Entry*, void*, Member);
extern "C" void Bind_140C7CCC0(Entry*, void*, Member);
extern "C" void Method_140BCBF70();
extern "C" void Method_140BCBF80();
extern "C" void Method_140C1F6F0();
extern "C" void Method_140C1F7F0();
extern "C" void Method_140C1F980();
extern "C" void Method_140C1F9E0();
extern "C" void Method_140C1FA60();
extern "C" void Method_140C1FAA0();
extern "C" void Method_140C1FB10();
extern "C" void Method_140C1FC50();
extern "C" void Method_140C1FCB0();
extern "C" void Method_140C1FCD0();
extern "C" void Method_140C1FE30();
extern "C" void Method_140C1FE90();
extern "C" void Method_140C1FEF0();
extern "C" void Method_140C1FF90();
extern "C" void Method_140C1FFF0();
extern "C" void Method_140C22D50();
extern "C" void Method_140C23150();
extern "C" void Method_140C23530();
extern "C" void Method_140C23810();
extern "C" void Method_140C23CA0();
extern "C" void Method_140C23FE0();
extern "C" void Method_140C24020();
extern "C" void Method_140C24060();
extern "C" void Method_140C24190();
extern "C" void Method_140C242F0();
extern "C" void Method_140C24B10();
extern "C" void Method_140C24C40();
extern "C" void Method_140C87F30();
extern "C" void Method_140C87FE0();
extern "C" void Method_140C88090();
extern "C" void Method_140C880F0();
extern "C" void Method_140C881A0();
extern "C" void Method_140C88250();
extern "C" void Method_140C88300();
extern "C" void Method_140C88360();
extern "C" void Method_140C883C0();
extern "C" void Method_140C88430();
extern "C" void Method_140C884E0();
extern "C" void Method_140C88540();
extern "C" void Method_140C885F0();
extern "C" void Method_140C886A0();
extern "C" void Method_140C886F0();
extern "C" void Method_140C88750();
extern "C" void Method_140C887B0();
extern "C" void Method_140C88850();
extern "C" void Method_140C888A0();
extern "C" void Method_140C88920();
extern "C" void Method_140C889B0();
extern "C" void Method_140C88A00();
extern "C" void Method_140C88A50();
extern "C" void Method_140C88B40();
extern "C" void Method_140C88BF0();
extern "C" void Method_140C88C50();
extern "C" void Method_140C88CB0();
extern "C" void Method_140C88D60();
extern "C" void Method_140C88DD0();
extern "C" void Method_140C88E80();
extern "C" void Method_140C88EF0();
extern "C" void Method_140C88F40();
extern "C" void Method_140C88FD0();
extern "C" void Method_140C89060();
extern "C" void Method_140C89110();
extern "C" void Method_140C89180();
extern "C" void Method_140C89230();
extern "C" void Method_140C892E0();
extern "C" void Method_140C89350();
extern "C" void Method_140C893C0();
extern "C" void Method_140C89470();
extern "C" void Method_140C894E0();
extern "C" void Method_140C89590();
extern "C" void Method_140C895E0();
extern "C" void Method_140C89650();
extern "C" void Method_140C89700();
extern "C" void Method_140C89770();
extern "C" void Method_140C897D0();
extern "C" void Method_140C89830();
extern "C" void Method_140C89890();
extern "C" void Method_140C89940();
extern "C" void Method_140C899B0();
extern "C" void Method_140C89A80();
extern "C" void Method_140C89AE0();

static DECOMP_FORCEINLINE void AddMethod(Entry*& list, const char* name, const char* native,
                                          const char* help, Method callback, int type,
                                          Binder bind = nullptr, Method target = nullptr,
                                          const char* result = nullptr, const char* params = nullptr,
                                          const char* signature = nullptr, int count = 0)
{
    int index = Append_140697E40(&list);
    Entry& e = list[index];
    e.help = help;
    e.signature = const_cast<char*>(signature);
    e.code = 0;
    e.optional = 0;
    e.returnType = result;
    e.params = params;
    e.name = name;
    e.native = native;
    e.paramCount = count;
    if (bind)
        bind(&e, nullptr, Member{target, 0});
    else
        e.type = type;
    e.callback = reinterpret_cast<void*>(callback);
}
}

// @decomp va=0x140c27c90 symbol=Script_RegisterServerScriptMoverClassFuncs status=cleaned name=Script_RegisterServerScriptMoverClassFuncs subsys=server_and_world
extern "C" void Script_RegisterServerScriptMoverClassFuncs()
{
    if (g_Registered_16A313DE8)
        return;
    g_Registered_16A313DE8 = true;
    Descriptor& desc = g_Class_142388610;
    desc.description = "Script Mover";
    desc.name = "CScriptMover";
    desc.native = "CScriptMover";
    desc.parent = &g_Class_1427BC300;
    desc.next = &g_Class_1423A31D8;

    u64 hash = 0;
    for (const char* p = "CScriptMover"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterDescriptor_1410987F0(hash, &desc);

    Entry*& methods = desc.entries;
    AddMethod(methods, "SetMoveToPositionGround", "SetMoveToPositionGround", "Set desired ground position toward which we will move and stop at, handling moving ground. If the ground entity is changed, the set position will be ignored.", Method_140C89AE0, 0, Bind_140C7CA30, Method_140C1F7F0);
    AddMethod(methods, "SetMoveToPositionWorld", "SetMoveToPositionWorld", "Set desired position toward which we will move and stop at.", Method_140C89A80, 0, Bind_140699C90, Method_140C1F6F0);
    AddMethod(methods, "GetMoveToPositionWorld", "GetMoveToPositionWorld", "Get desired position toward which we will move and stop at.", Method_140C899B0, 3);
    AddMethod(methods, "SetMaxSpeed", "SetMaxSpeed", "Set max/cruising speed for moving to a desired position.", Method_140C89940, 0, Bind_1406993D0, Method_140C1F980);
    AddMethod(methods, "GetMaxSpeed", "GetMaxSpeed", "Get max/cruising speed for moving to a desired position.", Method_140C89890, 1);
    AddMethod(methods, "SetDesiredVelocityHorizontal", "SetDesiredVelocityHorizontal", "Set the drone's desired velocity.", Method_140C89830, 0, Bind_140699C90, Method_140C1FA60);
    AddMethod(methods, "SetDesiredVelocity3D", "SetDesiredVelocity3D", "Set the drone's desired velocity.", Method_140C897D0, 0, Bind_140699C90, Method_140C1F9E0);
    AddMethod(methods, "GetDesiredVelocity", "GetDesiredVelocity", "Get the drone's desired velocity.", Method_140C89770, 3);
    AddMethod(methods, "SetDesiredHeight", "SetDesiredHeight", "Set drone's desired height.", Method_140C89700, 0, Bind_1406993D0, Method_140C1FAA0);
    AddMethod(methods, "GetDesiredHeight", "GetDesiredHeight", "Get drone's desired height.", Method_140C89650, 1);
    AddMethod(methods, "SetDesiredYaw", "SetDesiredYaw", "Overrides the direction to face.", Method_140C895E0, 0, Bind_1406993D0, Method_140C1FB10);
    AddMethod(methods, "ClearDesiredYaw", "ClearDesiredYaw", "Switches back to code control of yaw.", Method_140C89590, 0);
    AddMethod(methods, "GetDesiredYaw", "GetDesiredYaw", "Get yaw override.", Method_140C894E0, 1);
    AddMethod(methods, "SetYawRate", "SetYawRate", "Set the yaw rate.", Method_140C89470, 0, Bind_1406993D0, Method_140C1FC50);
    AddMethod(methods, "GetYawRate", "GetYawRate", "Get the yaw rate.", Method_140C893C0, 1);
    AddMethod(methods, "SetBobScale", "SetBobScale", "Set the amplitude of the random bobbing. Zero is no bobbing.", Method_140C89350, 0, Bind_1406993D0, Method_140C1FCB0);
    AddMethod(methods, "SetBobFrequency", "SetBobFrequency", "Sets the rate of the random bobbing.", Method_140C892E0, 0, Bind_1406993D0, Method_140C1FCD0);
    AddMethod(methods, "GetBobScale", "GetBobScale", "Get the amplitude of the random bobbing. Zero is no bobbing.", Method_140C89230, 1);
    AddMethod(methods, "GetBobFrequency", "GetBobFrequency", "Gets the rate of the random bobbing.", Method_140C89180, 1);
    AddMethod(methods, "SetAccelScale", "SetAccelScale", "When you have a desired velocity set, this controls how fast we accelerate to the desired velocity.", Method_140C89110, 0, Bind_1406993D0, Method_140C1FE30);
    AddMethod(methods, "GetAccelScale", "GetAccelScale", "When you have a desired velocity set, this controls how fast we accelerate to the desired velocity.", Method_140C89060, 1);
    AddMethod(methods, "SetMinimalHeightWorld", "SetMinimalHeightWorld", "Sets an absolute minimal height. Additional velocity will be applied to ensure the mover never goes below this height.", Method_140C88FD0, 0, Bind_1406995A0, Method_140C1FE90);
    AddMethod(methods, "SetMinimalHeightGround", "SetMinimalHeightGround", "Sets an minimal height above the ground. Additional velocity will be applied to ensure the mover never goes below this height.", Method_140C88F40, 0, Bind_1406995A0, Method_140C1FEF0);
    AddMethod(methods, "ClearMinimalHeight", "ClearMinimalHeight", "Clears any absolute minimal height previously set.", Method_140C88EF0, 0);
    AddMethod(methods, "SetRollTorque", "SetRollTorque", "Applies a force that makes the entity spin around its forward axis.", Method_140C88E80, 0, Bind_1406993D0, Method_140C1FF90);
    AddMethod(methods, "GetRollTorque", "GetRollTorque", "Gets the force that makes the entity spin around its forward axis.", Method_140C88DD0, 1);
    AddMethod(methods, "SetSideForce", "SetSideForce", "Applies a force to the entity's left. Combined with SetRollTorque() can create a wobbly trajectory.", Method_140C88D60, 0, Bind_1406993D0, Method_140C1FFF0);
    AddMethod(methods, "GetSideForce", "GetSideForce", "The force to the entity's left. Combined with SetRollTorque() can create a wobbly trajectory.", Method_140C88CB0, 1);
    AddMethod(methods, "AllowNPCGroundEnt", "AllowNPCGroundEnt", "Sets if this script mover and child entities can be a ground entity for NPCs", Method_140C88C50, 0, Bind_140698EA0, Method_140BCBF70);
    AddMethod(methods, "ChangeNPCPathsOnMove", "ChangeNPCPathsOnMove", "Connect/disconnect NPC paths for child entities attached to this, when this moves", Method_140C88BF0, 0, Bind_140698EA0, Method_140BCBF80);
    AddMethod(methods, "Train_MoveToTrainNode", "Script_Train_MoveToTrainNode", "Move along a train node at a given speed and acceleration", Method_140C88B40, 0, Bind_140C7CAD0, Method_140C24060);
    AddMethod(methods, "Train_MoveToTrainNodeEx", "Script_Train_MoveToTrainNodeEx", "Move to the given train node at the given speed.", Method_140C88A50, 0, Bind_140C7CBA0, Method_140C24190);
    AddMethod(methods, "Train_StopSmoothly", "Train_StopSmoothly", "Stop train smoothly", Method_140C88A00, 0);
    AddMethod(methods, "Train_StopImmediately", "Train_StopImmediately", "Stop train immediately", Method_140C889B0, 0);
    AddMethod(methods, "Train_Follow", "Script_Train_Follow", "Follow a mover from a given distance away.", Method_140C88920, 0, Bind_140A61C80, Method_140C242F0);
    AddMethod(methods, "Train_SetStopNode", "Script_Train_SetStopNode", "Stop at the given train node", Method_140C888A0, 0, Bind_1406997E0, Method_140C24B10);
    AddMethod(methods, "Train_ClearBreadcrumbs", "Train_ClearBreadcrumbs", "Clear breadcrumb history on the train", Method_140C88850, 0);
    AddMethod(methods, "Train_AutoRoll", "Train_AutoRoll", "Clear breadcrumb history on the train", Method_140C887B0, 0, Bind_1409B13C0, Method_140C24C40);
    AddMethod(methods, "Train_GetStopNode", "Script_Train_GetStopNode", "Get node the train is currently set to stop at", Method_140C88750, 13);
    AddMethod(methods, "Train_IsMovingToTrainNode", "Train_IsMovingToTrainNode", "Returns true if the train is currently moving to a train node", Method_140C886F0, 6);
    AddMethod(methods, "NonPhysicsStop", "Script_NonPhysicsStop", "Stop all movement/rotation immediately", Method_140C886A0, 0);
    AddMethod(methods, "NonPhysicsMoveTo", "Script_NonPhysicsMoveTo", "Move to a given point over time. Specify total travel time, acceleration time, and deceleration time.", Method_140C885F0, 0, Bind_140C7CCC0, Method_140C22D50);
    AddMethod(methods, "NonPhysicsMoveInWorldSpaceToLocalPos", "Script_NonPhysicsMoveInWorldSpaceToLocalPos", "Move to a given point over time. The point is specified in the local space (i.e. relative to our parent), but the movement is linear in world space.", Method_140C88540, 0, Bind_140C7CCC0, Method_140C23150);
    AddMethod(methods, "NonPhysicsMoveWithGravity", "Script_NonPhysicsMoveWithGravity", "Move with a given starting velocity and apply the given gravity over time", Method_140C884E0, 0, Bind_14069BB60, Method_140C23530);
    AddMethod(methods, "NonPhysicsRotateTo", "Script_NonPhysicsRotateTo", "Rotate to given angles over time. Specify total travel time.", Method_140C88430, 0, Bind_140C7CCC0, Method_140C23810);
    AddMethod(methods, "NonPhysicsRotate", "Script_NonPhysicsRotate", "Rotate around the given axis with the given speed. Use an axis or speed of 0 to stop.", Method_140C883C0, 0, Bind_14069C040, Method_140C23CA0);
    AddMethod(methods, "NonPhysicsSetMoveModeLocal", "Script_NonPhysicsSetMoveModeLocal", "When set true, will use local positions.", Method_140C88360, 0, Bind_140698EA0, Method_140C23FE0);
    AddMethod(methods, "NonPhysicsSetRotateModeLocal", "Script_NonPhysicsSetRotateModeLocal", "When set true, will use local rotation.", Method_140C88300, 0, Bind_140698EA0, Method_140C24020);
    AddMethod(methods, "Train_GetGoalSpeed", "Script_Train_GetGoalSpeed", "Get speed train is trying to go at.", Method_140C88250, 1);
    AddMethod(methods, "Train_GetTotalTimeToGoalSpeed", "Script_Train_GetTotalTimeToGoalSpeed", "Get time until the train reaches its goal speed.", Method_140C881A0, 1);
    AddMethod(methods, "Train_GetCurrentSpeed", "Train_GetCurrentSpeed", "Get current speed moving to train node.", Method_140C880F0, 1);
    AddMethod(methods, "Train_GetLastNode", "Script_Train_GetLastNode", "Get the script_mover_train_node the train was traveling on before it stopped.", Method_140C88090, 13);
    AddMethod(methods, "Train_GetLastDistance", "Script_Train_GetLastDistance", "Get the distance the train was at before it stopped.", Method_140C87FE0, 1);
    AddMethod(methods, "Train_GetLastSpeed", "Train_GetLastSpeed", "Get the speed the train was moving at before it stopped.", Method_140C87F30, 1);
}
