#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine HUD panel geometry, positioning, and key-value helpers
// ---------------------------------------------------------------------------

struct HudMsgBase
{
    void* m_pVtbl;
    u8 pad_08[0x20];
};

struct HudRectOut
{
    u64 m_uLow;
    u32 m_nPad;
    u32 m_nHigh;
};

struct HudMat3x4
{
    float m[3][4];
};

class IHudPanelRef
{
public:
    virtual void* GetVPanel() = 0; // +0x00
};

class IHudVGuiMgr
{
public:
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void SetPos(void* vpanel, int x, int y) = 0;             // +0x10
    virtual void GetPos(void* vpanel, int* x, int* y) = 0;           // +0x18
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void GetSize(void* vpanel, int* w, int* h) = 0;          // +0x60
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void GetClipRectA(void* vpanel, int* a, int* b) = 0;     // +0x98
    virtual void GetClipRectB(void* vpanel, int* a, int* b) = 0;     // +0xa0
};

class IHudSchemeMgr
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual int QueryValue(int a, int b) = 0;                        // +0x80
};

class IHudKV
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual int GetInt(const char* name, bool bDef) = 0;             // +0x18
};

class IHudFontSys
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfA0() = 0; virtual void vfA8() = 0; virtual void vfB0() = 0; virtual void vfB8() = 0;
    virtual void vfC0() = 0; virtual void vfC8() = 0; virtual void vfD0() = 0; virtual void vfD8() = 0;
    virtual void vfE0() = 0; virtual void vfE8() = 0; virtual void vfF0() = 0; virtual void vfF8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1A0() = 0; virtual void vf1A8() = 0; virtual void vf1B0() = 0; virtual void vf1B8() = 0;
    virtual void vf1C0() = 0; virtual void vf1C8() = 0; virtual void vf1D0() = 0; virtual void vf1D8() = 0;
    virtual void vf1E0() = 0; virtual void vf1E8() = 0; virtual void vf1F0() = 0; virtual void vf1F8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2A0() = 0; virtual void vf2A8() = 0; virtual void vf2B0() = 0; virtual void vf2B8() = 0;
    virtual int LookupId(int id) = 0;                                // +0x2c0
};

struct HudVGuiMsgTarget
{
    u8 pad_000[0x2e8];
    u16 m_nMsgMoveX; // +0x2e8
    u16 m_nMsgMoveY; // +0x2ea
};

struct HudSubCtx
{
    u8 pad_000[0xfa20];
    void* m_pRectMgr; // +0xfa20
};

extern "C"
{
    extern IHudVGuiMgr* g_pHudVGui;
    extern IHudSchemeMgr* g_pHudScheme;
    extern IHudFontSys* g_pHudFontSys;
    extern void* g_HudMsgVtbl;

    HudVGuiMsgTarget* HudGetMsgTarget();
    void HudDispatchMsg(HudVGuiMsgTarget* pTarget, IHudPanelRef* pPanel, u16 nMsg, u16 nFlags);
    void HudCleanupMsgField(void* pField);
    void HudInitRectMgr(void* pMgr, HudRectOut* pOut, bool bFlag);
    void HudSetRectSize(void* pMgr, HudRectOut* pOut, int w, int h);
    void HudMoveWithFloat(void* pThis, int x, int y, float f, int mode);
    void HudTransformScale(int* pA, int* pB, int c, int d, int e, int f);
    void HudAngleMatrix(const float* angles, HudMat3x4* out);
}

struct HudElemArray4
{
    struct Elem
    {
        void* vtbl;
        u8 field[0x18];
        int count;
        u32 pad;

        ~Elem()
        {
            vtbl = g_HudMsgVtbl;
            count = 0;
            HudCleanupMsgField(field);
            HudCleanupMsgField(field);
        }
    };
    Elem items[4];
};

struct HudPanelWrap
{
    u8 pad_00[0x28];
    IHudPanelRef* m_pPanel; // +0x28
    u8 pad_30[0x08];
    HudSubCtx* m_pCtx;      // +0x38
};

extern "C" {
class CHudSchemeOwner
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfA0() = 0; virtual void vfA8() = 0; virtual void vfB0() = 0; virtual void vfB8() = 0;
    virtual void vfC0() = 0; virtual void vfC8() = 0;
    virtual int GetSchemeId() = 0; // +0xd0

    u8 pad_008[0x294];
    int m_nValB; // +0x29c
    u8 pad_2a0[0x04];
    int m_nValA; // +0x2a4
    u8 pad_2a8[0x30];
    int m_nArgB; // +0x2d8
    int m_nArgA; // +0x2dc
};

class CHudKVPanel
{
public:
    virtual void vf00() = 0;
    virtual void SetFontId(int id) = 0; // placeholder
};

struct HudKVTarget
{
    void** vtbl;
    u8 pad_008[0x490];
    int m_nA; // +0x498
    int m_nB; // +0x49c
    int m_nC; // +0x4a0
};

// @decomp va=0x140946950 symbol=HudKVTarget_ApplySettings status=cleaned name=HudKVTarget_ApplySettings subsys=hud_and_rui
void HudKVTarget_ApplySettings(HudKVTarget* pThis, IHudKV* pKV, const char* keyA, const char* keyB)
{
    int a = pKV->GetInt(keyA, true);
    auto* pSys = g_pHudFontSys;
    pThis->m_nA = a;
    pThis->m_nC = pSys->LookupId(a);
    reinterpret_cast<void (*)(HudKVTarget*, int)>(pThis->vtbl[0x7f0 / 8])(pThis, pThis->m_nA);
    pThis->m_nB = pKV->GetInt(keyB, true);
}

struct HudMatOwner
{
    u8 pad_0000[0x1388];
    HudMat3x4 m_Mat; // +0x1388
};

} // extern "C"
