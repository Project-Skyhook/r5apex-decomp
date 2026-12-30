#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client input kbutton_t ConCommand handlers (KeyDown / KeyUp)
// ---------------------------------------------------------------------------

struct CCommand_KB
{
    s32 m_nKeyCode;       // +0x00
    s32 m_nArgc;          // +0x04
    u8 pad_08[0x408];
    const char* m_pArgv0; // +0x410
};

struct kbutton_t
{
    s32 down[2];          // +0x00, +0x04
    s32 state;            // +0x08
    u8 pressed;           // +0x0c
};

class IViewportScore_KB
{
public:
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void ShowPanel(const char* pName, bool bState) = 0; // +0x10
};

extern "C" {
extern kbutton_t g_kbutton_14D415048;
extern kbutton_t g_kbutton_14D415060;
extern kbutton_t g_kbutton_14D415078;
extern kbutton_t g_kbutton_14D4150A8;
extern kbutton_t g_kbutton_14D4150B8;
extern kbutton_t g_kbutton_14D4150C8;
extern kbutton_t g_kbutton_14D4150D8;
extern kbutton_t g_kbutton_14D4150F0;
extern kbutton_t g_kbutton_14D415110;
extern kbutton_t g_kbutton_14D415120;
extern kbutton_t g_kbutton_14D415140;
extern kbutton_t g_kbutton_14D415198;
extern kbutton_t g_kbutton_14D4151A8;
extern kbutton_t g_kbutton_14D4151C0;
extern kbutton_t g_kbutton_14D4151D0;
extern kbutton_t g_kbutton_1681A0F00;
extern kbutton_t g_kbutton_1681A0F10;
extern kbutton_t g_kbutton_1681A0F20;
extern kbutton_t g_kbutton_1681A0F90;
extern kbutton_t g_kbutton_1681A0FA0;
extern kbutton_t g_kbutton_1681A0FB0;
extern kbutton_t g_kbutton_1681A0FC0;
extern kbutton_t g_kbutton_1681A0FD0;
extern kbutton_t g_kbutton_1681A0FE0;
extern kbutton_t g_kbutton_1681A0FF0;
extern kbutton_t g_kbutton_1681A1000;
extern kbutton_t g_kbutton_1681A1010;
extern kbutton_t g_kbutton_1681A1020;
extern kbutton_t g_kbutton_1681A11E0;
extern kbutton_t g_kbutton_1681A11F0;
extern kbutton_t g_kbutton_1681A1200;
extern kbutton_t g_kbutton_1681A1210;
extern kbutton_t g_kbutton_1681A1220;
extern kbutton_t g_kbutton_1681A1230;
extern kbutton_t g_kbutton_1681A1248;
extern kbutton_t g_kbutton_1681A1258;
extern kbutton_t g_kbutton_1681A1270;
extern kbutton_t g_kbutton_1681A1280;
extern kbutton_t g_kbutton_168590A90;
extern kbutton_t g_kbutton_168590AA0;
extern kbutton_t g_kbutton_168590AB0;
extern kbutton_t g_kbutton_168590AC0;
extern kbutton_t g_kbutton_168590AD8;
extern kbutton_t g_kbutton_168590AE8;
extern kbutton_t g_kbutton_168590AF8;
extern kbutton_t g_kbutton_168590B08;
extern kbutton_t g_kbutton_168590B20;
extern IViewportScore_KB* g_pViewportScore_1693EF480;
bool IN_CheckKeyOverride_1407A1770(const char* pCmdName);
void IN_PostKeyDown_1407008D0();
}

static const char s_szEmptyCmd_KB[] = "";

static FORCEINLINE void IN_KeyDown(kbutton_t& button, const CCommand_KB* args)
{
    const char* cmd = s_szEmptyCmd_KB;
    if (args->m_nArgc > 0)
        cmd = args->m_pArgv0;
    s32 k = args->m_nKeyCode;
    if (IN_CheckKeyOverride_1407A1770(cmd))
        return;

    s32 d0 = button.down[0];
    if (k == d0)
        return;
    s32 d1 = button.down[1];
    if (k == d1)
        return;

    if (!d0)
        button.down[0] = k;
    else if (!d1)
        button.down[1] = k;
    else
        return;

    if (button.state & 1)
        return;
    button.pressed = 1;
    button.state |= 3;
}

static FORCEINLINE void IN_KeyUp(kbutton_t& button, const CCommand_KB* args)
{
    const char* cmd = s_szEmptyCmd_KB;
    if (args->m_nArgc > 0)
        cmd = args->m_pArgv0;
    s32 k = args->m_nKeyCode;
    if (k == -1)
    {
        button.state = 4;
        button.down[0] = 0;
        button.down[1] = 0;
        return;
    }

    s32 d0 = button.down[0];
    if (d0 == k)
    {
        button.down[0] = 0;
        if (button.down[1] != 0)
            return;
    }
    else if (button.down[1] == k)
    {
        button.down[1] = 0;
        if (d0 != 0)
            return;
    }
    else
    {
        IN_CheckKeyOverride_1407A1770(cmd);
        return;
    }

    if (!(button.state & 1))
        return;
    button.state &= ~1;
    button.state |= 4;
}

static FORCEINLINE void IN_KeyDownPost(kbutton_t& button, const CCommand_KB* args)
{
    const char* cmd = s_szEmptyCmd_KB;
    if (args->m_nArgc > 0)
        cmd = args->m_pArgv0;
    s32 k = args->m_nKeyCode;
    if (!IN_CheckKeyOverride_1407A1770(cmd))
    {
        s32 d0 = button.down[0];
        if (k != d0)
        {
            s32 d1 = button.down[1];
            if (k != d1)
            {
                if (!d0)
                    button.down[0] = k;
                else if (!d1)
                    button.down[1] = k;
                else
                    goto done;

                if (!(button.state & 1))
                {
                    button.pressed = 1;
                    button.state |= 3;
                }
            }
        }
    }
done:
    IN_PostKeyDown_1407008D0();
}

extern "C" {

// @decomp va=0x1406fc5f0 symbol=IN_KeyDown_6fc5f0 status=cleaned name=sub_1406fc5f0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fc5f0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_168590B20, args);
}

// @decomp va=0x1406fc670 symbol=IN_KeyUp_6fc670 status=cleaned name=sub_1406fc670 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fc670(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_168590B20, args);
}

// @decomp va=0x1406fc6f0 symbol=IN_KeyDown_6fc6f0 status=cleaned name=sub_1406fc6f0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fc6f0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A11E0, args);
}

// @decomp va=0x1406fc770 symbol=IN_KeyUp_6fc770 status=cleaned name=sub_1406fc770 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fc770(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A11E0, args);
}

// @decomp va=0x1406fc7f0 symbol=IN_KeyDown_6fc7f0 status=cleaned name=sub_1406fc7f0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fc7f0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A1270, args);
}

// @decomp va=0x1406fc870 symbol=IN_KeyUp_6fc870 status=cleaned name=sub_1406fc870 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fc870(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A1270, args);
}

// @decomp va=0x1406fc8f0 symbol=IN_KeyDown_6fc8f0 status=cleaned name=sub_1406fc8f0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fc8f0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A1210, args);
}

// @decomp va=0x1406fc970 symbol=IN_KeyUp_6fc970 status=cleaned name=sub_1406fc970 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fc970(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A1210, args);
}

// @decomp va=0x1406fc9f0 symbol=IN_KeyDown_6fc9f0 status=cleaned name=sub_1406fc9f0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fc9f0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_168590A90, args);
}

// @decomp va=0x1406fca70 symbol=IN_KeyUp_6fca70 status=cleaned name=sub_1406fca70 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fca70(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_168590A90, args);
}

// @decomp va=0x1406fcaf0 symbol=IN_KeyDown_6fcaf0 status=cleaned name=sub_1406fcaf0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fcaf0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A1230, args);
}

// @decomp va=0x1406fcb70 symbol=IN_KeyUp_6fcb70 status=cleaned name=sub_1406fcb70 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fcb70(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A1230, args);
}

// @decomp va=0x1406fe5d0 symbol=IN_KeyDown_6fe5d0 status=cleaned name=sub_1406fe5d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fe5d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D415060, args);
}

// @decomp va=0x1406fe650 symbol=IN_KeyUp_6fe650 status=cleaned name=sub_1406fe650 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fe650(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D415060, args);
}

// @decomp va=0x1406fe6d0 symbol=IN_KeyDown_6fe6d0 status=cleaned name=sub_1406fe6d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fe6d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A0F00, args);
}

// @decomp va=0x1406fe750 symbol=IN_KeyUp_6fe750 status=cleaned name=sub_1406fe750 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fe750(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A0F00, args);
}

// @decomp va=0x1406fe7d0 symbol=IN_KeyDown_6fe7d0 status=cleaned name=sub_1406fe7d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fe7d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_168590AF8, args);
}

// @decomp va=0x1406fe850 symbol=IN_KeyUp_6fe850 status=cleaned name=sub_1406fe850 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fe850(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_168590AF8, args);
}

// @decomp va=0x1406fe8d0 symbol=IN_KeyDown_6fe8d0 status=cleaned name=sub_1406fe8d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fe8d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_168590AD8, args);
}

// @decomp va=0x1406fe950 symbol=IN_KeyUp_6fe950 status=cleaned name=sub_1406fe950 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fe950(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_168590AD8, args);
}

// @decomp va=0x1406fe9d0 symbol=IN_KeyDown_6fe9d0 status=cleaned name=sub_1406fe9d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fe9d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A1280, args);
}

// @decomp va=0x1406fea50 symbol=IN_KeyUp_6fea50 status=cleaned name=sub_1406fea50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fea50(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A1280, args);
}

// @decomp va=0x1406fead0 symbol=IN_KeyDown_6fead0 status=cleaned name=sub_1406fead0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fead0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A1258, args);
}

// @decomp va=0x1406feb50 symbol=IN_KeyUp_6feb50 status=cleaned name=sub_1406feb50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6feb50(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A1258, args);
}

// @decomp va=0x1406febd0 symbol=IN_KeyDown_6febd0 status=cleaned name=sub_1406febd0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6febd0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A1220, args);
}

// @decomp va=0x1406fec50 symbol=IN_KeyUp_6fec50 status=cleaned name=sub_1406fec50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fec50(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A1220, args);
}

// @decomp va=0x1406fecd0 symbol=IN_KeyDown_6fecd0 status=cleaned name=sub_1406fecd0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fecd0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D4151A8, args);
}

// @decomp va=0x1406fed50 symbol=IN_KeyUp_6fed50 status=cleaned name=sub_1406fed50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fed50(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D4151A8, args);
}

// @decomp va=0x1406fedd0 symbol=IN_KeyDown_6fedd0 status=cleaned name=sub_1406fedd0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fedd0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D4151D0, args);
}

// @decomp va=0x1406fee50 symbol=IN_KeyUp_6fee50 status=cleaned name=sub_1406fee50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fee50(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D4151D0, args);
}

// @decomp va=0x1406feed0 symbol=IN_KeyDown_6feed0 status=cleaned name=sub_1406feed0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6feed0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A0F10, args);
}

// @decomp va=0x1406fef50 symbol=IN_KeyUp_6fef50 status=cleaned name=sub_1406fef50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fef50(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A0F10, args);
}

// @decomp va=0x1406fefd0 symbol=IN_KeyDown_6fefd0 status=cleaned name=sub_1406fefd0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fefd0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A1200, args);
}

// @decomp va=0x1406ff050 symbol=IN_KeyUp_6ff050 status=cleaned name=sub_1406ff050 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ff050(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A1200, args);
}

// @decomp va=0x1406ff0d0 symbol=IN_KeyDown_6ff0d0 status=cleaned name=sub_1406ff0d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ff0d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D415198, args);
}

// @decomp va=0x1406ff150 symbol=IN_KeyUp_6ff150 status=cleaned name=sub_1406ff150 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ff150(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D415198, args);
}

// @decomp va=0x1406ff1d0 symbol=IN_KeyDown_6ff1d0 status=cleaned name=sub_1406ff1d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ff1d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D4151C0, args);
}

// @decomp va=0x1406ff250 symbol=IN_KeyUp_6ff250 status=cleaned name=sub_1406ff250 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ff250(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D4151C0, args);
}

// @decomp va=0x1406ff2d0 symbol=IN_KeyDown_6ff2d0 status=cleaned name=sub_1406ff2d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ff2d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D4150D8, args);
}

// @decomp va=0x1406ff350 symbol=IN_KeyUp_6ff350 status=cleaned name=sub_1406ff350 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ff350(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D4150D8, args);
}

// @decomp va=0x1406ff3d0 symbol=IN_KeyDown_6ff3d0 status=cleaned name=sub_1406ff3d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ff3d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D415048, args);
}

// @decomp va=0x1406ff450 symbol=IN_KeyUp_6ff450 status=cleaned name=sub_1406ff450 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ff450(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D415048, args);
}

// @decomp va=0x1406ff4d0 symbol=IN_KeyDown_6ff4d0 status=cleaned name=sub_1406ff4d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ff4d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D415120, args);
}

// @decomp va=0x1406ff550 symbol=IN_KeyUp_6ff550 status=cleaned name=sub_1406ff550 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ff550(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D415120, args);
}

// @decomp va=0x1406ff5d0 symbol=IN_KeyDown_6ff5d0 status=cleaned name=sub_1406ff5d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ff5d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_168590AB0, args);
}

// @decomp va=0x1406ff650 symbol=IN_KeyUp_6ff650 status=cleaned name=sub_1406ff650 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ff650(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_168590AB0, args);
}

// @decomp va=0x1406ff6d0 symbol=IN_KeyDown_6ff6d0 status=cleaned name=sub_1406ff6d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ff6d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A0F20, args);
}

// @decomp va=0x1406ff750 symbol=IN_KeyUp_6ff750 status=cleaned name=sub_1406ff750 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ff750(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A0F20, args);
}

// @decomp va=0x1406ff7d0 symbol=IN_KeyDown_6ff7d0 status=cleaned name=sub_1406ff7d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ff7d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A1000, args);
}

// @decomp va=0x1406ff850 symbol=IN_KeyUp_6ff850 status=cleaned name=sub_1406ff850 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ff850(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A1000, args);
}

// @decomp va=0x1406ff8d0 symbol=IN_KeyDown_6ff8d0 status=cleaned name=sub_1406ff8d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ff8d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A0F90, args);
}

// @decomp va=0x1406ff950 symbol=IN_KeyUp_6ff950 status=cleaned name=sub_1406ff950 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ff950(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A0F90, args);
}

// @decomp va=0x1406ff9d0 symbol=IN_KeyDown_6ff9d0 status=cleaned name=sub_1406ff9d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ff9d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_168590AC0, args);
}

// @decomp va=0x1406ffa50 symbol=IN_KeyUp_6ffa50 status=cleaned name=sub_1406ffa50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ffa50(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_168590AC0, args);
}

// @decomp va=0x1406ffad0 symbol=IN_KeyDown_6ffad0 status=cleaned name=sub_1406ffad0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ffad0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A0FC0, args);
}

// @decomp va=0x1406ffb50 symbol=IN_KeyUp_6ffb50 status=cleaned name=sub_1406ffb50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ffb50(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A0FC0, args);
}

// @decomp va=0x1406ffbd0 symbol=IN_KeyDown_6ffbd0 status=cleaned name=sub_1406ffbd0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ffbd0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D4150C8, args);
}

// @decomp va=0x1406ffc50 symbol=IN_KeyUp_6ffc50 status=cleaned name=sub_1406ffc50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ffc50(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D4150C8, args);
}

// @decomp va=0x1406ffcd0 symbol=IN_KeyDown_6ffcd0 status=cleaned name=sub_1406ffcd0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ffcd0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A0FE0, args);
}

// @decomp va=0x1406ffd50 symbol=IN_KeyUp_6ffd50 status=cleaned name=sub_1406ffd50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ffd50(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A0FE0, args);
}

// @decomp va=0x1406ffdd0 symbol=IN_KeyDown_6ffdd0 status=cleaned name=sub_1406ffdd0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6ffdd0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_168590AA0, args);
}

// @decomp va=0x1406ffe50 symbol=IN_KeyUp_6ffe50 status=cleaned name=sub_1406ffe50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ffe50(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_168590AA0, args);
}

// @decomp va=0x1406ffed0 symbol=IN_KeyUp_6ffed0 status=cleaned name=sub_1406ffed0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6ffed0(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_168590AE8, args);
}

// @decomp va=0x1406fff50 symbol=IN_KeyDown_6fff50 status=cleaned name=sub_1406fff50 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_6fff50(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_168590AE8, args);
}

// @decomp va=0x1406fffd0 symbol=IN_KeyUp_6fffd0 status=cleaned name=sub_1406fffd0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_6fffd0(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A1248, args);
}

// @decomp va=0x140700050 symbol=IN_KeyDown_700050 status=cleaned name=sub_140700050 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_700050(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A1248, args);
}

// @decomp va=0x1407000d0 symbol=IN_KeyUp_7000d0 status=cleaned name=sub_1407000d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_7000d0(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A1010, args);
}

// @decomp va=0x140700150 symbol=IN_KeyDown_700150 status=cleaned name=sub_140700150 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_700150(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A1010, args);
}

// @decomp va=0x140700250 symbol=IN_KeyDown_700250 status=cleaned name=sub_140700250 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_700250(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A0FF0, args);
}

// @decomp va=0x1407002d0 symbol=IN_KeyUp_7002d0 status=cleaned name=sub_1407002d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_7002d0(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A0FB0, args);
}

// @decomp va=0x140700350 symbol=IN_KeyDown_700350 status=cleaned name=sub_140700350 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_700350(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A0FB0, args);
}

// @decomp va=0x1407003d0 symbol=IN_KeyDown_7003d0 status=cleaned name=sub_1407003d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_7003d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D415140, args);
}

// @decomp va=0x140700450 symbol=IN_KeyUp_700450 status=cleaned name=sub_140700450 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_700450(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D415140, args);
}

// @decomp va=0x1407004d0 symbol=IN_KeyDown_7004d0 status=cleaned name=sub_1407004d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_7004d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D4150F0, args);
}

// @decomp va=0x140700550 symbol=IN_KeyUp_700550 status=cleaned name=sub_140700550 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_700550(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D4150F0, args);
}

// @decomp va=0x1407005d0 symbol=IN_KeyDown_7005d0 status=cleaned name=sub_1407005d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_7005d0(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D415078, args);
}

// @decomp va=0x140700650 symbol=IN_KeyUp_700650 status=cleaned name=sub_140700650 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_700650(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D415078, args);
}

// @decomp va=0x1407006d0 symbol=IN_KeyUp_7006d0 status=cleaned name=sub_1407006d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_7006d0(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A0FD0, args);
}

// @decomp va=0x140700750 symbol=IN_KeyDown_700750 status=cleaned name=sub_140700750 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_700750(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A0FD0, args);
}

// @decomp va=0x1407007d0 symbol=IN_KeyUp_7007d0 status=cleaned name=sub_1407007d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_7007d0(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_168590B08, args);
}

// @decomp va=0x140700850 symbol=IN_KeyDown_700850 status=cleaned name=sub_140700850 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_700850(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_168590B08, args);
}

// @decomp va=0x140700a70 symbol=IN_KeyDownPost_700a70 status=cleaned name=sub_140700a70 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDownPost_700a70(const CCommand_KB* args)
{
    IN_KeyDownPost(g_kbutton_1681A0FA0, args);
}

// @decomp va=0x140700af0 symbol=IN_KeyUp_700af0 status=cleaned name=sub_140700af0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_700af0(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A0FA0, args);
}

// @decomp va=0x140700b70 symbol=IN_KeyDownPost_700b70 status=cleaned name=sub_140700b70 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDownPost_700b70(const CCommand_KB* args)
{
    IN_KeyDownPost(g_kbutton_14D4150B8, args);
}

// @decomp va=0x140700bf0 symbol=IN_KeyUp_700bf0 status=cleaned name=sub_140700bf0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_700bf0(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D4150B8, args);
}

// @decomp va=0x140700c70 symbol=IN_KeyDown_700c70 status=cleaned name=sub_140700c70 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_700c70(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D4150A8, args);
}

// @decomp va=0x140700d80 symbol=IN_ScoreDown_700d80 status=cleaned name=sub_140700d80 subsys=client_entities
DECOMP_NOINLINE void IN_ScoreDown_700d80(const CCommand_KB* args)
{
    const char* cmd = s_szEmptyCmd_KB;
    if (args->m_nArgc > 0)
        cmd = args->m_pArgv0;
    s32 k = args->m_nKeyCode;
    if (IN_CheckKeyOverride_1407A1770(cmd))
        return;

    s32 d0 = g_kbutton_1681A1020.down[0];
    if (k == d0)
        return;
    s32 d1 = g_kbutton_1681A1020.down[1];
    if (k == d1)
        return;

    if (!d0)
        g_kbutton_1681A1020.down[0] = k;
    else if (!d1)
        g_kbutton_1681A1020.down[1] = k;
    else
        return;

    if (g_kbutton_1681A1020.state & 1)
        return;
    g_kbutton_1681A1020.state |= 3;
    g_kbutton_1681A1020.pressed = 1;
    if (g_pViewportScore_1693EF480)
        g_pViewportScore_1693EF480->ShowPanel("scores", true);
}

// @decomp va=0x140701960 symbol=IN_KeyDown_701960 status=cleaned name=sub_140701960 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_701960(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_1681A11F0, args);
}

// @decomp va=0x1407019e0 symbol=IN_KeyUp_7019e0 status=cleaned name=sub_1407019e0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_7019e0(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_1681A11F0, args);
}

// @decomp va=0x140701a60 symbol=IN_KeyDown_701a60 status=cleaned name=sub_140701a60 subsys=client_entities
DECOMP_NOINLINE void IN_KeyDown_701a60(const CCommand_KB* args)
{
    IN_KeyDown(g_kbutton_14D415110, args);
}

// @decomp va=0x140701ae0 symbol=IN_KeyUp_701ae0 status=cleaned name=sub_140701ae0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_701ae0(const CCommand_KB* args)
{
    IN_KeyUp(g_kbutton_14D415110, args);
}

}
