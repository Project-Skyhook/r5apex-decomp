// @decomp-flags /fp:precise
#include "mathlib/vector.h"

extern "C" QAngle g_DefaultVec_167215060;
extern "C" void MatToAngles_14042AAA0(void*, QAngle*);
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void PlayerGetMatB_141012CF0(void*, void*, void*);
extern "C" void Cli_GetAimBasis_140A4FEA0(void*, void*, void*);

struct ServerWeapon
{
    QAngle AimAngles(void*);
};

// @decomp va=0x141012f60 size=163 symbol=?AimAngles@ServerWeapon@@QEAA?AUQAngle@@PEAX@Z status=cleaned name=sub_141012f60 subsys=weapons_and_combat
QAngle ServerWeapon::AimAngles(void* player)
{
    if (player && reinterpret_cast<bool (*)(void*)>((*reinterpret_cast<void***>(player))[0x2e8 / 8])(player))
    {
        uint8_t mat[48];
        QAngle ang;
        PlayerGetMatB_141012CF0(this, player, mat);
        MatToAngles_14042AAA0(mat, &ang);
        QAngle val;
        val.x = ang.x;
        val.y = ang.y;
        val.z = ang.z;
        return val;
    }
    else
    {
        DevWarning_8ddb70("No player given");
        return g_DefaultVec_167215060;
    }
}

struct ClientWeapon
{
    QAngle AimAngles(void*);
};

// @decomp va=0x140a500f0 size=152 status=cleaned symbol=?AimAngles@ClientWeapon@@QEAA?AUQAngle@@PEAX@Z
QAngle ClientWeapon::AimAngles(void* source)
{
    using GetPlayer = u8* (*)(void*);
    u8* player;
    if (source && (player = reinterpret_cast<GetPlayer>((*reinterpret_cast<void***>(source))[0x550 / 8])(source)) != nullptr)
    {
        u8 mat[0x30];
        Cli_GetAimBasis_140A4FEA0(this, player, mat);
        QAngle ang;
        MatToAngles_14042AAA0(mat, &ang);
        QAngle val;
        val.x = ang.x;
        val.y = ang.y;
        val.z = ang.z;
        return val;
    }
    else
    {
        DevWarning_8ddb70("No player given");
        return g_DefaultVec_167215060;
    }
}
