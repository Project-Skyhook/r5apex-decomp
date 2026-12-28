#include "tier0/platform.h"
#include <string.h>
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client 0-call helpers, entity filters, and handle checks
// ---------------------------------------------------------------------------

struct G0_EntInfo { u8* m_pEntity; int m_SerialNumber; int m_pad0c; u8 pad[0x10]; };
extern G0_EntInfo g_G0EntList[];

struct G0_VObj { void** vtbl; };
struct G0_ConVar { void** vtbl; u8 pad[0x64]; int m_nValue; };

extern G0_ConVar* g_pG0CVar_912;
extern u32        g_nG0Cnt_912;
extern u8*        g_pG0Arr_912;
extern u32*       g_pG0Ticks_912;

extern G0_VObj*   g_pG0Engine_789;
extern const char g_szG0Empty[];
extern const char g_szG0Key_789[];
extern G0_VObj*   g_pG0CVar_82D;
extern G0_VObj*   g_pG0Net_8DE;
extern const char g_szG0Cmd_8DE[];
extern u64        g_qG0Flag_8DE;
extern G0_VObj*   g_pG0Con_789A;
extern G0_VObj*   g_pG0Con_789B;
extern const char g_szG0Cmd_789A[];
extern const char g_szG0Cmd_789B[];
extern u32        g_nG0Off_805A, g_nG0Off_805B, g_nG0Off_805C, g_nG0Off_805D;
extern u32        g_nG0Off_868A, g_nG0Off_868B;
extern char       g_szG0Indent_8D5[0x80];
extern u8*        g_pG0Models_7BE;
extern G0_VObj*   g_pG0Sys_801;

extern "C" void G0_Call_770D70(void);





struct G0_Node903 { u16 left; u16 right; u16 parent; u16 tag; };

// @decomp va=0x1408de110 symbol=G0_8DE110 status=cleaned name=sub_1408de110 subsys=client_entities
extern "C" DECOMP_NOINLINE void G0_8DE110(void)
{
    if (!g_qG0Flag_8DE)
        return;
    typedef void (__fastcall* Fn)(void*, const char*, u8);
    (*(Fn*)(g_pG0Net_8DE->vtbl + 0xb0 / 8))(g_pG0Net_8DE, g_szG0Cmd_8DE, 1);
    G0_Call_770D70();
}


// @decomp va=0x14082d7b0 symbol=G0_82D7B0 status=cleaned name=sub_14082d7b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void G0_82D7B0(int a, int b, int c, int d, int e)
{
    typedef void (__fastcall* Fn)(void*, int, int, int, int, int);
    (*(Fn*)(g_pG0CVar_82D->vtbl + 0x4b0 / 8))(g_pG0CVar_82D, a, b, c, d, e);
}





// @decomp va=0x140908bb0 symbol=G0_908BB0 status=cleaned name=sub_140908bb0 subsys=client_entities
extern "C" DECOMP_NOINLINE int G0_908BB0(const u8* a, const u8* b)
{
    int pa = *(const int*)(a + 0x70);
    int pb = *(const int*)(b + 0x70);
    if (pa < pb) return -1;
    if (pa > pb) return 1;
    u16 sa = *(const u16*)(a + 0x78);
    u16 sb = *(const u16*)(b + 0x78);
    if (sa < sb) return -1;
    return (sa > sb) ? 1 : 0;
}


// @decomp va=0x1407894a0 symbol=G0_7894A0 status=cleaned name=sub_1407894a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void G0_7894A0(int val)
{
    G0_ConVar* cv = (G0_ConVar*)g_pG0Con_789A;
    if (val == cv->m_nValue)
        return;
    typedef void (__fastcall* FnSet)(void*, int);
    (*(FnSet*)(cv->vtbl + 0x80 / 8))(cv, val);
    typedef void (__fastcall* FnCmd)(void*, const char*);
    (*(FnCmd*)(g_pG0Engine_789->vtbl + 0xb8 / 8))(g_pG0Engine_789, g_szG0Cmd_789A);
}

// @decomp va=0x1407894e0 symbol=G0_7894E0 status=cleaned name=sub_1407894e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void G0_7894E0(int val)
{
    G0_ConVar* cv = (G0_ConVar*)g_pG0Con_789B;
    if (val == cv->m_nValue)
        return;
    typedef void (__fastcall* FnSet)(void*, int);
    (*(FnSet*)(cv->vtbl + 0x80 / 8))(cv, val);
    typedef void (__fastcall* FnCmd)(void*, const char*);
    (*(FnCmd*)(g_pG0Engine_789->vtbl + 0xb8 / 8))(g_pG0Engine_789, g_szG0Cmd_789B);
}





extern G0_Node903* g_pG0Nodes_903A;
extern u16         g_nG0Root_903A;
extern "C" G0_Node903* G0_GetNode_9015C0(void* unused, u16 idx);



