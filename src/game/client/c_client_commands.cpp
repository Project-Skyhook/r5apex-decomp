#include "tier0/platform.h"

namespace
{
struct Command
{
    int source;
    int argc;
    byte pad[0x408];
    const char* argv[64];
};

struct Input
{
    void** methods;
    byte pad08[0x84];
    byte cameraCommand;
    byte pad8d[0x183];
    float anchorX, anchorY;
};

struct ShadowRotation
{
    float xPlus, xMinus;
    float yPlus, yMinus;
};

extern "C" ShadowRotation g_ShadowRotation_1422B6BD8;
extern "C" Input g_Input_1422D0710;

struct Entity
{
    void** methods;
    byte pad[0x8b0 - 8];
    byte debugBounds;
};

struct Entry
{
    Entity* entity;
    u32 serial;
    byte pad[20];
};

struct EntityList
{
    void* methods;
    Entry entries[65536];
};

extern "C" EntityList g_EntityList_141F33F50;
extern "C" void HandleAbility_140701B60(const Command& args, int released, int held, int source);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" Entity* FindEntityUnderCrosshair_140622750();
}

// @decomp va=0x140622c70 symbol=ToggleEntityBounds_140622C70 status=cleaned name=ToggleEntityBounds subsys=client_entities
extern "C" DECOMP_NOINLINE void ToggleEntityBounds_140622C70(int mask, const Command& args)
{
    Entity* entity;
    int index = -1;
    if (args.argc >= 2)
    {
        index = ParseInt_1411ADD80(args.argv[1]);
        if (index == 0 && (args.argc > 1 ? args.argv[1] : "")[0] != '0')
            return;
    }
    if (index == -1)
        entity = FindEntityUnderCrosshair_140622750();
    else
    {
        Entity* target;
        if (index <= -2)
            target = g_EntityList_141F33F50.entries[static_cast<s32>(0x3ffeu - index)].entity;
        else if (index >= 0)
            target = g_EntityList_141F33F50.entries[index].entity;
        else
            return;
        if (!target)
            return;
        using GetEntity = Entity* (*)(Entity*);
        entity = reinterpret_cast<GetEntity>(target->methods[6])(target);
    }
    if (entity)
    {
        if (entity->debugBounds & mask)
            entity->debugBounds &= ~mask;
        else
            entity->debugBounds |= mask;
    }
}

// @decomp va=0x140633870 symbol=ShadowRotateXPlusDown status=cleaned name=ShadowRotateXPlusDown subsys=client_entities
extern "C" DECOMP_NOINLINE void ShadowRotateXPlusDown()
{
    g_ShadowRotation_1422B6BD8.xPlus = 1.0f;
}

// @decomp va=0x140633890 symbol=ShadowRotateXPlusUp status=cleaned name=ShadowRotateXPlusUp subsys=client_entities
extern "C" DECOMP_NOINLINE void ShadowRotateXPlusUp()
{
    g_ShadowRotation_1422B6BD8.xPlus = 0.0f;
}

// @decomp va=0x1406338a0 symbol=ShadowRotateXMinusDown status=cleaned name=ShadowRotateXMinusDown subsys=client_entities
extern "C" DECOMP_NOINLINE void ShadowRotateXMinusDown()
{
    g_ShadowRotation_1422B6BD8.xMinus = -1.0f;
}

// @decomp va=0x1406338c0 symbol=ShadowRotateXMinusUp status=cleaned name=ShadowRotateXMinusUp subsys=client_entities
extern "C" DECOMP_NOINLINE void ShadowRotateXMinusUp()
{
    g_ShadowRotation_1422B6BD8.xMinus = 0.0f;
}

// @decomp va=0x1406338d0 symbol=ShadowRotateYPlusDown status=cleaned name=ShadowRotateYPlusDown subsys=client_entities
extern "C" DECOMP_NOINLINE void ShadowRotateYPlusDown()
{
    g_ShadowRotation_1422B6BD8.yPlus = 1.0f;
}

// @decomp va=0x1406338f0 symbol=ShadowRotateYPlusUp status=cleaned name=ShadowRotateYPlusUp subsys=client_entities
extern "C" DECOMP_NOINLINE void ShadowRotateYPlusUp()
{
    g_ShadowRotation_1422B6BD8.yPlus = 0.0f;
}

// @decomp va=0x140633900 symbol=ShadowRotateYMinusDown status=cleaned name=ShadowRotateYMinusDown subsys=client_entities
extern "C" DECOMP_NOINLINE void ShadowRotateYMinusDown()
{
    g_ShadowRotation_1422B6BD8.yMinus = -1.0f;
}

// @decomp va=0x140633920 symbol=ShadowRotateYMinusUp status=cleaned name=ShadowRotateYMinusUp subsys=client_entities
extern "C" DECOMP_NOINLINE void ShadowRotateYMinusUp()
{
    g_ShadowRotation_1422B6BD8.yMinus = 0.0f;
}

// @decomp va=0x1406faca0 symbol=CameraMouseMoveDown status=cleaned name=CameraMouseMoveDown subsys=client_entities
extern "C" DECOMP_NOINLINE void CameraMouseMoveDown()
{
    using Handler = void (*)(Input*);
    reinterpret_cast<Handler>(g_Input_1422D0710.methods[0x138 / sizeof(void*)])(&g_Input_1422D0710);
}

// @decomp va=0x1406facc0 symbol=CameraMouseMoveUp status=cleaned name=CameraMouseMoveUp subsys=client_entities
extern "C" DECOMP_NOINLINE void CameraMouseMoveUp()
{
    using Handler = void (*)(Input*);
    reinterpret_cast<Handler>(g_Input_1422D0710.methods[0x140 / sizeof(void*)])(&g_Input_1422D0710);
}

// @decomp va=0x1406face0 symbol=CameraDistanceDown status=cleaned name=CameraDistanceDown subsys=client_entities
extern "C" DECOMP_NOINLINE void CameraDistanceDown()
{
    using Handler = void (*)(Input*);
    reinterpret_cast<Handler>(g_Input_1422D0710.methods[0x148 / sizeof(void*)])(&g_Input_1422D0710);
}

// @decomp va=0x1406fad00 symbol=CameraDistanceUp status=cleaned name=CameraDistanceUp subsys=client_entities
extern "C" DECOMP_NOINLINE void CameraDistanceUp()
{
    using Handler = void (*)(Input*);
    reinterpret_cast<Handler>(g_Input_1422D0710.methods[0x150 / sizeof(void*)])(&g_Input_1422D0710);
}

// @decomp va=0x140622d40 symbol=ToggleEntityBoundingBox status=cleaned name=ToggleEntityBoundingBox subsys=client_entities
extern "C" DECOMP_NOINLINE void ToggleEntityBoundingBox(const Command& args)
{
    ToggleEntityBounds_140622C70(1, args);
}

// @decomp va=0x140622d50 symbol=ToggleEntityAbsBox status=cleaned name=ToggleEntityAbsBox subsys=client_entities
extern "C" DECOMP_NOINLINE void ToggleEntityAbsBox(const Command& args)
{
    ToggleEntityBounds_140622C70(2, args);
}

// @decomp va=0x140622d60 symbol=ToggleEntityRenderBox status=cleaned name=ToggleEntityRenderBox subsys=client_entities
extern "C" DECOMP_NOINLINE void ToggleEntityRenderBox(const Command& args)
{
    ToggleEntityBounds_140622C70(4, args);
}

// @decomp va=0x140701c00 symbol=AbilityDown status=cleaned name=AbilityDown subsys=client_entities
extern "C" DECOMP_NOINLINE void AbilityDown(const Command& args)
{
    HandleAbility_140701B60(args, 0, 0, args.source);
}

// @decomp va=0x140701c10 symbol=AbilityUp status=cleaned name=AbilityUp subsys=client_entities
extern "C" DECOMP_NOINLINE void AbilityUp(const Command& args)
{
    HandleAbility_140701B60(args, 1, 0, args.source);
}

// @decomp va=0x140701c20 symbol=AbilityHeldDown status=cleaned name=AbilityHeldDown subsys=client_entities
extern "C" DECOMP_NOINLINE void AbilityHeldDown(const Command& args)
{
    HandleAbility_140701B60(args, 0, 1, args.source);
}

// @decomp va=0x140701c30 symbol=AbilityHeldUp status=cleaned name=AbilityHeldUp subsys=client_entities
extern "C" DECOMP_NOINLINE void AbilityHeldUp(const Command& args)
{
    HandleAbility_140701B60(args, 1, 1, args.source);
}

namespace
{
struct Button
{
    int down[2];
    int state;
};

extern "C" Button g_Attack_14D4150A8;
extern "C" int g_Impulse_14D415074;
extern "C" void KeyUpCb_1407A1770(const char*);
}

// @decomp va=0x140700cf0 symbol=IN_AttackUp status=cleaned name=IN_AttackUp subsys=client_entities
extern "C" DECOMP_NOINLINE void IN_AttackUp(const Command* args)
{
    const char* cmd = "";
    if (args->argc > 0)
        cmd = args->argv[0];
    s32 k = args->source;
    if (k == -1)
    {
        g_Attack_14D4150A8.state = 4;
        g_Attack_14D4150A8.down[0] = 0;
        g_Attack_14D4150A8.down[1] = 0;
        return;
    }

    s32 d0 = g_Attack_14D4150A8.down[0];
    if (d0 == k)
    {
        g_Attack_14D4150A8.down[0] = 0;
        if (g_Attack_14D4150A8.down[1] != 0)
            return;
    }
    else if (g_Attack_14D4150A8.down[1] == k)
    {
        g_Attack_14D4150A8.down[1] = 0;
        if (d0 != 0)
            return;
    }
    else
    {
        KeyUpCb_1407A1770(cmd);
        return;
    }

    if (!(g_Attack_14D4150A8.state & 1))
        return;
    g_Attack_14D4150A8.state &= ~1;
    g_Attack_14D4150A8.state |= 4;
}

// @decomp va=0x140700d70 symbol=IN_Impulse status=cleaned name=IN_Impulse subsys=client_entities
extern "C" void IN_Impulse(const Command& args)
{
    g_Impulse_14D415074 = args.source;
}

namespace
{
struct MapAnchor
{
    float x, y;
};
extern "C" void*** g_ClientMode_14D415040;
}

// @decomp va=0x1406fcec0 symbol=CInput_CAM_Command status=cleaned name=CInput::CAM_Command subsys=client_entities
extern "C" DECOMP_NOINLINE byte CInput_CAM_Command(Input* input)
{
    return input->cameraCommand;
}

// @decomp va=0x1406fced0 symbol=InitializeJoystick_1406FCED0 status=cleaned name=InitializeJoystick subsys=client_entities
extern "C" DECOMP_NOINLINE void InitializeJoystick_1406FCED0()
{
    using CommandFn = void (*)(void*, const char*);
    reinterpret_cast<CommandFn>((*g_ClientMode_14D415040)[0xb8 / sizeof(void*)])(g_ClientMode_14D415040, "joystick_initialize\n");
}

// @decomp va=0x140701920 symbol=CInput_GetBigMapZoomAnchor status=cleaned name=CInput::GetBigMapZoomAnchor subsys=client_entities
extern "C" DECOMP_NOINLINE MapAnchor* CInput_GetBigMapZoomAnchor(Input* input, MapAnchor* out)
{
    out->x = input->anchorX;
    out->y = input->anchorY;
    return out;
}

// @decomp va=0x140701940 symbol=IssueInputCommand_140701940 status=cleaned name=IssueInputCommand subsys=client_entities
extern "C" DECOMP_NOINLINE void IssueInputCommand_140701940()
{
    using Handler = void (*)(Input*, int);
    reinterpret_cast<Handler>(g_Input_1422D0710.methods[0x230 / sizeof(void*)])(&g_Input_1422D0710, 0x22d);
}
