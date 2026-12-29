#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// VGUI property setters, layout helpers, and panel draw primitives
// ---------------------------------------------------------------------------

namespace W8VguiJ0
{

struct IVGuiPanel
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual void SetPos(void* vp, int x, int y) = 0;         // +0x10
    virtual void GetPos(void* vp, int& x, int& y) = 0;       // +0x18
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0;
    virtual void SetSize(void* vp, int w, int h) = 0;        // +0x58
    virtual void GetSize(void* vp, int& w, int& h) = 0;      // +0x60
};

struct ISurface
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0;
    virtual void DrawSetColorInt(u32 color) = 0;             // +0x68
    virtual void DrawSetColor(int r, int g, int b, int a) = 0; // +0x70
    virtual void vf078() = 0;
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0; // +0x80
    virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void DrawOutlinedRect(int x0, int y0, int x1, int y1) = 0; // +0x98
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0;
    virtual void vf0b8() = 0; virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0;
    virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0;
    virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0;
    virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0;
    virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0;
    virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0;
    virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual int GetFontTall(u32 font) = 0;                   // +0x2c0
    virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0;
    virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0;
    virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0;
    virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0;
    virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0;
    virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0;
    virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void GetWorkspaceBounds(int& x, int& y, int& w, int& h) = 0; // +0x3a0
};

struct ISchemeManager
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual int GetProportionalScaledValueEx(u32 scheme, int val) = 0; // +0x78
};

struct Color32 { u8 r, g, b, a; };

struct PanelBase
{
    virtual void* GetVPanel() = 0;                           // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0;
    virtual void MoveToFront() = 0;                          // +0x028
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0;
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual u32 GetScheme() = 0;                             // +0x0d0
    virtual bool IsProportional() = 0;                       // +0x0d8
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0;
    virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void SetBgColor(Color32 c) = 0;                  // +0x210
    virtual void SetFgColor(Color32 c) = 0;                  // +0x218
    virtual void vf220() = 0; virtual void vf228() = 0;
    virtual bool IsKeyFocus() = 0;                           // +0x230
    virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void SetBorder(void* border) = 0;                // +0x250
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0;
    virtual void InvalidateLayout() = 0;                     // +0x458
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0;
    virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0;
    virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0;
    virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0;
    virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0;
    virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0;
    virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0;
    virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0;
    virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0;
    virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0;
    virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0;
    virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0;
    virtual void vf5b0() = 0; virtual void vf5b8() = 0; virtual void vf5c0() = 0;
    virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0;
    virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0;
    virtual void vf5f8() = 0; virtual void vf600() = 0; virtual void vf608() = 0;
    virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0;
    virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0;
    virtual void vf658() = 0; virtual void vf660() = 0; virtual void vf668() = 0;
    virtual void vf670() = 0; virtual void vf678() = 0; virtual void vf680() = 0;
    virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0;
    virtual void vf6b8() = 0; virtual void vf6c0() = 0; virtual void vf6c8() = 0;
    virtual void vf6d0() = 0; virtual void vf6d8() = 0; virtual void vf6e0() = 0;
    virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0;
    virtual void vf718() = 0; virtual void vf720() = 0; virtual void vf728() = 0;
    virtual void vf730() = 0; virtual void vf738() = 0; virtual void vf740() = 0;
    virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void OpenMenu(PanelBase* p, int x, int y, bool b) = 0; // +0x778
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0;
    virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0;
    virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0;
    virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0;
    virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0;
    virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0;
    virtual void SetImageAtIndex(int idx, void* pImg, int off) = 0; // +0x828
    virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0;
    virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0;
    virtual void SetImageSlot(int a, void* b) = 0;           // +0x870
    virtual void vf878() = 0; virtual void vf880() = 0;
    virtual int GetNumLines() = 0;                           // +0x888
    virtual void vf890() = 0; virtual void vf898() = 0;
    virtual void DrawBox(int x0, int y0, int x1, int y1, int a, int b) = 0; // +0x8a0
    virtual void vf8a8() = 0; virtual void vf8b0() = 0; virtual void vf8b8() = 0;
    virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0;
    virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0;
    virtual void vf8f0() = 0; virtual void vf8f8() = 0; virtual void vf900() = 0;
    virtual void vf908() = 0; virtual void vf910() = 0; virtual void vf918() = 0;
    virtual void vf920() = 0; virtual void vf928() = 0; virtual void vf930() = 0;
    virtual void vf938() = 0; virtual void vf940() = 0; virtual void vf948() = 0;
    virtual void vf950() = 0; virtual void vf958() = 0; virtual void vf960() = 0;
    virtual void vf968() = 0; virtual void vf970() = 0; virtual void vf978() = 0;
    virtual void vf980() = 0; virtual void vf988() = 0; virtual void vf990() = 0;
    virtual void vf998() = 0; virtual void vf9a0() = 0; virtual void vf9a8() = 0;
    virtual Color32 GetButtonFgColor() = 0;                  // +0x9b0
    virtual Color32 GetButtonBgColor() = 0;                  // +0x9b8
    virtual void vf9c0() = 0; virtual void vf9c8() = 0; virtual void vf9d0() = 0;
    virtual void vf9d8() = 0; virtual void vf9e0() = 0; virtual void vf9e8() = 0;
    virtual void vf9f0() = 0;
    virtual void* GetBorderState(bool bArmed, bool bDepressed, bool bEnabled, bool bFocus) = 0; // +0x9f8

    inline void GetPosV(int& x, int& y);
    inline void SetPosV(int x, int y);
    inline void GetSizeV(int& w, int& h);
    inline void SetSizeV(int w, int h);
};

struct IMatRenderCtx
{
    virtual void vf000() = 0;
    virtual void Release() = 0;                              // +0x08
    virtual void vf010() = 0; virtual void vf018() = 0; virtual void vf020() = 0;
    virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0;
    virtual void vf058() = 0; virtual void vf060() = 0; virtual void vf068() = 0;
    virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0;
    virtual void vf0b8() = 0; virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0;
    virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0;
    virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0;
    virtual void GetViewport(int& x, int& y, int& w, int& h) = 0; // +0x1f8
};

struct IMaterialSystemV
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0;
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0;
    virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual IMatRenderCtx* GetRenderContext() = 0;           // +0x3f0
};

struct PropertyDesc
{
    const char* m_pszName;    // +0x00
    u8          pad_08[0x10];
    const char* m_pszDefault; // +0x18
    u8          pad_20[0x08];
    void* (*GetDataPtr)(PanelBase*); // +0x28
};

struct BorderPanel : PanelBase
{
    u8  pad_008[0x360];
    u32 m_nColor; // +0x368
};

struct RichTextObj : PanelBase
{
    u8  pad_008[0x30c];
    u32 m_hFont;      // +0x314
    u8  pad_318[0x6c];
    int m_nLinePad;   // +0x384
};

struct ButtonStateObj : PanelBase
{
    u8  pad_008[0x318];
    u16 m_flags; // +0x320
};

struct MenuObj : PanelBase
{
    u8 pad_008[0x348];
    u8 m_flags; // +0x350
};

struct MenuBtnObj : PanelBase
{
    u8       pad_008[0x768];
    MenuObj* m_pMenu;   // +0x770
    u8       pad_778[0x0c];
    int      m_nXOff;   // +0x784
    int      m_nYOff;   // +0x788
};

struct ListItemSlot
{
    PanelBase* m_pPanel;
    u8         pad_08[0x70];
};

struct ListImageTable
{
    void** m_pImages;
};

struct ListPanelObj : PanelBase
{
    u8              pad_008[0x280];
    ListItemSlot*   m_pItems;      // +0x288
    u8              pad_290[0x40];
    u8*             m_pColMap;     // +0x2d0
    u8              pad_2d8[0x120];
    ListImageTable* m_pImageTable; // +0x3f8
};

struct TextImageObj
{
    void** vtbl;
    u8     pad_08[0x2c];
    int    m_nFlag34; // +0x34
    u8     m_bFlags38; // +0x38
    void SetText(const wchar_t* text)
    {
        reinterpret_cast<void(*)(void*, const wchar_t*)>(vtbl[0x08 / 8])(this, text);
    }
};

} // namespace W8VguiJ0

using namespace W8VguiJ0;

extern "C"
{
    extern IVGuiPanel* g_pVGuiPanel_w8j0;
    extern ISurface* g_pSurface_w8j0;
    extern ISchemeManager* g_pSchemeMgr_w8j0;
    extern IMaterialSystemV* g_pMatSystem_w8j0;
    extern const char g_szEmpty_w8j0[];

    void w8j0_label_perform_layout(PanelBase* self);
    void w8j0_menu_invalidate(MenuObj* menu);
    TextImageObj* w8j0_get_text_image(PanelBase* p);
    const char* w8j0_kv_get_str(void* kv, const char* name, const char* def);
    float w8j0_kv_get_float(void* kv, const char* name, float def);
    int w8j0_atoi(const char* s);
    double w8j0_atof(const char* s);
    int w8j0_parse_prop_coord(int val, const char* str, int parentSize, bool bProp, u32 scheme);
}

inline void PanelBase::GetPosV(int& x, int& y)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8j0;
    pV->GetPos(GetVPanel(), x, y);
}

inline void PanelBase::SetPosV(int x, int y)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8j0;
    pV->SetPos(GetVPanel(), x, y);
}

inline void PanelBase::GetSizeV(int& w, int& h)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8j0;
    pV->GetSize(GetVPanel(), w, h);
}

inline void PanelBase::SetSizeV(int w, int h)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8j0;
    pV->SetSize(GetVPanel(), w, h);
}

// @decomp va=0x1404c3930 symbol=W8_Panel_SetBounds status=cleaned name=vgui::Panel::SetBounds subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_Panel_SetBounds(PanelBase* self, int x, int y, int w, int h)
{
    self->SetPosV(x, y);
    self->SetSizeV(w, h);
}

// @decomp va=0x1404c39b0 symbol=W8_Panel_GetBounds status=cleaned name=vgui::Panel::GetBounds subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_Panel_GetBounds(PanelBase* self, int& x, int& y, int& w, int& h)
{
    self->GetPosV(x, y);
    self->GetSizeV(w, h);
}

// @decomp va=0x14049a060 symbol=W8_Border_DrawFrame status=cleaned name=vgui::Border::DrawFrame subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_Border_DrawFrame(BorderPanel* self, int x0, int y0, int x1, int y1)
{
    g_pSurface_w8j0->DrawSetColorInt(self->m_nColor);
    self->DrawBox(x0, y0, x1, y0 + 1, 1, 1);
    self->DrawBox(x0, y0, x0 + 1, y1, 1, 1);
    self->DrawBox(x0, y1 - 1, x1, y1, 1, 1);
    self->DrawBox(x1 - 1, y0, x1, y1, 1, 1);
}

// @decomp va=0x1404c4830 symbol=W8_Panel_PaintFocusRect status=cleaned name=vgui::Panel::PaintFocusRect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_Panel_PaintFocusRect(PanelBase* self)
{
    int w, h;
    self->GetSizeV(w, h);
    g_pSurface_w8j0->DrawSetColor(0, 0, 0, 255);
    g_pSurface_w8j0->DrawFilledRect(0, 0, w, 2);
    g_pSurface_w8j0->DrawFilledRect(0, h - 2, w, h);
    g_pSurface_w8j0->DrawFilledRect(0, 2, 2, h - 2);
    g_pSurface_w8j0->DrawFilledRect(w - 2, 2, w, h - 2);
}

// @decomp va=0x1404aa6b0 symbol=W8_InlineEditPanel_Paint status=cleaned name=CInlineEditPanel::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_InlineEditPanel_Paint(PanelBase* self)
{
    int w, h;
    self->GetSizeV(w, h);
    g_pSurface_w8j0->DrawSetColor(63, 63, 63, 255);
    g_pSurface_w8j0->DrawFilledRect(0, 0, w, h);
    g_pSurface_w8j0->DrawSetColor(0, 255, 0, 255);
    g_pSurface_w8j0->DrawOutlinedRect(0, 0, w, h);
}

// @decomp va=0x1404ce860 symbol=W8_PropXPos_SetData status=cleaned name=CProportionalXPosProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_PropXPos_SetData(void* self, PanelBase* pPanel, void* kv, PropertyDesc* desc)
{
    int w, h;
    pPanel->GetSizeV(w, h);
    int* pOut = reinterpret_cast<int*>(desc->GetDataPtr(pPanel));
    const char* s = w8j0_kv_get_str(kv, desc->m_pszName, g_szEmpty_w8j0);
    u32 scheme = pPanel->GetScheme();
    bool prop = pPanel->IsProportional();
    *pOut = w8j0_parse_prop_coord(w8j0_atoi(s), s, w, prop, scheme);
}

// @decomp va=0x1404ce9b0 symbol=W8_PropYPos_SetData status=cleaned name=CProportionalYPosProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_PropYPos_SetData(void* self, PanelBase* pPanel, void* kv, PropertyDesc* desc)
{
    int w, h;
    pPanel->GetSizeV(w, h);
    int* pOut = reinterpret_cast<int*>(desc->GetDataPtr(pPanel));
    const char* s = w8j0_kv_get_str(kv, desc->m_pszName, g_szEmpty_w8j0);
    u32 scheme = pPanel->GetScheme();
    bool prop = pPanel->IsProportional();
    *pOut = w8j0_parse_prop_coord(w8j0_atoi(s), s, h, prop, scheme);
}

// @decomp va=0x1404ce910 symbol=W8_PropXPos_InitFromDefault status=cleaned name=CProportionalXPosProperty::InitFromDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_PropXPos_InitFromDefault(void* self, PanelBase* pPanel, PropertyDesc* desc)
{
    int w, h;
    pPanel->GetSizeV(w, h);
    int* pOut = reinterpret_cast<int*>(desc->GetDataPtr(pPanel));
    const char* s = desc->m_pszDefault;
    u32 scheme = pPanel->GetScheme();
    bool prop = pPanel->IsProportional();
    *pOut = w8j0_parse_prop_coord(w8j0_atoi(s), s, w, prop, scheme);
}

// @decomp va=0x1404cea60 symbol=W8_PropYPos_InitFromDefault status=cleaned name=CProportionalYPosProperty::InitFromDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_PropYPos_InitFromDefault(void* self, PanelBase* pPanel, PropertyDesc* desc)
{
    int w, h;
    pPanel->GetSizeV(w, h);
    int* pOut = reinterpret_cast<int*>(desc->GetDataPtr(pPanel));
    const char* s = desc->m_pszDefault;
    u32 scheme = pPanel->GetScheme();
    bool prop = pPanel->IsProportional();
    *pOut = w8j0_parse_prop_coord(w8j0_atoi(s), s, h, prop, scheme);
}

// @decomp va=0x1404ce440 symbol=W8_PropFloat_SetData status=cleaned name=CProportionalFloatProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_PropFloat_SetData(void* self, PanelBase* pPanel, void* kv, PropertyDesc* desc)
{
    float* pOut = reinterpret_cast<float*>(desc->GetDataPtr(pPanel));
    int v = static_cast<int>(w8j0_kv_get_float(kv, desc->m_pszName, 0.0f));
    ISchemeManager* pSM = g_pSchemeMgr_w8j0;
    *pOut = static_cast<float>(pSM->GetProportionalScaledValueEx(pPanel->GetScheme(), v));
}

// @decomp va=0x1404ce4d0 symbol=W8_PropFloat_InitFromDefault status=cleaned name=CProportionalFloatProperty::InitFromDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_PropFloat_InitFromDefault(void* self, PanelBase* pPanel, PropertyDesc* desc)
{
    float* pOut = reinterpret_cast<float*>(desc->GetDataPtr(pPanel));
    int v = static_cast<int>(static_cast<float>(w8j0_atof(desc->m_pszDefault)));
    ISchemeManager* pSM = g_pSchemeMgr_w8j0;
    *pOut = static_cast<float>(pSM->GetProportionalScaledValueEx(pPanel->GetScheme(), v));
}
