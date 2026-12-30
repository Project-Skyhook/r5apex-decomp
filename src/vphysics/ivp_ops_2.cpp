// Physics, collision, qhull, VTF, cvar, and surface operations.

#include "tier0/platform.h"
#include "tier0/print_stream.h"
#include <string.h>
#include <stdarg.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <pmmintrin.h>
#include <math.h>

#pragma intrinsic(strlen, fabs)

// ---------------------------------------------------------------------------
// Structures and virtual interfaces
// ---------------------------------------------------------------------------

struct PhysVec3
{
    f32 x;
    f32 y;
    f32 z;
};

struct PhysVec4
{
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

struct PhysEntListEntry32
{
    void* m_pEntity;              // +0x00
    u32 m_nSerial;                // +0x08
    u32 m_nPad0C;                 // +0x0C
    u64 m_nPad10;                 // +0x10
    u64 m_nPad18;                 // +0x18
};
static_assert(sizeof(PhysEntListEntry32) == 0x20, "PhysEntListEntry32 size");

struct PhysEntHandle3DC
{
    u8 m_Pad00[0x3DC];
    s32 m_hEnt;                   // +0x3DC
};

struct PhysEntHandle1C0C
{
    u8 m_Pad00[0x1C0C];
    s32 m_hEnt;                   // +0x1C0C
};

struct PhysEntHandle3140
{
    u8 m_Pad00[0x3140];
    s32 m_hEnt;                   // +0x3140
};

struct PhysEntHandleA00
{
    u8 m_Pad00[0xA00];
    s32 m_hEnt;                   // +0xA00
};

struct IVirtual38
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void V4() = 0; virtual void V5() = 0; virtual void V6() = 0;
    virtual IVirtual38* Get38() = 0; // +0x38
};

struct IVirtual38Mat
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void V4() = 0; virtual void V5() = 0; virtual void V6() = 0;
    virtual void* GetMat38(s32 id) = 0; // +0x38
};

struct IVirtual60Cursor
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void V4() = 0; virtual void V5() = 0; virtual void V6() = 0; virtual void V7() = 0;
    virtual void V8() = 0; virtual void V9() = 0; virtual void VA() = 0; virtual void VB() = 0;
    virtual void Call60(void* a, void* b) = 0; // +0x60
};

struct IVirtual60WinSize
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void V4() = 0; virtual void V5() = 0; virtual void V6() = 0; virtual void V7() = 0;
    virtual void V8() = 0; virtual void V9() = 0; virtual void VA() = 0; virtual void VB() = 0;
    virtual void GetWindowSize60(void* hwnd, s32* pW, s32* pH) = 0; // +0x60
};

struct IVirtualChl
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void Call20(s32 a, f32 b, bool c) = 0; // +0x20
    virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0;
    virtual void CallA8() = 0;      // +0xA8
    virtual void CallB0(f32 v) = 0; // +0xB0
    virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0;
    virtual bool Check110(s32 val) = 0; // +0x110
};

struct IChl39Sub
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual const char* GetNameC0() = 0; // +0xC0
};

struct IMaterialSys120
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void GetCursorPos120(s32* pX, s32* pY) = 0; // +0x120
};

struct IRenderCtx
{
    virtual void V00();
    virtual void Release08(); // +0x08
    virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12();
    virtual void Bind98(void* pMat, void* pProxy); // +0x98
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B();
    virtual void V2C(); virtual void V2D(); virtual void V2E(); virtual void V2F();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38();
    virtual void PopMatrix1C8(s32 mode); // +0x1C8
    virtual void V3A(); virtual void V3B(); virtual void V3C(); virtual void V3D();
    virtual void V3E(); virtual void V3F(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V4A(); virtual void V4B(); virtual void V4C(); virtual void V4D();
    virtual void V4E(); virtual void V4F(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V5A(); virtual void V5B(); virtual void V5C(); virtual void V5D();
    virtual void V5E(); virtual void V5F(); virtual void V60(); virtual void V61();
    virtual void V62(); virtual void V63(); virtual void V64(); virtual void V65();
    virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69();
    virtual void V6A(); virtual void V6B(); virtual void V6C(); virtual void V6D();
    virtual void V6E(); virtual void V6F(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V7A(); virtual void V7B(); virtual void V7C(); virtual void V7D();
    virtual void V7E(); virtual void V7F(); virtual void V80(); virtual void V81();
    virtual void V82(); virtual void V83(); virtual void V84(); virtual void V85();
    virtual void V86(); virtual void V87(); virtual void V88(); virtual void V89();
    virtual void V8A(); virtual void V8B(); virtual void V8C(); virtual void V8D();
    virtual void V8E(); virtual void V8F();
    virtual void PopRenderTarget480(); // +0x480
};

struct IEngineClient1C8
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0;
    virtual void GetScreenSize1C8(s32* pW, s32* pH) = 0; // +0x1C8
    virtual void V3A() = 0; virtual void V3B() = 0; virtual void V3C() = 0; virtual void V3D() = 0;
    virtual void V3E() = 0; virtual void V3F() = 0; virtual void V40() = 0; virtual void V41() = 0;
    virtual void V42() = 0; virtual void V43() = 0; virtual void V44() = 0; virtual void V45() = 0;
    virtual void V46() = 0; virtual void V47() = 0; virtual void V48() = 0; virtual void V49() = 0;
    virtual void V4A() = 0; virtual void V4B() = 0; virtual void V4C() = 0; virtual void V4D() = 0;
    virtual void V4E() = 0; virtual void V4F() = 0; virtual void V50() = 0; virtual void V51() = 0;
    virtual void V52() = 0; virtual void V53() = 0; virtual void V54() = 0; virtual void V55() = 0;
    virtual void V56() = 0; virtual void V57() = 0; virtual void V58() = 0; virtual void V59() = 0;
    virtual void V5A() = 0; virtual void V5B() = 0; virtual void V5C() = 0; virtual void V5D() = 0;
    virtual void V5E() = 0; virtual void V5F() = 0; virtual void V60() = 0; virtual void V61() = 0;
    virtual void V62() = 0; virtual void V63() = 0; virtual void V64() = 0; virtual void V65() = 0;
    virtual void V66() = 0; virtual void V67() = 0; virtual void V68() = 0; virtual void V69() = 0;
    virtual void V6A() = 0; virtual void V6B() = 0; virtual void V6C() = 0; virtual void V6D() = 0;
    virtual void V6E() = 0; virtual void V6F() = 0; virtual void V70() = 0; virtual void V71() = 0;
    virtual void V72() = 0; virtual void V73() = 0; virtual void V74() = 0; virtual void V75() = 0;
    virtual void V76() = 0; virtual void V77() = 0; virtual void V78() = 0; virtual void V79() = 0;
    virtual void V7A() = 0; virtual void V7B() = 0; virtual void V7C() = 0; virtual void V7D() = 0;
    virtual IRenderCtx* GetRenderContext3F0() = 0; // +0x3F0
};

struct IVTFVTable1D0
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0;
    virtual void FreeImage1D0(s32 zero) = 0; // +0x1D0
};

struct IPhysVal560
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void Call560(u32 a, f32 b) = 0; // +0x560
};

struct IPackedInit08
{
    virtual void V0() = 0;
    virtual void Init08() = 0; // +0x08
};

struct IPanel64f0
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0;
    virtual void Call18() = 0; // +0x18
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void* GetChildren160() = 0; // +0x160
};

struct INameVTable00
{
    virtual const char* GetName00() = 0; // +0x00
};

struct IMaterial350
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0;
    virtual u16 FindVar318(const char* pName, s32 a, s32 b) = 0; // +0x318
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0;
    virtual INameVTable00* GetTex350(u16 idx) = 0; // +0x350
};

struct IEngineSnd218
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0;
    virtual void StopSound208(const char* pName, s32 z) = 0; // +0x208
    virtual void V42() = 0;
    virtual void Unload218(const char* pName) = 0; // +0x218
};

struct IProcComplete10
{
    virtual void V0() = 0; virtual void V1() = 0;
    virtual bool IsComplete10() = 0; // +0x10
};

struct IMdlSys68
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0;
    virtual void* FindMdl68(const char* pName) = 0; // +0x68
};

struct IAimTarget6E0
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0;
    virtual void VC8() = 0; virtual void VC9() = 0; virtual void VCA() = 0; virtual void VCB() = 0;
    virtual void VCC() = 0; virtual void VCD() = 0; virtual void VCE() = 0; virtual void VCF() = 0;
    virtual void VD0() = 0; virtual void VD1() = 0; virtual void VD2() = 0; virtual void VD3() = 0;
    virtual void VD4() = 0; virtual void VD5() = 0; virtual void VD6() = 0; virtual void VD7() = 0;
    virtual void VD8() = 0; virtual void VD9() = 0; virtual void VDA() = 0; virtual void VDB() = 0;
    virtual bool IsAimAssistTarget6E0() = 0; // +0x6E0
};

struct IConCmdNode
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void V4() = 0; virtual void V5() = 0;
    virtual const char* GetName30() = 0; // +0x30
    virtual void V7() = 0; virtual void V8() = 0; virtual void V9() = 0;
    virtual bool IsRegistered50() = 0;   // +0x50
};

struct Surf5489c0Obj
{
    u8 m_Pad00[0x118];
    void* m_pCursor118;           // +0x118
};

struct SurfTexEntry264
{
    u64 m_nKey00;                 // +0x00
    u8 m_Data08[0x100];           // +0x08
};
static_assert(sizeof(SurfTexEntry264) == 0x108, "SurfTexEntry264 size");

struct SurfDrawCharParam
{
    s32 m_nX00;                   // +0x00
    s32 m_nY04;                   // +0x04
    PhysVec4* m_pVerts08;         // +0x08
    s32 m_nTexture10;             // +0x10
    s32 m_nPad14;
    s32 m_nAdvA18;                // +0x18
    s32 m_nAdvB1C;                // +0x1C
    u8 m_Pad20[0x0E];
    u8 m_bDraw2E;                 // +0x2E
    u8 m_bHasQuad2F;              // +0x2F
};

struct CMatSurfObj2
{
    u8 m_Pad00[0x3C];
    u32 m_nColor3C;               // +0x3C
    s32 m_nTextX40;               // +0x40
    s32 m_nTextY44;               // +0x44
    u8 m_Pad48[0x08];
    void* m_pDefaultMat50;        // +0x50
    u8 m_Pad58[0x68];
    void* m_pHwndC0;              // +0xC0
    u8 m_PadC8[0x5C];
    s32 m_nCurTexId124;           // +0x124
    u8 m_BatchBuf128[0x10000];    // +0x128
    s32 m_nBatchCount10128;       // +0x10128
    s32 m_nOrtho0_1012C;          // +0x1012C
    s32 m_nOrtho1_10130;          // +0x10130
    s32 m_nOrtho2_10134;          // +0x10134
    s32 m_nOrtho3_10138;          // +0x10138
    u32 m_nPad1013C;
    u8 m_nFlags10140;             // +0x10140
    u8 m_Pad10141[0x5F];
    s32 m_nWinX101A0;             // +0x101A0
    s32 m_nWinY101A4;             // +0x101A4
    s32 m_nInsetX101A8;           // +0x101A8
    s32 m_nInsetY101AC;           // +0x101AC
    SurfTexEntry264* m_pTexList101B0; // +0x101B0
    u8 m_Pad101B8[0x10];
    s32 m_nTexCount101C8;         // +0x101C8
    u8 m_Pad101CC[0xB4];
    u8 m_bOverride10280;          // +0x10280
    u8 m_Pad10281[3];
    s32 m_nOverrideW10284;        // +0x10284
    s32 m_nOverrideH10288;        // +0x10288
    u8 m_Pad1028C[0x0C];
    u8 m_FontMap10298[8];         // +0x10298
    void* m_pFontArr102A0;        // +0x102A0
};
static_assert(__builtin_offsetof(CMatSurfObj2, m_pFontArr102A0) == 0x102A0, "m_pFontArr102A0");

struct SurfFontEntry20
{
    u8 m_Pad00[0x0C];
    s32 m_nW0C;                   // +0x0C
    s32 m_nH10;                   // +0x10
};
static_assert(sizeof(SurfFontEntry20) == 0x14, "SurfFontEntry20 size");

struct VTFResourceEntry2
{
    u32 m_nTagAndFlags;           // +0x00
    u32 m_nDataOrOff;             // +0x04
};

struct VTFResourceData2
{
    u32 m_nPad00;
    s32 m_nSize04;                // +0x04
    void* m_pData08;              // +0x08
};
static_assert(sizeof(VTFResourceData2) == 0x10, "VTFResourceData2 size");

struct VTFObj2 : IVTFVTable1D0
{
    u8 m_Pad08[0x08];
    s32 m_nWidth10;               // +0x10
    s32 m_nHeight14;              // +0x14
    s32 m_nDepth18;               // +0x18
    s32 m_nFormat1C;              // +0x1C
    u8 m_Pad20[0x0C];
    s32 m_nImageDataSize2C;       // +0x2C
    u64 m_nPad30;
    void* m_pImageData38;         // +0x38
    u8 m_Pad40[0x18];
    s32 m_nLowResFmt58;           // +0x58
    s32 m_nLowResW5C;             // +0x5C
    s32 m_nLowResH60;             // +0x60
    u8 m_Pad64[0x3C];
    VTFResourceEntry2* m_pResA0;  // +0xA0
    u8 m_PadA8[0x10];
    s32 m_nResCountB8;            // +0xB8
    u32 m_nPadBC;
    VTFResourceData2* m_pResDataC0; // +0xC0
    u8 m_PadC8[0x38];
    u32 m_nPostProc100[9];        // +0x100
};
static_assert(__builtin_offsetof(VTFObj2, m_pResDataC0) == 0xC0, "m_pResDataC0");

struct QhullStatBlock
{
    union
    {
        s32 i;
        f64 r;
    } m_Stats[1];                 // +0x000
    u8 m_Pad008[0xE6C];
    u8 m_Type[0x184];             // +0xE74
    union
    {
        s32 i;
        f64 r;
    } m_InitVal[1];               // +0xFF8
};

struct QhullSet2
{
    s32 m_nMaxSize;               // +0x00
    u32 m_nPad04;
    void* m_pElems[1];            // +0x08
};

struct PipeReadObj2
{
    void* m_pVTable00;
    IProcComplete10* m_pProc08;   // +0x08
    void* m_hPipe10;              // +0x10
    u8 m_Pad18[0x20];
    s64 m_nBuffered38;            // +0x38
};

struct CStringSlice44
{
    const char* m_pszStr00;       // +0x00
    u64 m_nLen08;                 // +0x08
    u64 m_nPad10;                 // +0x10
    u64 m_nPad18;                 // +0x18
    u64 m_nPad20;                 // +0x20
    u32 m_nPad28;                 // +0x28
};

struct Sub5be4c0Obj
{
    u32 m_nPad00;
    u8 m_bFlag04;                 // +0x04
    u8 m_Pad05[3];
    f32 m_flVal08;                // +0x08
};

struct Sub5ab8d0Entry
{
    u32 m_nKey;
    f32 m_flVal;
};

struct Sub5ab8d0Obj
{
    Sub5ab8d0Entry* m_pEntries00; // +0x00
    u64* m_pCount08;              // +0x08
    IPhysVal560** m_ppFallback10; // +0x10
};

struct Sub5bb210Item
{
    u8 m_Pad00[0xAC0];
    s32 m_nIdAC0;                 // +0xAC0
    u32 m_nPadAC4;
    IChl39Sub* m_pSubAC8;         // +0xAC8
};

struct Sub5abfb0Slot16
{
    void* m_pHandle00;            // +0x00
    u8 m_Pad08[5];
    u8 m_bActive0D;               // +0x0D
    u8 m_bReady0E;                // +0x0E
    u8 m_Pad0F;
};
static_assert(sizeof(Sub5abfb0Slot16) == 0x10, "Sub5abfb0Slot16 size");

struct ColorCorrectionMgrObj
{
    void* m_pVTable00;
    Sub5abfb0Slot16 m_Slots08[32]; // +0x08..+0x208
    u64 m_nPad208;
    u64 m_nState210;              // +0x210
    u32 m_nState218;              // +0x218
    u32 m_nPad21C;
    void* m_pHandle220;           // +0x220
    void* m_pHandle228;           // +0x228
};
static_assert(__builtin_offsetof(ColorCorrectionMgrObj, m_pHandle228) == 0x228, "m_pHandle228");

struct Sub5a8a10Obj
{
    u8 m_Pad00[0x100];
    u8 m_CritSec100[0x30];        // +0x100
    u64 m_nZero130;               // +0x130
    u64 m_nZero138;               // +0x138
    u64 m_nZero140;               // +0x140
    u64 m_nZero148;               // +0x148
    u64 m_nZero150;               // +0x150
    u16 m_wZero158;               // +0x158
    u16 m_wPad15A;
    u32 m_nZero15C;               // +0x15C
    u64 m_nZero160;               // +0x160
    u64 m_nZero168;               // +0x168
    void* m_pFn170;               // +0x170
    void* m_pFn178;               // +0x178
    u32 m_bBit0 : 1;              // +0x180
    u32 m_bBit1 : 1;
    u32 m_nRest180 : 30;
};

struct Sub5a8970Obj
{
    u8 m_bFlag00;                 // +0x00
    u8 m_Pad01[3];
    u32 m_nZero04;                // +0x04
    u32 m_nPad08;
    u8 m_bFlag0C;                 // +0x0C
    u32 m_nZero0D;                // +0x0D (unaligned in original!)
    u8 m_Pad11[7];
    u64 m_nZero18;                // +0x18
    u64 m_nVal20;                 // +0x20
    u32 m_nNeg28;                 // +0x28
    u32 m_nPad2C;
    u64 m_nZero30;                // +0x30
    u64 m_nZero38;                // +0x38
    u64 m_nZero40;                // +0x40
    u64 m_nZero48;                // +0x48
    u64 m_nZero50;                // +0x50
    u64 m_nZero58;                // +0x58
    u16 m_wZero60;                // +0x60
    u16 m_wPad62;
    u32 m_nZero64;                // +0x64
    u64 m_nZero68;                // +0x68
    u64 m_nZero70;                // +0x70
    void* m_pFn78;                // +0x78
    void* m_pFn80;                // +0x80
    u32 m_nFlags88;               // +0x88
    u32 m_nPad8C;
    u8 m_CritSec90[0x30];         // +0x90
};

struct Cvar5444d0Obj
{
    u8 m_Pad00[0x58];
    const char* m_pszVal58;       // +0x58
};

struct PhysCompactSurfObj
{
    u64 m_pVTable00;
    PhysVec3* m_pMassCenter08;    // +0x08
};

struct PhysPacked44
{
    u64 m_pVTable00;
    u64 m_nPad08;
    void* m_pVal10;               // +0x10
    void* m_pVal18;               // +0x18
};

struct PhysCompactNode28
{
    s32 m_nRightOff00;            // +0x00
    s32 m_nLedgeOff04;            // +0x04
    u8 m_Pad08[0x13];
    u8 m_nFlag1B;                 // +0x1B
};
static_assert(sizeof(PhysCompactNode28) == 0x1C, "PhysCompactNode28 size");

struct PhysVecPtrList
{
    s32 m_nCapacity00;            // +0x00
    s32 m_nCount04;               // +0x04
    void** m_ppElems08;           // +0x08
};

struct PhysPanelObj
{
    u8 m_Pad00[0x40];
    IPanel64f0* m_pClient40;      // +0x40
};

struct PhysPanelChildList
{
    IPanel64f0** m_ppChildren00;  // +0x00
    u8 m_Pad08[0x10];
    s32 m_nCount18;               // +0x18
};

struct PhysCompactWalkCtx2
{
    u8 m_bHasLedge00;             // +0x00
    u8 m_Pad01[3];
    s32 m_nCount04;               // +0x04
};

struct PhysEventSysObj
{
    void* m_pVTable00;            // +0x00
    u8 m_Pool08[0x0C];            // +0x08
    s32 m_nAllocCount14;          // +0x14
    u8 m_Pad18[0x20];
    u8 m_CritSec38[0x28];         // +0x38
};

struct CAnimateSpecTexObj
{
    void* m_pVTable00;
    IMaterial350* m_pMat08;       // +0x08
    u16 m_wVarIdx10;              // +0x10
    u16 m_wFrameVarIdx12;         // +0x12
    f32 m_flFrameRate14;          // +0x14
    u8 m_bWrap18;                 // +0x18
    u8 m_Pad19[7];
    const char* m_pszTarget20;    // +0x20
    u8 m_Pad28[0x10];
    u64 m_nLen38;                 // +0x38
};

struct CCvarQueuedItem56
{
    void* m_pConVar00;            // +0x00
    s32 m_nType08;                // +0x08
    u32 m_nPad0C;
    u64 m_nPad10;
    u8 m_StrVal18[0x20];          // +0x18
};
static_assert(sizeof(CCvarQueuedItem56) == 0x38, "CCvarQueuedItem56 size");

struct CCvarQueueContainer
{
    u8 m_Pad00[0x130];
    CCvarQueuedItem56* m_pItems130; // +0x130
};

struct Sub5b88d0Obj
{
    u64 m_nZ00;
    u64 m_nZ08;
    u64 m_nZ10;
    u64 m_nZ18;
    u64 m_nZ20;
    u64 m_nZ28;
    u64 m_nZ30;
    u64 m_nZ38;
    u32 m_nZ40;
    u32 m_nPad44;
    u16 m_wZ48;
    u16 m_wCount4A;               // +0x4A
    u32 m_nZ4C;
    void* m_pBuf50;               // +0x50
    u64 m_nZ58;
};

struct Sub5be080Entry12
{
    u32 m_nPad00[2];
    u16 m_wPoolIdx08;             // +0x08
    u16 m_wStrOff0A;              // +0x0A
};
static_assert(sizeof(Sub5be080Entry12) == 0x0C, "Sub5be080Entry12 size");

struct Sub5be080Obj
{
    u8 m_Pad00[0x38];
    u8 m_Dict38[8];               // +0x38
    Sub5be080Entry12* m_pEntries40; // +0x40
    u8 m_Pad48[0x12];
    u16 m_wCount5A;               // +0x5A
    u8 m_Pad5C[0x1C];
    u8** m_ppPools78;             // +0x78
};

struct Sub5ad580Player
{
    u8 m_Pad00[0x2240];
    u8* m_pSettings2240;          // +0x2240
    u8 m_Pad2248[0xC02];
    u8 m_bFlag2E4A;               // +0x2E4A
    u8 m_Pad2E4B[0x9D];
    PhysVec3 m_vecPos2EE8;        // +0x2EE8
};

struct Sub5ad760Weapon
{
    u8 m_Pad00[0x19F9];
    u8 m_bA0_19F9;                // +0x19F9
    u8 m_bB0_19FA;                // +0x19FA
    u8 m_bA1_19FB;                // +0x19FB
    u8 m_bB1_19FC;                // +0x19FC
    u8 m_bA2_19FD;                // +0x19FD
    u8 m_bB2_19FE;                // +0x19FE
    u8 m_Pad19FF[0xA8D];
    u8 m_bAltMode248C;            // +0x248C
};

struct Sub5ad760Player
{
    u8 m_Pad00[0x1881];
    u8 m_bAltFlag1881;            // +0x1881
    u8 m_Pad1882[0x9BE];
    u8* m_pSettings2240;          // +0x2240
};

struct AimAssistNode16
{
    void* m_pTarget00;            // +0x00
    u16 m_wPrev08;                // +0x08
    u16 m_wNext0A;                // +0x0A
    u32 m_nPad0C;
};
static_assert(sizeof(AimAssistNode16) == 0x10, "AimAssistNode16 size");

struct CAimAssistTargetsObj
{
    u8 m_Pad00[0x20];
    AimAssistNode16* m_pNodes20;  // +0x20
    u8 m_Pad28[0x10];
    u16 m_wHead38;                // +0x38
    u16 m_wTail3A;                // +0x3A
    u16 m_wPad3C;
    u16 m_wCount3E;               // +0x3E
};

struct CCvarHashEntry2
{
    u32 m_nHash00;                // +0x00
    u32 m_nPad04;
    void* m_pCmd08;               // +0x08
    u64 m_nPad10;
    CCvarHashEntry2* m_pNext18;   // +0x18
};

struct CCvarHashTable2
{
    CCvarHashEntry2** m_ppBuckets00; // +0x00
    u8 m_Pad08[0x10];
    s32 m_nBucketCount18;         // +0x18
};

struct CCvarIterHandle2
{
    s32 m_nBucket;
    u32 m_nPad;
    CCvarHashEntry2* m_pEntry;
};

struct CCVarIterObj2
{
    u64 m_pVTable00;
    u64 m_nPad08;
    CCvarHashTable2* m_pTable10;  // +0x10
    CCvarIterHandle2 m_Cur18;     // +0x18
};

struct QhullVertexLink
{
    QhullVertexLink* m_pNext00;   // +0x00
    u64 m_nPad08;
    void* m_pPoint10;             // +0x10
    u8 m_Pad18[0x0C];
    u32 m_nFlags24;               // +0x24
};

struct QhullRidge2
{
    void* m_pVerts00;             // +0x00
    struct QhullFacetSmall* m_pTop08;    // +0x08
    struct QhullFacetSmall* m_pBottom10; // +0x10
    u32 m_nId : 24;               // +0x18
    u32 m_bBit24 : 1;
    u32 m_bTested : 1;
    u32 m_bNonconvex : 1;
    u32 m_nFlagsRem : 5;
    u32 m_nPad1C;
};

struct QhullFacetSmall
{
    u8 m_Pad00[0x40];
    void* m_pVerts40;             // +0x40
    u8 m_Pad48[0x24];
    u32 m_nId6C;                  // +0x6C
};

struct PhysVHashEntry16
{
    u32 m_nHash00;                // +0x00
    u32 m_nPad04;
    void* m_pElem08;              // +0x08
};
static_assert(sizeof(PhysVHashEntry16) == 0x10, "PhysVHashEntry16 size");

struct IVP_VHashObj2
{
    u64 m_pVTable00;
    s32 m_nMask08;                // +0x08
    u32 m_nCount24 : 24;          // +0x0C
    u32 m_nFlags8 : 8;
    PhysVHashEntry16* m_pElems10; // +0x10
};

struct PhysRBNode12
{
    s32 m_nLeft00;
    s32 m_nRight04;
    s32 m_nParent08;
};

struct PhysStringObj521
{
    u8 m_Pad00[0x521];
    char m_szName521[1];          // +0x521
};

struct ConCmdBaseLink : IConCmdNode
{
    ConCmdBaseLink* m_pNext08;    // +0x08
    u8 m_bRegistered10;           // +0x10
};

struct CCvarFullObj
{
    u8 m_Pad00[0x50];
    ConCmdBaseLink* m_pCmdList50; // +0x50
    CCvarHashEntry2** m_ppBuckets58; // +0x58
    u8 m_Pad60[0x18];
    u8 m_Pool78[0x28];            // +0x78
    CCvarHashEntry2* m_pFreeListA0; // +0xA0
};

struct IVP_CompactLedgeBuild
{
    u8 m_Pad00[0x10];
    PhysVec4** m_ppPoints10;      // +0x10
    u8 m_Pad18[0x08];
    PhysVec4** m_ppTris20;        // +0x20
    s32 m_nPointCount28;          // +0x28
    u32 m_nPad2C;
    s32 m_nTriCount30;            // +0x30
    u8 m_Pad34[0x0C];
    void* m_pCompact40;           // +0x40
};

struct IVP_CompactLedgeOut
{
    s32 m_nPointsOff00;           // +0x00
    u32 m_nPad04;
    u32 m_nFlags08;               // +0x08
    u16 m_wTriCount0C;            // +0x0C
    u16 m_wPad0E;
};
static_assert(sizeof(IVP_CompactLedgeOut) == 0x10, "IVP_CompactLedgeOut size");

// ---------------------------------------------------------------------------
// External symbols
// ---------------------------------------------------------------------------

// Batch 3 structures
struct IVirt288
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0;
    virtual void Call288(void* a, void* b, void* c) = 0; // +0x288
};

struct IVirt5b94a0
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void V4() = 0; virtual void V5() = 0; virtual void V6() = 0; virtual void V7() = 0;
    virtual void Call40(s32 a, void* b, s32 c, u64 d) = 0; // +0x40
};

struct IVirtSurf58
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void V4() = 0; virtual void V5() = 0; virtual void V6() = 0; virtual void V7() = 0;
    virtual void V8() = 0; virtual void V9() = 0; virtual void VA() = 0;
    virtual s32 Call58(void* a, void* b, void* c, s32 d, s32 e, s32 f) = 0; // +0x58
};

struct IVirtChl1A8
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0;
    virtual const char* Get1A8(s32 a, s32 b) = 0; // +0x1A8
};

struct IConDisplayFunc
{
    virtual void V0() = 0;
    virtual void ColorPrint08(const char* pszMsg) = 0; // +0x08
    virtual void DPrint10(const char* pszMsg) = 0;     // +0x10
};

struct IEnt5affd0
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0;
    virtual bool IsPlayer4B8() = 0; // +0x4B8
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0;
    virtual Sub5ad580Player* GetPlayer550() = 0; // +0x550
    virtual void VAB() = 0; virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0;
    virtual void VAF() = 0; virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0;
    virtual bool IsWeapon598() = 0; // +0x598
};

struct IVirtLog00
{
    virtual void Log00(s32 level, const char* pszMsg) = 0; // +0x00
};

struct Sub556c40Data
{
    void* a;
    void* b;
    void* c;
};

struct Sub556c40Obj
{
    u16 m_wPad00;
    u16 m_wType02;
    u32 m_nPad04;
    Sub556c40Data* m_pData08;
};

struct ScissorRect32
{
    u64 m_nPad00;
    s32 m_nX08;
    s32 m_nY0C;
    s32 m_nA10;
    s32 m_nB14;
    s32 m_nC18;
    s32 m_nD1C;
};
static_assert(sizeof(ScissorRect32) == 0x20, "ScissorRect32 size");

struct SurfScissorObj
{
    u8 m_Pad00[0x18];
    s32 m_nVal18;                 // +0x18
    s32 m_nVal1C;                 // +0x1C
    f32 m_flAlpha20;              // +0x20
    u8 m_Pad24[0x24];
    s32 m_nVal48;                 // +0x48
    u8 m_Pad4C[0x84];
    void** m_ppPanelsD0;          // +0xD0
    u8 m_PadD8[0x10];
    s32 m_nPanelCountE8;          // +0xE8
    u32 m_nPadEC;
    ScissorRect32* m_pStackF0;    // +0xF0
    u8 m_PadF8[0x10];
    s32 m_nCount108;              // +0x108
    u8 m_Pad10C[0x100A4];
    SurfTexEntry264* m_pTexList101B0; // +0x101B0
    u8 m_Pad101B8[0x10];
    s32 m_nTexCount101C8;         // +0x101C8
};
static_assert(__builtin_offsetof(SurfScissorObj, m_nTexCount101C8) == 0x101C8, "m_nTexCount101C8");

struct CollParams24
{
    s32 m_nA00;
    u16 m_wB04;
    u16 m_wPad06;
    f32 m_flC08;
    u32 m_nPad0C;
    u64 m_nD10;
};

struct ImageFmtInfo16
{
    u8 m_Pad00[8];
    u8 m_nBytes08;
    u8 m_Pad09[6];
    u8 m_nFlags0F;
};
static_assert(sizeof(ImageFmtInfo16) == 0x10, "ImageFmtInfo16 size");

struct SurfPropEntry120
{
    u8 m_Data[0x78];
};
static_assert(sizeof(SurfPropEntry120) == 0x78, "SurfPropEntry120 size");

struct SurfPropsObj
{
    u8 m_Pad00[0x70];
    SurfPropEntry120* m_pProps70; // +0x70
    u8 m_Pad78[0x10];
    s32 m_nCount88;               // +0x88
};

struct PackedHdr8
{
    u32 m_nPad00;
    u16 m_wCount04;               // +0x04
};

struct PackedEntry8
{
    u16 m_wType00;                // +0x00
    u16 m_wKind02;                // +0x02
    u16 m_wSub04;                 // +0x04
    u16 m_wPad06;
};
static_assert(sizeof(PackedEntry8) == 8, "PackedEntry8 size");

struct PackedSub32
{
    const char* m_pszName00;
    u8 m_Pad08[0x18];
};
static_assert(sizeof(PackedSub32) == 0x20, "PackedSub32 size");

struct PackedKind24
{
    const char* m_pszName00;
    PackedSub32* m_pSubArr08;
    u64 m_nPad10;
};
static_assert(sizeof(PackedKind24) == 0x18, "PackedKind24 size");

struct PackedParserObj
{
    u64 m_pVTable00;
    PackedHdr8* m_pHeader08;      // +0x08
    PackedEntry8* m_pEntries10;   // +0x10
    u16* m_pStrOffs18;            // +0x18
    const char* m_pszStrTab20;    // +0x20
    s32 m_nCurIdx28;              // +0x28
    s32 m_nFoundIdx2C;            // +0x2C
};

struct CrcHashObj
{
    s32 m_nLen00;                 // +0x00
    u32 m_nMod04;                 // +0x04
};

struct StrEntry3EF8
{
    char m_szName[0x3EF8];
};
static_assert(sizeof(StrEntry3EF8) == 0x3EF8, "StrEntry3EF8 size");

struct HashVal5ace40
{
    u8 m_Pad00[0x10];
    u64 m_nVal10;
};

struct HashSlot5ace40
{
    u64 m_nKey00;
    u64 m_nPad08;
    HashVal5ace40* m_pVal10;
    u64 m_nPad18;
};
static_assert(sizeof(HashSlot5ace40) == 0x20, "HashSlot5ace40 size");

struct HashTable5ace40
{
    u8 m_Pad00[0x1000];
    HashSlot5ace40 m_Entries[0x40000];
};

struct Obj5ace40
{
    u8 m_Pad00[0xD70];
    u64 m_nKeyD70;
};

struct Ent5affd0Weapon : IEnt5affd0
{
    u8 m_Pad08[0x1A04];
    u32 m_PadBits1A0C : 10;
    u32 m_bFlag10_1A0C : 1;       // +0x1A0C bit 10
    u32 m_RestBits1A0C : 21;
    u8 m_Pad1A10[0x24];
    s32 m_nWepIdx1A34;            // +0x1A34
};
static_assert(__builtin_offsetof(Ent5affd0Weapon, m_nWepIdx1A34) == 0x1A34, "m_nWepIdx1A34");

// Batch 4 structures
struct IVirt5b9410
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void V4() = 0; virtual void V5() = 0; virtual void V6() = 0; virtual void V7() = 0;
    virtual s32 Call40Ret(s32 a, const char* b, s32 c, u64 d) = 0; // +0x40
};

struct CCvarCbListObj
{
    u64 m_nPad00;
    void (**m_ppGlobalCbs08)(void*, const char*, f32); // +0x08
    u8 m_Pad10[0x10];
    s32 m_nGlobalCbCount20;       // +0x20
    u32 m_nPad24;
    void** m_ppDispFuncs28;       // +0x28
    u8 m_Pad30[0x10];
    s32 m_nDispFuncCount40;       // +0x40
};

struct IntrusiveListNode20
{
    u64 m_nPad00;
    u64 m_nPad08;
    IntrusiveListNode20* m_pPrev10; // +0x10
    IntrusiveListNode20* m_pNext18; // +0x18
};

struct IntrusiveListNode18
{
    u64 m_nPad00;
    IntrusiveListNode18* m_pPrev08; // +0x08
    IntrusiveListNode18* m_pNext10; // +0x10
};

struct IntrusiveListHdr
{
    u8 m_Pad00[0x18];
    void* m_pHead18;              // +0x18
    void* m_pTail20;              // +0x20
    u64 m_nPad28;
    u64 m_nCount30;               // +0x30
    u64 m_nPad38;
    u8 m_Pool40[0x10];            // +0x40
};

struct CompactSurfRootObj
{
    u8 m_Pad00[0x10];
    u8* m_pCompact10;             // +0x10
};

struct UniformRandObj
{
    u64 m_pVTable00;
    s32 m_nSeed08;                // +0x08
    u32 m_nPad0C;
    u8 m_CritSec10[0x28];         // +0x10
};

struct HashBucketNode16
{
    HashBucketNode16* m_pNext00;  // +0x00
    void* m_pVal08;               // +0x08
    u8 m_KeyData10[1];            // +0x10
};

struct HashTable589a20
{
    s32 m_nKeySize00;             // +0x00
    u32 m_nMod04;                 // +0x04
    void* m_pDefault08;           // +0x08
    HashBucketNode16** m_ppBuckets10; // +0x10
};

struct PoolChunkHdr
{
    PoolChunkHdr* m_pNext00;      // +0x00
    s64 m_nCapacity08;            // +0x08
    u8 m_Data10[1];               // +0x10
};

struct PoolCheckObj
{
    PoolChunkHdr* m_pHead00;      // +0x00
    s64 m_nCurIdx08;              // +0x08
};

struct LinkNode10
{
    u8 m_Pad00[6];
    u16 m_wPrev06;                // +0x06
    u16 m_wNext08;                // +0x08
};
static_assert(sizeof(LinkNode10) == 10, "LinkNode10 size");

struct LinkList58eca0
{
    LinkNode10* m_pNodes00;       // +0x00
    u16 m_wAllocCount08;          // +0x08
    u8 m_Pad0A[0x0E];
    u16 m_wHead18;                // +0x18
    u16 m_wTail1A;                // +0x1A
    u16 m_wPad1C;
    u16 m_wCount1E;               // +0x1E
    u16 m_wPad20;
    u16 m_wMaxIdx22;              // +0x22
};

struct PadBlock110
{
    PhysVec4 m_Items00[16];       // +0x00..+0x100
    u32 m_nCount100;              // +0x100
    u32 m_nPad104[3];
};
static_assert(sizeof(PadBlock110) == 0x110, "PadBlock110 size");

struct PadContainer5aa3f0
{
    PadBlock110 m_Blocks00[2];    // +0x00..+0x220
    u8 m_Pad220[0x50];
    u32 m_nMask270;               // +0x270
};

struct Aabb5a8720
{
    u8 m_Pad00[0x10];
    PhysVec3 m_vecMins10;         // +0x10
    PhysVec3 m_vecMaxs1C;         // +0x1C
};

struct IVTFSizeOps
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual s32 RowSizeA0(s32 nMip) = 0;   // +0xA0
    virtual s32 SliceSizeA8(s32 nMip) = 0; // +0xA8
    virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0;
    virtual void ComputeMipDims118(s32 nMip, s32* pW, s32* pH, s32* pD) = 0; // +0x118
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0;
    virtual u8* ImageData148(s32 nFrame, s32 nFace, s32 nMip) = 0; // +0x148
};

struct VTFSizeObj : IVTFSizeOps
{
    u8 m_Pad08[0x08];
    s32 m_nWidth10;               // +0x10
    s32 m_nHeight14;              // +0x14
    s32 m_nDepth18;               // +0x18
    s32 m_nFormat1C;              // +0x1C
    s32 m_nMipCount20;            // +0x20
    s32 m_nFaceCount24;           // +0x24
};

struct RBTree16
{
    bool (__fastcall* m_pfnLess00)(const void*, const void*); // +0x00
    u8* m_pNodes08;               // +0x08
    u8 m_Pad10[0x10];
    u16 m_wRoot20;                // +0x20
};

struct RBLinks2
{
    u16 m_wLeft00;
    u16 m_wRight02;
};

struct TraceData5a9ca0
{
    PhysVec3 m_vecStart00;        // +0x00
    u32 m_nPad0C;
    PhysVec3 m_vecEnd10;          // +0x10
    u8 m_Pad1C[0x14];
    f32 m_flFraction30;           // +0x30
};

struct TraceRay5a9e30
{
    u8 m_Data00[0x50];            // +0x00
    u64 m_nZero50;                // +0x50
    u8 m_Pad58[0x08];
    s32 m_nMask60;                // +0x60
    s32 m_nExtra64;               // +0x64
};

struct IEngTrace18
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0;
    virtual void TraceRay18(void* pRay, u32 fMask, void* pFilter, void* pTrace) = 0; // +0x18
};

struct SurfPanel148Inner
{
    u8 m_Pad00[0x08];
    void* m_pObj08;               // +0x08
};

struct SurfPanel148Slot48
{
    SurfPanel148Inner* m_pInner00; // +0x00
    u8 m_Pad08[0x10];
    s32 m_nActive18;              // +0x18
    u8 m_Pad1C[0x14];
};
static_assert(sizeof(SurfPanel148Slot48) == 0x30, "SurfPanel148Slot48 size");

struct ISurfObj58
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0;
    virtual u32 GetFlags58() = 0; // +0x58
};

struct SurfObj58Full : ISurfObj58
{
    u8 m_Pad08[0xC4C];
    f32 m_flX_C54;                // +0xC54
    f32 m_flY_C58;                // +0xC58
};

struct SurfThis148
{
    u8 m_Pad00[0x110];
    s32 m_nIdx110;                // +0x110
};

struct WepInfo1AC8
{
    u8 m_Pad00[0xA99];
    char m_szA_A99[0x53];         // +0xA99
    s32 m_nA_AEC;                 // +0xAEC
    char m_szB_AF0[0x50];         // +0xAF0
    s32 m_nB_B40;                 // +0xB40
    u8 m_bFlag_B44;               // +0xB44
    u8 m_PadB45[0xF83];
};
static_assert(sizeof(WepInfo1AC8) == 0x1AC8, "WepInfo1AC8 size");

struct Out5affd0
{
    const char* m_pszA00;
    s32 m_nA08;
    u32 m_nPad0C;
    const char* m_pszB10;
    s32 m_nB18;
    u8 m_bFlag1C;
};

struct QhullVertexFull
{
    QhullVertexFull* m_pNext00;   // +0x00
    u8 m_Pad08[0x10];
    QhullSet2* m_pNeighbors18;    // +0x18
    u32 m_nPad20;
    u32 m_nFlags24;               // +0x24
};

struct QhullFacetFull
{
    void* m_pLink00;              // +0x00
    u8 m_Pad08[0x10];
    void* m_pNormal18;            // +0x18
    void* m_pCenter20;            // +0x20
    void* m_pMerge28;             // +0x28
    u64 m_nPad30;
    QhullFacetFull* m_pNext38;    // +0x38
    QhullSet2* m_pVerts40;        // +0x40
    QhullSet2* m_pRidges48;       // +0x48
    QhullSet2* m_pNeighbors50;    // +0x50
    QhullSet2* m_pOutside58;      // +0x58
    QhullSet2* m_pCoplanar60;     // +0x60
    s32 m_nVisitId68;             // +0x68
    u32 m_nId6C;                  // +0x6C
    u32 m_nFlags70;               // +0x70
};

struct CUtlBufCvar
{
    u8* m_pMem00;                 // +0x00
    u8 m_Pad08[0x18];
    s64 m_nPut20;                 // +0x20
    u8 m_nPad28;
    u8 m_nFlags29;                // +0x29
    u16 m_wPad2A;
    s32 m_nTabs2C;                // +0x2C
    u64 m_nPad30;
    s64 m_nOffset38;              // +0x38
};

struct CCvarPrintObj
{
    u8 m_Pad00[0x28];
    IConDisplayFunc** m_ppFuncs28; // +0x28
    u8 m_Pad30[0x10];
    s32 m_nFuncCount40;           // +0x40
    u8 m_Pad44[0x8C];
    CUtlBufCvar m_BufD0;          // +0xD0
};
static_assert(__builtin_offsetof(CCvarPrintObj, m_BufD0) == 0xD0, "m_BufD0");

struct Sub593410Obj
{
    u64 m_nPad00;
    const char* m_pszCur08;       // +0x08
    char m_szOut10[1];            // +0x10
};

struct IConCmdFind
{
    virtual void V0() = 0;
    virtual bool IsCommand08() = 0; // +0x08
};

struct IAnimProxyEnt
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0;
    virtual f32 GetFloat390() = 0; // +0x390
    virtual void Call398() = 0;    // +0x398
};

struct IAnimProxyUnk
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void V4() = 0; virtual void V5() = 0;
    virtual IAnimProxyEnt* Get30() = 0; // +0x30
};

struct IAnimProxyArg
{
    virtual void V0() = 0;
    virtual IAnimProxyUnk* Get08() = 0; // +0x08
};

struct IBlurSub70
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void V4() = 0; virtual void V5() = 0; virtual void V6() = 0; virtual void V7() = 0;
    virtual void V8() = 0; virtual void V9() = 0; virtual void VA() = 0; virtual void VB() = 0;
    virtual void VC() = 0; virtual void VD() = 0;
    virtual bool WantsBlur70() = 0; // +0x70
};

struct IBlurMgr30
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void V4() = 0; virtual void V5() = 0;
    virtual IBlurSub70* Get30() = 0; // +0x30
};

struct IFlags8890
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0;
    virtual void SetFlags88(u16 wFlags) = 0; // +0x88
    virtual u16 GetFlags90() = 0;            // +0x90
};

struct IEnt5bf020Sub
{
    virtual void V0() = 0;
    virtual void Call08(void* pArg) = 0; // +0x08
};

struct IEnt5bf020
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0; virtual void V3() = 0;
    virtual void* Get20() = 0; // +0x20
    u8 m_Pad08[0x1478];
    IEnt5bf020Sub* m_pSub1480; // +0x1480
};

struct Obj5bf020
{
    u8 m_Pad00[0x2240];
    u8* m_pSettings2240; // +0x2240
    u8 m_Pad2248[0xCF8];
    s32 m_hEnt2F40;      // +0x2F40
};

struct Obj5a9fb0
{
    u8 m_Pad00[0x98];
    u8 m_nFlags98;       // +0x98
    u8 m_Pad99[0x347];
    s32 m_nVal3E0;       // +0x3E0
    u8 m_Pad3E4[0x1E5C];
    u8* m_pSettings2240; // +0x2240
};

struct Obj5acf10
{
    u8 m_Pad00[0x16F4];
    s32 m_hEnt16F4;      // +0x16F4
};

struct Ent5acf10
{
    u8 m_Pad00[0x141C];
    f32 m_flA141C;       // +0x141C
    u8 m_Pad1420[0xE5C];
    s32 m_nIdx227C;      // +0x227C
    s32 m_nIdx2280;      // +0x2280
    u8 m_Pad2284[0x21C];
    f32 m_flB24A0;       // +0x24A0
};

struct IStickMode78
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0;
    virtual s32 GetMode78() = 0; // +0x78
};

struct PlaneObj54e940
{
    u8 m_Pad00[0x40];
    void* m_pA40;
    u64 m_nPad48;
    void** m_ppB50;
    void** m_ppC58;
    u8 m_Pad60[0xC0];
    PhysVec4 m_vecPlane120; // +0x120
};

struct IVTFPostProc
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0;
    virtual bool IsCubeMapF8() = 0; // +0xF8
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0;
    virtual void Call168(s32 nMip) = 0; // +0x168
    virtual void V2E() = 0;
    virtual void Call178() = 0; // +0x178
    virtual void Call180() = 0; // +0x180
    virtual void Call188() = 0; // +0x188
    virtual void Call190() = 0; // +0x190
    virtual void Call198() = 0; // +0x198
    virtual void Call1A0() = 0; // +0x1A0
    virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0;
    virtual void Call1F0() = 0; // +0x1F0
    u8 m_Pad08[0xFC];
    long m_nFlags104;             // +0x104
};

struct IDelObj08
{
    virtual void V0() = 0;
    virtual void Delete08(s32 flags) = 0; // +0x08
};

struct Obj54d7e0Sub
{
    u64 m_nPad00;
    void** m_ppPlanes08; // +0x08
};

struct Obj54d7e0
{
    IDelObj08* m_pDel00;  // +0x00
    u8 m_List08[0x10];    // +0x08
    u8 m_List18[0x08];    // +0x18
    void** m_ppItems20;   // +0x20
    u64 m_nPad28;
    s32 m_nCount30;       // +0x30
    u32 m_nPad34;
    void* m_pHash38;      // +0x38
    u64 m_nPad40;
    Obj54d7e0Sub* m_pSub48; // +0x48
};

struct ISupport5932c0
{
    virtual void GetSupport00(const PhysVec3* pDir, PhysVec3* pOut) = 0;
};

struct CompactTreeBuildNode
{
    u8 m_Pad00[0x10];
    s32 m_nA10;
    s32 m_nB14;
    s32 m_nC18;
    u32 m_nPad1C;
    s32 m_nD20;
    u8 m_bX24;
    u8 m_bY25;
    u8 m_bZ26;
    u8 m_bPad27;
    u8* m_pLedge28;
    CompactTreeBuildNode* m_pLeft30;
    CompactTreeBuildNode* m_pRight38;
};

struct CompactTreeOutNode
{
    s32 m_nRightOff00;
    s32 m_nLedgeOff04;
    s32 m_nA08;
    s32 m_nB0C;
    s32 m_nC10;
    s32 m_nD14;
    u8 m_bX18;
    u8 m_bY19;
    u8 m_bZ1A;
    u8 m_bPad1B;
};
static_assert(sizeof(CompactTreeOutNode) == 0x1C, "CompactTreeOutNode size");

struct CompactTreeSerializer
{
    u8 m_Pad00[0xA8];
    CompactTreeOutNode* m_pCurA8; // +0xA8
};

struct IConVarSetter
{
    virtual void V0() = 0;
    virtual void SetInt08(s32 nVal) = 0;         // +0x08
    virtual void SetFloat10(f32 flVal) = 0;      // +0x10
    virtual void SetStr18(const char* pVal) = 0; // +0x18
};

struct IConVarQueued
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0;
    virtual void V3() = 0; virtual void V4() = 0;
    virtual u32 GetFlags28() = 0; // +0x28
    u8 m_Pad08[0x38];
    u8 m_Setter40[8];             // +0x40
};

struct CCvarQueuedSet56
{
    IConVarQueued* m_pVar00; // +0x00
    s32 m_nType08;           // +0x08
    s32 m_nIntVal0C;         // +0x0C
    f32 m_flVal10;           // +0x10
    u32 m_nPad14;
    const char* m_pszStr18;  // +0x18
    u64 m_nPad20;
    u64 m_nPad28;
    u64 m_nStrLen30;         // +0x30
};
static_assert(sizeof(CCvarQueuedSet56) == 0x38, "CCvarQueuedSet56 size");

struct CCvarQueueProcObj
{
    u8 m_Pad00[0x130];
    CCvarQueuedSet56* m_pItems130; // +0x130
    u8 m_Pad138[0x10];
    s32 m_nCount148;               // +0x148
    u32 m_nPad14C;
    u8 m_bProcessing150;           // +0x150
};

struct SurfDrawStrObj
{
    u8 m_Pad00[0x3F];
    u8 m_bAlpha3F;                 // +0x3F
    s32 m_nTextX40;                // +0x40
    s32 m_nTextY44;                // +0x44
    u8 m_Pad48[0x100E0];
    s32 m_nBatchCount10128;        // +0x10128
};

struct RBNode24
{
    s32 m_nLeft00;
    s32 m_nRight04;
    s32 m_nParent08;
    s32 m_nColor0C;
    u64 m_nData10;
};
static_assert(sizeof(RBNode24) == 0x18, "RBNode24 size");

struct RBTree24
{
    u64 m_nPad00;
    RBNode24* m_pNodes08;          // +0x08
    u8 m_Pad10[0x10];
    s32 m_nRoot20;                 // +0x20
};

struct ColorCorrAsyncGlobal
{
    u64 m_nMgr00;
    Sub5abfb0Slot16 m_Slots08[32];
};

extern "C" {
    extern ColorCorrAsyncGlobal g_ColorCorrAsync;
    extern PhysEntListEntry32 g_PhysEntList[1];

    // Batch 3 externals
    extern u8 g_Buf5a95c0[16];
    extern u8 g_Buf5a95f0[16];
    extern u8 g_Buf5a9590[16];
    extern IVirt5b94a0* g_pVirt5b94a0;
    void* Phys2_Sub556a10(void* a, void* b, void* c);
    void* Phys2_Sub555970(void* pThis);
    extern s32 g_nScissor0;
    extern s32 g_nScissor1;
    extern s32 g_nScissor2;
    extern s32 g_nScissor3;
    void* Phys2_CPhysColl_vfunc2(void* pThis, void* a, s32 b, CollParams24* pParams);
    extern ImageFmtInfo16 g_ImageFmtInfo[1];
    extern u32 g_Arr561a70[0x1C];
    extern PackedKind24 g_PackedKindInfo[7];
    extern u8 g_SndDict5be010[8];
    u16* Phys2_DictFind480190(void* pDict, u16* pOut, const char* pszName);
    void Phys2_DictInsert480280(void* pDict, u16* pOut, const char* pszName);
    extern u32 g_Crc32Table[256];
    extern StrEntry3EF8 g_Arr5bd6a0[1];
    extern u8 g_bFlag5bd6a0;
    void Phys2_Sub6e8b00(s32 nIdx, const char* pszName);
    extern f64* g_pQhullFirstPt;
    extern s32 g_nQhullHullDim;
    extern s32 g_nQhullMaxShort;
    extern s32 g_nQhullCntShort;
    extern s32* g_pQhullSizeTable;
    extern void** g_ppQhullFreeList;
    void Phys2_QhullFree(void* p);
    extern HashTable5ace40 g_HashTable5ace40;
    u64* Phys2_LocalPrintfOpts();
    s32 Phys2_StdioCommonVsprintf(u64 opts, char* buf, u64 count, const char* fmt, void* loc, char* ap);
    extern u32 g_nOff5affd0_0;
    extern u32 g_nOff5affd0_1;
    extern u32 g_nOff5affd0_2;
    extern u32 g_nOff5affd0_3;
    extern u32 g_nOff5affd0_4;
    extern WepInfo1AC8* g_pWepInfoArr;
    extern QhullVertexFull* g_pQhullNewVertList;
    extern QhullFacetFull* g_pQhullNewFacetList;
    extern QhullFacetFull* g_pQhullVisibleList;
    extern s32 g_nQhullNumVisible;
    extern s32 g_nQhullNewListFlag;
    extern s32 g_nQhullStatNewVertTot;
    extern s32 g_nQhullStatNewVertMax;
    extern s32 g_nQhullStatNewFacetTot;
    extern s32 g_nQhullStatNewFacetMax;
    extern s32 g_nQhullVisitId;
    extern s32 g_nQhullStatFlag;
    extern s32 g_nQhullStatTot57b550;
    extern s32 g_nQhullStatCnt57b550;
    extern s32 g_nQhullStatMax57b550;
    void Phys2_QhullSub57b670(QhullVertexFull* pV, QhullFacetFull* pF, QhullSet2** ppSet);
    extern QhullFacetFull* g_pQhullFacetTail;
    extern QhullFacetFull* g_pQhullFacetMerge;
    extern s32 g_nQhullNormalSize;
    extern s32 g_nQhullCenterSize;
    extern s32 g_nQhullKeepArea;
    void Phys2_QhullRemoveFacet(QhullFacetFull* pF);
    void Phys2_QhullSetFree(QhullSet2** ppSet);
    void Phys2_CUtlBufPutTabs(CUtlBufCvar* pBuf);
    void Phys2_CUtlBufPutChar(CUtlBufCvar* pBuf, u8 ch);
    void Phys2_CUtlBufPut(CUtlBufCvar* pBuf, const void* pData, u64 nLen);
    const char* Phys2_ParseTok328120(const char* pCur, char* pOut, s32 nMax);
    char* Phys2_Strlwr(char* s);
    extern char g_szOpenBrace[2];
    extern char g_szCloseBrace[2];

    extern u8 g_SurfObj38[8];
    extern u8 g_bSurfCursorFlag;
    extern IVirtual60Cursor* g_pSurfCursorObj;
    extern u8 g_bSurfCursorActive;
    extern void* g_pSurfCursorHandle;

    extern u8 g_ChlObj[8];
    extern u32 g_Cvar5444d0Flags;
    extern Cvar5444d0Obj* g_pCvar5444d0;
    extern void (__fastcall* g_pfn5444d0)(const char* a, const char* b);

    extern s32 g_nChl5Count;
    extern void** g_ppChl5Items;
    void Phys2_Sub3cc3b0(void* pItem);

    extern QhullStatBlock g_QhullStats;
    u32 Phys2_MurmurHash2(const char* pStr, u64 nLen, u32 nSeed);
    extern u8 g_EventCtorData[8];
    u8* Phys2_EventFindOrInsert(void* pTable, u32 nHash, void** ppCtor);

    extern s32 g_nChl39Count;
    extern Sub5bb210Item** g_ppChl39Items;
    extern char g_szChl39Fallback[8];

    extern u8 g_AsyncMgr5abfb0[8];
    extern Sub5abfb0Slot16 g_AsyncSlots5abfb0[1];
    s32 Phys2_PollAsync5aae20(void* pMgr, void* pHandle);
    void Phys2_Log5abfb0(const char* pszMsg);

    extern IMaterialSys120* g_pMatSys120;
    extern IEngineClient1C8* g_pEngClient1C8;
    extern IVirtual60WinSize* g_pWinSize60;

    extern s32 (__fastcall* g_pfnInitializeCriticalSectionAndSpinCount)(void* pCs, u32 nSpin);
    extern void (__fastcall* g_pfnDeleteCriticalSection)(void* pCs);
    extern s32 (__fastcall* g_pfnPeekNamedPipe)(void* hPipe, void* pBuf, u32 nBufSize, u32* pRead, u32* pAvail, u32* pLeft);
    extern u32 (__fastcall* g_pfnTimeBeginPeriod)(u32 uPeriod);
    extern void (__fastcall* g_pfnSleep)(u32 dwMs);
    void Phys2_Fn1f9930();
    void Phys2_Fn47f000();

    // Batch 2 externals
    extern f32 g_flIVPToHLScale;
    extern f32 g_flHLToIVPScale;
    s32 Phys2_RandGen59ffd0(void* pThis);

    void Phys2_PackedParse595b50(void* pThis, void* pDst, void* pArg2, void* pArg3, IPackedInit08* pInit);
    extern u8 g_PackedVTable_596580[8];

    void Phys2_GrowVec5897a0(PhysVecPtrList* pList);
    void Phys2_EventClearAll(void* pPool);
    void Phys2_EventFreePool(void* pPool);
    extern void (__fastcall* g_pfnEventLeakWarn)(const char* pszMsg);
    extern u8 g_VTable_CEventSystem[8];
    extern u8 g_VTable_CEventSystemBase[8];

    s32 Phys2_Stricmp466d30(const char* a, const char* b);
    void Phys2_AnimProxy_vfunc1(CAnimateSpecTexObj* pThis, void* pArg);

    extern QhullSet2* g_pQhullOtherPts2;
    extern s32 g_nQhullNumPts2;
    extern QhullVertexLink* g_pQhullVertList2;
    s32 Phys2_QhullSetSize(QhullSet2* pSet);
    QhullSet2* Phys2_QhullSetNew(s32 nSize);
    void Phys2_QhullSetZero(QhullSet2* pSet, s32 unused, s32 nCount);
    void Phys2_QhullPointAdd(QhullSet2* pSet, void* pPt, QhullVertexLink* pVert);

    s32 Phys2_CCvarQueuedAdd(void* pQueue);
    void Phys2_UtlStrSet(void* pDst, const char* pSrc, u64 nLen);
    u16 Phys2_FontMapFind(void* pMap, s32* pKey);
    extern IEngineSnd218* g_pEngSnd218;
    void Phys2_DictPurge480600(void* pDict);

    VTFResourceEntry2* Phys2_VTFFindRes(VTFObj2* pThis, u32 nTag);
    s32 Phys2_ImgGetMemReq(s32 w, s32 h, s32 d, s32 mips, s32 fmt, void* unused);

    extern u32 g_nOff5ad580;
    void Phys2_FallbackPos869640(Sub5ad580Player* pPlayer, PhysVec3* pOut);
    Sub5ad760Weapon* Phys2_GetActiveWeapon(Sub5ad760Player* pPlayer);

    char* Phys2_RpakStrCopy(const char* pName);
    void Phys2_RpakAppendExt(const char* pExt);
    u64 Phys2_HashAligned46cd60(const char* pStr);
    u64 Phys2_HashUnaligned46cd70(const char* pStr);
    void* Phys2_RpakLoad442170(u64 nHash);
    void Phys2_Error464c60(const char* pszFmt, ...);

    void Phys2_MatSurf_vfunc43(CMatSurfObj2* pThis, s32 nTexId);
    bool Phys2_ClipQuad53b900(PhysVec4* pA, PhysVec4* pB, PhysVec4* pSrcA, PhysVec4* pSrcB);
    void Phys2_MatSurf_vfunc37(CMatSurfObj2* pThis);
    void Phys2_DrawBatch5409a0(CMatSurfObj2* pThis, s32 nQuads, void* pBuf, u32* pColor);
    void Phys2_MatSurf_546f40(CMatSurfObj2* pThis, s32 a, s32 b, s32 c, s32 d, bool e);

    extern IMdlSys68* g_pMdlSys68;
    void* Phys2_Sub745ef0(void* pMdl, s32 a, s32 b);
    extern IEngineClient1C8* g_pMatSys378;

    u16 Phys2_AimAllocNode(void* pList);
    void Phys2_AimUnlinkNode(void* pList, u16 wIdx);

    void Phys2_ColorCorrRemoveSlot(ColorCorrectionMgrObj* pThis, s32 nSlot);
    void Phys2_ColorCorrRemoveHandle(ColorCorrectionMgrObj* pThis, void* pHandle);
    extern u8 g_bTimePeriodSet;

    extern char g_sz5a9980Buf[128];
    char* Phys2_Strncpy(char* pDst, const char* pSrc, u64 nCount);

    extern s32 g_nQhullDelVertStat;
    extern s32 g_nQhullTraceLvl;
    extern void* g_pQhullLog;
    extern QhullSet2* g_pQhullDelVerts;
    void Phys2_QhullFprintf(void* pFile, const char* pszFmt, ...);
    void Phys2_QhullSetDel(void* pSet, void* pElem);
    void Phys2_QhullSetLarger(QhullSet2** ppSet);
    void Phys2_QhullPrintSet(void* pFile, const char* pszTitle, void* pSet);

    void Phys2_IVP_VHash_Rehash(IVP_VHashObj2* pThis, s32 nNewSize);
    PhysRBNode12* Phys2_RBNodeAt(void* pTree, s32 idx);

    u32 Phys2_HashStrCaseless(const char* pszStr);
    void Phys2_CTSListUnlink10(void* pList, CCvarHashEntry2* pEntry);

    // Batch 4 externals
    bool Phys2_PoolCheck59ad20(void* pThis, void* pNode, void* pPool);
    bool Phys2_PoolCheck2a0980(void* pThis, void* pNode, void* pPool);
    s32 Phys2_Sprintf(char* buf, const char* fmt, ...);
    void Phys2_WalkCompact58b5a0(void* pThis, PhysCompactWalkCtx2* pCtx, PhysCompactNode28* pNode);
    extern s32 g_nQhullCheck55a8b0_A;
    extern s32 g_nQhullCheck55a8b0_B;
    extern s32 g_nQhullCheck55a8b0_C;
    extern f64 g_flQhullCheck55a8b0_D;
    extern u8 g_QhullJmpBuf[8];
    __declspec(noreturn) void Phys2_Longjmp(void* pBuf, s32 val);
    extern void (__fastcall* g_pfnEnterCriticalSection)(void* pCs);
    extern void (__fastcall* g_pfnLeaveCriticalSection)(void* pCs);
    s32 Phys2_CrcHash589870(void* pThis, const void* pKey);
    extern IVirt5b9410* g_pVirt5b9410;
    void Phys2_Sub5a87a0(Aabb5a8720* pThis, PhysVec3* pMid, PhysVec3* pOut);
    s32 Phys2_VTFComputeMipSize(VTFSizeObj* pThis, s32 nStartMip, s32 nFmt);
    extern s32 g_nQhullCntAlloc;
    void* Phys2_QhullMemAlloc(s32 nBytes);
    extern s32 g_nQhullRidgeCount;
    extern u32 g_nQhullNextRidgeId;
    void Phys2_QhullPrintErr(const char* pszFmt, ...);
    void Phys2_InitRay229510(void* pRay, const PhysVec3* pStart, const PhysVec3* pEnd, const PhysVec3* pMins, const PhysVec3* pMaxs, const PhysVec3* pScale);
    extern IEngTrace18* g_pEngTrace18;
    extern u8* g_pCvarDebugTrace;
    void Phys2_DebugDrawTrace(void* pTrace, const PhysVec3* pEnd);
    extern u8* g_pCvarDebugTraceTime;
    void Phys2_DebugLine(const PhysVec3* pA, const PhysVec3* pB, s32 r, s32 g, s32 b, f32 flTime);
    void Phys2_DebugBox(void* pTrace, f32 flSize, s32 r, s32 g, s32 b, s32 a, bool bDepth, f32 flTime);
    RBLinks2* Phys2_RBLinks54c540(RBTree16* pThis, u16 wIdx);
    RBLinks2* Phys2_RBLinks59dff0(RBTree16* pThis, u16 wIdx);
    extern SurfPanel148Slot48* g_pSurfSlots148;

    // Batch 5 externals
    void* Phys2_CCvarHashFind(void* pBuckets, const char* pszName);
    extern IBlurMgr30* g_pBlurMgr30;
    s32 Phys2_StdioCommonVfprintf(u64 opts, void* pStream, const char* fmt, void* loc, char* ap);
    extern u32 g_nOff5a9fb0_A;
    extern u32 g_nOff5a9fb0_B;
    extern u32 g_nOff5bf020;
    extern u8* g_pCvar5acf10_A;
    extern u8* g_pCvar5acf10_Arr[1];
    extern u8* g_pCvar5acf10_Fallback;
    f32 Phys2_Sqrtf(f32 x);
    extern u8* g_pCvar5ad0f0_A;
    extern u8* g_pCvar5ad0f0_B;
    extern IStickMode78* g_pStickMode78;
    void Phys2_CrossPlane589bf0(PhysVec4* pOut, void* a, void* b, void* c);
    extern s32 g_nQhullStat579460;
    void* Phys2_QhullSetDelSorted(QhullSet2* pSet, void* pElem);
    void Phys2_QhullPrintVerts5713a0(void* pFile, const char* pszTitle, void* pVerts);
    void Phys2_Sub71cd00();
    extern void* g_pFnRpakErrCb;
    void Phys2_Fn1b3280();
    extern void* g_pCamoSkinsRpak;
    void Phys2_Warning1eaf50(s32 nLevel, const char* pszFmt, ...);
    bool Phys2_Sub7a0760();
    void* Phys2_Sub72c760();
    bool Phys2_CParticleMgr_Init(void* pMgr);
    void Phys2_Subfb2f10();
    void Phys2_Sub54d8c0(void* pList);
    void Phys2_Sub589950(void* pHash);
    void Phys2_OperatorDelete(void* pMem, u64 nBytes);
    void Phys2_Sub591c10(void* pSupp, void* pLedge, u8 nFlag);
    void Phys2_CCvarQueuePurge(void* pQueue);
    void Phys2_MatSurf_vfunc91(void* pThis, s32 nFont, s32 ch, s32* pA, s32* pB, s32* pC);
    bool Phys2_MatSurf_vfunc134(void* pThis, u16 wCh, SurfDrawCharParam* pOut);
}

static __forceinline s32 Phys2_VsnprintfImpl(char* buf, u64 count, const char* fmt, va_list ap)
{
    return Phys2_StdioCommonVsprintf(*Phys2_LocalPrintfOpts() | 1, buf, count, fmt, nullptr, ap);
}

// ---------------------------------------------------------------------------
// Already Matched in Batch 1 (6 functions)
// ---------------------------------------------------------------------------

// @decomp va=0x1405499b0 symbol=CMatSystemSurface_vfunc176 status=cleaned name=CMatSystemSurface::vfunc_176 subsys=physics
extern "C" DECOMP_NOINLINE void* CMatSystemSurface_vfunc176()
{
    IVirtual38* pRes = ((IVirtual38*)g_SurfObj38)->Get38();
    if (!pRes)
        return nullptr;
    return pRes->Get38();
}

// @decomp va=0x1405444d0 symbol=CMatSystemSurface_vfunc162 status=cleaned name=CMatSystemSurface::vfunc_162 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc162()
{
    const char* pszVal;
    if (g_Cvar5444d0Flags & 0x1000)
    {
        pszVal = "FCVAR_NEVER_AS_STRING";
    }
    else
    {
        pszVal = g_pCvar5444d0->m_pszVal58;
        if (!pszVal)
            pszVal = "";
    }
    g_pfn5444d0(pszVal, pszVal);
}

// @decomp va=0x1405bade0 symbol=CHLClient_vfunc74 status=cleaned name=CHLClient::vfunc_74 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_vfunc74(void* pThis, f32 flVal)
{
    (void)pThis;
    ((IVirtualChl*)g_ChlObj)->CallA8();
    ((IVirtualChl*)g_ChlObj)->CallB0(flVal);
}

// @decomp va=0x1405ba310 symbol=CHLClient_vfunc5 status=cleaned name=CHLClient::vfunc_5 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_vfunc5()
{
    s32 count = g_nChl5Count;
    for (s32 i = 0; i < count; ++i)
        Phys2_Sub3cc3b0(g_ppChl5Items[i]);
}

// @decomp va=0x1405ab8d0 symbol=Phys2_Sub5ab8d0 status=cleaned name=Phys2_Sub5ab8d0 subsys=physics
extern "C" DECOMP_NOINLINE void Phys2_Sub5ab8d0(Sub5ab8d0Obj* pThis, u32 nKey, f32 flVal)
{
    if (nKey + 0x6000000u <= 0xFFFFFFu)
    {
        pThis->m_pEntries00[*pThis->m_pCount08].m_nKey = nKey;
        pThis->m_pEntries00[*pThis->m_pCount08].m_flVal = flVal;
        ++(*pThis->m_pCount08);
    }
    else
    {
        (*pThis->m_ppFallback10)->Call560(nKey, flVal);
    }
}

// @decomp va=0x1405bb210 symbol=CHLClient_vfunc39 status=cleaned name=CHLClient::vfunc_39 subsys=physics
extern "C" DECOMP_NOINLINE const char* CHLClient_vfunc39(void* pThis, s32 nId)
{
    (void)pThis;
    s64 count = g_nChl39Count;
    if (count > 0)
    {
        Sub5bb210Item** ppItems = g_ppChl39Items;
        for (s64 i = 0; i < count; ++i)
        {
            Sub5bb210Item* pItem = ppItems[i];
            if (pItem->m_nIdAC0 == nId && pItem->m_pSubAC8)
                return pItem->m_pSubAC8->GetNameC0();
        }
    }
    return g_szChl39Fallback;
}

// ---------------------------------------------------------------------------
// Batch 1 Near-Matches Fixed
// ---------------------------------------------------------------------------

// @decomp va=0x14059e780 symbol=CProcessPipeRead_GetNumBytesAvailable status=cleaned name=CProcessPipeRead::GetNumBytesAvailable subsys=physics
extern "C" DECOMP_NOINLINE s64 CProcessPipeRead_GetNumBytesAvailable(PipeReadObj2* pThis)
{
    u64 nAvail = 0;
    void* hPipe = pThis->m_hPipe10;
    if (hPipe != (void*)-1)
    {
        u32 nTmp = 0;
        if (g_pfnPeekNamedPipe(hPipe, nullptr, 0, nullptr, &nTmp, nullptr))
            nAvail = nTmp;
    }
    return pThis->m_nBuffered38 + (s64)nAvail;
}

// @decomp va=0x140545020 symbol=CMatSystemSurface_vfunc135 status=cleaned name=CMatSystemSurface::vfunc_135 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc135(CMatSurfObj2* pThis, SurfDrawCharParam* pParam)
{
    if (!pParam->m_bDraw2E)
        return;
    s32 x = pParam->m_nX00;
    Phys2_MatSurf_vfunc43(pThis, pParam->m_nTexture10);
    bool bDraw = true;
    if (pParam->m_bHasQuad2F)
    {
        PhysVec4 v[2];
        v[0] = pParam->m_pVerts08[0];
        v[1] = pParam->m_pVerts08[1];
        bDraw = Phys2_ClipQuad53b900(&v[0], &v[1], &pParam->m_pVerts08[0], &pParam->m_pVerts08[1]);
    }
    if (bDraw)
    {
        pThis->m_nBatchCount10128 += 2;
        if (pThis->m_nBatchCount10128 >= 0xFFE)
            Phys2_MatSurf_vfunc37(pThis);
    }
    s32 nX = pParam->m_nAdvB1C + pParam->m_nAdvA18;
    s32 nY = pParam->m_nY04;
    pThis->m_nTextX40 = nX + x;
    pThis->m_nTextY44 = nY;
}

// @decomp va=0x1405aa790 symbol=CColorCorrectionMgr_LevelShutdownPostEntity status=cleaned name=CColorCorrectionMgr::LevelShutdownPostEntity subsys=physics
extern "C" DECOMP_NOINLINE void CColorCorrectionMgr_LevelShutdownPostEntity(ColorCorrectionMgrObj* pThis)
{
    pThis->m_nState210 = (u64)-1;
    pThis->m_nState218 = (u32)-1;
    for (s32 i = 0; i < 32; ++i)
    {
        if (pThis->m_Slots08[i].m_bActive0D && pThis->m_Slots08[i].m_pHandle00)
            Phys2_ColorCorrRemoveSlot(pThis, i);
    }
    if (pThis->m_pHandle220)
        Phys2_ColorCorrRemoveHandle(pThis, pThis->m_pHandle220);
    pThis->m_pHandle220 = nullptr;
    if (pThis->m_pHandle228)
        Phys2_ColorCorrRemoveHandle(pThis, pThis->m_pHandle228);
    pThis->m_pHandle228 = nullptr;
}

// @decomp va=0x14059a980 symbol=Phys2_RBNextInorder status=cleaned name=Phys2_RBNextInorder subsys=physics
extern "C" DECOMP_NOINLINE s32 Phys2_RBNextInorder(void* pTree, s32 nIdx)
{
    s32 right = Phys2_RBNodeAt(pTree, nIdx)->m_nRight04;
    PhysRBNode12* pNode = Phys2_RBNodeAt(pTree, nIdx);
    if (right != -1)
    {
        s32 cur = pNode->m_nRight04;
        while (Phys2_RBNodeAt(pTree, cur)->m_nLeft00 != -1)
            cur = Phys2_RBNodeAt(pTree, cur)->m_nLeft00;
        return cur;
    }
    s32 parent = pNode->m_nParent08;
    while (Phys2_RBNodeAt(pTree, Phys2_RBNodeAt(pTree, nIdx)->m_nParent08)->m_nRight04 == nIdx)
    {
        nIdx = parent;
        if (parent == -1)
            break;
        parent = Phys2_RBNodeAt(pTree, parent)->m_nParent08;
    }
    return parent;
}

// ---------------------------------------------------------------------------
// Batch 3: High-Yield Physics / Surface / VTF / Cvar / Qhull / IVP Functions
// ---------------------------------------------------------------------------

// @decomp va=0x1405ace40 symbol=Phys2_HashLookup5ace40 status=cleaned name=Phys2_HashLookup5ace40 subsys=physics
extern "C" DECOMP_NOINLINE u64* Phys2_HashLookup5ace40(Obj5ace40* pObj, u64* pOut)
{
    u64 key = pObj->m_nKeyD70;
    u32 idx = (u32)key & 0x3FFFFu;
    HashVal5ace40* pFound;
    for (;;)
    {
        u64 k = g_HashTable5ace40.m_Entries[idx].m_nKey00;
        if (k == key)
        {
            pFound = g_HashTable5ace40.m_Entries[idx].m_pVal10;
            break;
        }
        if (k == 0)
        {
            pFound = nullptr;
            break;
        }
        idx = (idx + 1) & 0x3FFFFu;
    }
    *pOut = pFound->m_nVal10;
    return pOut;
}

// @decomp va=0x1405894f0 symbol=Phys2_VPrintfLog status=cleaned name=Phys2_VPrintfLog subsys=physics
extern "C" DECOMP_NOINLINE void Phys2_VPrintfLog(IVirtLog00* pThis, s32 nLevel, const char* pszFmt, ...)
{
    char buf[4096];
    va_list ap;
    va_start(ap, pszFmt);
    Phys2_VsnprintfImpl(buf, (u64)-1, pszFmt, ap);
    va_end(ap);
    pThis->Log00(nLevel, buf);
}

// @decomp va=0x1405a8720 symbol=Phys2_AabbCenter5a8720 status=cleaned name=Phys2_AabbCenter5a8720 subsys=physics
extern "C" DECOMP_NOINLINE PhysVec3* Phys2_AabbCenter5a8720(Aabb5a8720* pThis, PhysVec3* pOut)
{
    PhysVec3 mid;
    mid.x = (pThis->m_vecMaxs1C.x - pThis->m_vecMins10.x) * 0.5f + pThis->m_vecMins10.x;
    mid.y = (pThis->m_vecMaxs1C.y - pThis->m_vecMins10.y) * 0.5f + pThis->m_vecMins10.y;
    mid.z = (pThis->m_vecMaxs1C.z - pThis->m_vecMins10.z) * 0.5f + pThis->m_vecMins10.z;
    Phys2_Sub5a87a0(pThis, &mid, pOut);
    return pOut;
}

#pragma float_control(precise, on, push)
// @decomp va=0x1405a80a0 symbol=Phys2_SmoothStepRemap status=cleaned name=Phys2_SmoothStepRemap subsys=physics
extern "C" DECOMP_NOINLINE f32 Phys2_SmoothStepRemap(f32 flVal, f32 flA, f32 flB, f32 flC, f32 flD)
{
    if (flA == flB)
        return (flVal >= flB) ? flD : flC;
    f32 t = (flVal - flA) / (flB - flA);
    if (t < 0.0f)
        t = 0.0f;
    else if (t > 1.0f)
        t = 1.0f;
    return (3.0f - (t + t)) * (t * t) * (flD - flC) + flC;
}
#pragma float_control(pop)

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Batch 5 Matched Functions
// ---------------------------------------------------------------------------

// @decomp va=0x1405489c0 symbol=CMatSystemSurface_vfunc81 status=cleaned name=CMatSystemSurface::vfunc_81 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc81(Surf5489c0Obj* pThis)
{
    void* pCursor = pThis->m_pCursor118;
    g_bSurfCursorActive = 0;
    if (g_bSurfCursorFlag)
        g_pSurfCursorObj->Call60(pCursor, g_pSurfCursorHandle);
    else
        g_pSurfCursorObj->Call60(pCursor, nullptr);
}

// @decomp va=0x140548a00 symbol=CMatSystemSurface_vfunc82 status=cleaned name=CMatSystemSurface::vfunc_82 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc82(Surf5489c0Obj* pThis)
{
    void* pCursor = pThis->m_pCursor118;
    g_bSurfCursorActive = 1;
    if (g_bSurfCursorFlag)
        g_pSurfCursorObj->Call60(pCursor, g_pSurfCursorHandle);
    else
        g_pSurfCursorObj->Call60(pCursor, nullptr);
}

// @decomp va=0x1405b9bb0 symbol=Phys2_GetLCDScreenEffect status=cleaned name=GetLCDScreenEffect subsys=physics
extern "C" DECOMP_NOINLINE void* Phys2_GetLCDScreenEffect(const char* pszName)
{
    char* pStr = Phys2_RpakStrCopy(pszName);
    Phys2_RpakAppendExt(".rpak");
    for (char* p = pStr; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            *p = '\\';
    }
    u64 nHash = (((u64)pStr & 3) ? Phys2_HashUnaligned46cd70 : Phys2_HashAligned46cd60)(pStr);
    void* pAsset;
    if (!nHash)
        pAsset = nullptr;
    else
        pAsset = Phys2_RpakLoad442170(nHash);
    if (!pAsset)
        Phys2_Error464c60("Unable to load turret LCD asset '%s'", pStr);
    return pAsset;
}

// @decomp va=0x1405b9c50 symbol=Phys2_GetRUIAsset status=cleaned name=GetRUIAsset subsys=physics
extern "C" DECOMP_NOINLINE void* Phys2_GetRUIAsset(const char* pszName)
{
    char* pStr = Phys2_RpakStrCopy(pszName);
    Phys2_RpakAppendExt(".rpak");
    for (char* p = pStr; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            *p = '\\';
    }
    u64 nHash = (((u64)pStr & 3) ? Phys2_HashUnaligned46cd70 : Phys2_HashAligned46cd60)(pStr);
    void* pAsset;
    if (!nHash)
        pAsset = nullptr;
    else
        pAsset = Phys2_RpakLoad442170(nHash);
    if (!pAsset)
        Phys2_Error464c60("Unable to load RUI asset '%s'", pStr);
    return pAsset;
}

#pragma float_control(precise, on, push)
// @decomp va=0x14054e940 symbol=Phys2_NormalizePlane54e940 status=cleaned name=Phys2_NormalizePlane54e940 subsys=physics
extern "C" DECOMP_NOINLINE void Phys2_NormalizePlane54e940(PlaneObj54e940* pThis)
{
    PhysVec4* pPl = &pThis->m_vecPlane120;
    Phys2_CrossPlane589bf0(pPl, pThis->m_pA40, *pThis->m_ppC58, *pThis->m_ppB50);
    PhysVec4 normal;
    normal.y = pPl->y;
    normal.x = pPl->x;
    normal.z = pPl->z;
    float inv = 1.0f / Phys2_Sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    normal.x *= inv;
    normal.y *= inv;
    normal.z *= inv;
    pPl->x = normal.x;
    pPl->y = normal.y;
    pPl->w *= inv;
    pPl->z = normal.z;
}
#pragma float_control(pop)

// @decomp va=0x140544c20 symbol=CMatSystemSurface_vfunc155 status=cleaned name=CMatSystemSurface::vfunc_155 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc155(SurfDrawStrObj* pThis, const u16* pStr)
{
    if (!pThis->m_bAlpha3F)
        return;
    for (u16 ch = *pStr; ch != 0; ch = *pStr)
    {
        ++pStr;
        if (pThis->m_bAlpha3F)
        {
            SurfDrawCharParam param;
            *(s32*)((u8*)&param + 0x28) = 0;
            if (Phys2_MatSurf_vfunc134(pThis, ch, &param) && param.m_bDraw2E)
            {
                s32 x = param.m_nX00;
                Phys2_MatSurf_vfunc43((CMatSurfObj2*)pThis, param.m_nTexture10);
                bool bDraw = true;
                if (param.m_bHasQuad2F)
                {
                    PhysVec4 v[2];
                    v[0] = param.m_pVerts08[0];
                    v[1] = param.m_pVerts08[1];
                    bDraw = Phys2_ClipQuad53b900(&v[0], &v[1], &param.m_pVerts08[0], &param.m_pVerts08[1]);
                }
                if (bDraw)
                {
                    pThis->m_nBatchCount10128 += 2;
                    if (pThis->m_nBatchCount10128 >= 0xFFE)
                        Phys2_MatSurf_vfunc37((CMatSurfObj2*)pThis);
                }
                s32 nX = param.m_nAdvA18 + param.m_nAdvB1C;
                s32 nY = param.m_nY04;
                pThis->m_nTextX40 = nX + x;
                pThis->m_nTextY44 = nY;
            }
        }
    }
}


// ---------------------------------------------------------------------------
// Batch 6 Matched Functions
// ---------------------------------------------------------------------------

struct B6_IMemAlloc
{
    virtual void V00() = 0;
    virtual void* Alloc08(u64 nSize) = 0;
    virtual void V10() = 0;
    virtual void V18() = 0;
    virtual void V20() = 0;
    virtual void Free28(void* pMem) = 0;
    virtual u64 GetSize30(void* pMem) = 0;
};

struct B6_Obj553930
{
    u64 m_nPad00;
    void* m_pBuf08;
};

extern "C" {
extern B6_IMemAlloc* g_pB6MemAlloc;
B6_IMemAlloc* B6_CreateGlobalMemAlloc();
}

static __forceinline B6_IMemAlloc* B6_GetMemAlloc()
{
    B6_IMemAlloc* p = g_pB6MemAlloc;
    if (!p)
    {
        p = B6_CreateGlobalMemAlloc();
        g_pB6MemAlloc = p;
    }
    return p;
}

// @decomp va=0x140553930 symbol=Phys2_AllocPtrs553930 status=cleaned name=Phys2_AllocPtrs553930 subsys=physics
extern "C" DECOMP_NOINLINE B6_Obj553930* Phys2_AllocPtrs553930(B6_Obj553930* pThis, u32 nCount)
{
    pThis->m_pBuf08 = B6_GetMemAlloc()->Alloc08(nCount * 8);
    return pThis;
}

// ---------------------------------------------------------------------------
// Batch 7: SurfaceProps, RB-Tree, QHull, IVP & Client Helpers
// ---------------------------------------------------------------------------

struct B7_SurfPropEntry120
{
    u8 m_Pad00[0x10];
    u16 m_wNameSym10;                       // +0x10
    u16 m_wPad12;
    u32 m_nProp14;                          // +0x14
    u32 m_nProp18;                          // +0x18
    u32 m_nProp1C;                          // +0x1C
    u32 m_nProp20;                          // +0x20
    u32 m_nProp24;                          // +0x24
    u8 m_Pad28[0x50];
};
static_assert(sizeof(B7_SurfPropEntry120) == 0x78, "B7_SurfPropEntry120");

struct B7_SurfProp5
{
    u32 a, b, c, d, e;
};

struct B7_CPhysicsSurfaceProps
{
    void* m_pVtable00;
    u8 m_SymTbl08[0x68];                    // +0x08
    B7_SurfPropEntry120* m_pData70;         // +0x70
    u8 m_Pad78[0x10];
    s32 m_nCount88;                         // +0x88
    u8 m_Pad8C[0x140];
    s32 m_nShadowIdx1CC;                    // +0x1CC
};
static_assert(__builtin_offsetof(B7_CPhysicsSurfaceProps, m_nShadowIdx1CC) == 0x1CC, "m_nShadowIdx1CC");

struct B7_Surf171Entry20
{
    u8 m_Pad00[0x0C];
    s32 m_nVal0C;
    s32 m_nVal10;
};
static_assert(sizeof(B7_Surf171Entry20) == 0x14, "B7_Surf171Entry20");

struct B7_Surf171Obj
{
    u8 m_Pad00[0x10298];
    u64 m_nMap10298;                        // +0x10298
    B7_Surf171Entry20* m_pNodes102A0;       // +0x102A0
};

struct B7_CvarHashNode
{
    u8 m_Pad00[0x18];
    B7_CvarHashNode* m_pNext18;             // +0x18
};

struct B7_CvarHashTable
{
    B7_CvarHashNode** m_ppBuckets00;        // +0x00
    u8 m_Pad08[0x10];
    s32 m_nBucketCount18;                   // +0x18
};

struct B7_CvarIterPair
{
    s32 m_nBucket;
    u32 m_nPad;
    B7_CvarHashNode* m_pNode;
};

struct B7_CvarIterObj
{
    u8 m_Pad00[0x10];
    B7_CvarHashTable* m_pHash10;            // +0x10
    B7_CvarIterPair m_Cur18;                // +0x18
};

struct B7_PipeReadObj
{
    u8 m_Pad00[0x10];
    void* m_hPipe10;                        // +0x10
    u8* m_pBufMem18;                        // +0x18
    u8 m_Pad20[0x10];
    s64 m_nGet30;                           // +0x30
    s64 m_nAvail38;                         // +0x38
    u64 m_nPad40;
    s64 m_nPut48;                           // +0x48
    s64 m_nOffset50;                        // +0x50
};

struct B7_BoneSlot112
{
    u32 m_v00[3];
    u8 m_Pad0C[0x0C];
    u32 m_v18[3];
    u32 m_v24[3];
    u32 m_v30[3];
    u8 m_Pad3C[0x34];
};
static_assert(sizeof(B7_BoneSlot112) == 0x70, "B7_BoneSlot112");

struct B7_BoneObj
{
    u8 m_Pad00[0x14C];
    s32 m_nCount14C;                        // +0x14C
    B7_BoneSlot112* m_pSlots150;            // +0x150
    u8 m_Pad158[0x10];
    B7_BoneObj* m_pNextSibling168;          // +0x168
    u8 m_Pad170[0x30];
    B7_BoneObj* m_pFirstChild1A0;           // +0x1A0
    u64 m_nPad1A8;
    u16 m_wFlag1B0;                         // +0x1B0
    u8 m_Pad1B2[6];
    u64 m_nMask1B8;                         // +0x1B8
    u8 m_Pad1C0[0x28];
    s32 m_nMaxIdx1E8;                       // +0x1E8
};

struct B7_IVPHashElem16
{
    u32 m_nHash00;
    u32 m_nPad04;
    void* m_pElem08;
};
static_assert(sizeof(B7_IVPHashElem16) == 0x10, "B7_IVPHashElem16");

struct B7_IVPVHash
{
    void* m_pVtable00;
    s32 m_nSizeMask08;                      // +0x08
    u32 m_nElems0C : 24;                    // +0x0C
    u32 m_nDontFree0F : 8;
    B7_IVPHashElem16* m_pElems10;           // +0x10
};

struct B7_ListNode16
{
    u64 m_nPad00;
    u16 m_wPrev08;
    u16 m_wNext0A;
    u32 m_nPad0C;
};
static_assert(sizeof(B7_ListNode16) == 0x10, "B7_ListNode16");

struct B7_ListHead10
{
    u16 m_wHead00;
    u16 m_wTail02;
    u16 m_wCount04;
    u16 m_wPad06;
    u16 m_wPad08;
};
static_assert(sizeof(B7_ListHead10) == 0x0A, "B7_ListHead10");

struct B7_MultiListObj
{
    B7_ListNode16* m_pNodes00;              // +0x00
    u8 m_Pad08[0x10];
    B7_ListHead10* m_pLists18;              // +0x18
    u8 m_Pad20[0x28];
    u16* m_pOwners48;                       // +0x48
    u32 m_nPad50;
    s32 m_nMaxNodes54;                      // +0x54
};

struct B7_TriEdge72
{
    void* m_pVert00;                        // +0x00
    void* m_pTri08;                         // +0x08
    B7_TriEdge72* m_pNext10;                // +0x10
    u8 m_Pad18[0x08];
    B7_TriEdge72* m_pSelf20;                // +0x20
    B7_TriEdge72* m_pOpp28;                 // +0x28
    u8 m_Pad30[0x18];
};
static_assert(sizeof(B7_TriEdge72) == 0x48, "B7_TriEdge72");

struct B7_TriObj
{
    u8 m_Pad00[0x20];
    B7_TriObj* m_pNeighbor20;               // +0x20
    u8 m_Pad28[0x18];
    B7_TriEdge72 m_Edges40[3];              // +0x40, +0x88, +0xD0
};

struct B7_DfsNode
{
    u8 m_Pad00[0x48];
    s32 m_nMark48;                          // +0x48
    u8 m_Pad4C[0x4C];
    B7_DfsNode* m_pDep98;                   // +0x98
    u8 m_PadA0[0x10];
    B7_DfsNode* m_pNextSiblingB0;           // +0xB0
    B7_DfsNode* m_pFirstChildB8;            // +0xB8
};

struct B7_RBNode16
{
    u16 m_wLeft00;
    u16 m_wRight02;
    u16 m_wParent04;
    u16 m_wColor06;
    u64 m_nData08;
};
static_assert(sizeof(B7_RBNode16) == 0x10, "B7_RBNode16");

struct B7_RBNode20
{
    u16 m_wLeft00;
    u16 m_wRight02;
    u16 m_wParent04;
    u16 m_wColor06;
    u8 m_Data08[0x0C];
};
static_assert(sizeof(B7_RBNode20) == 0x14, "B7_RBNode20");

struct B7_RBTree16
{
    u64 m_nPad00;
    B7_RBNode16* m_pNodes08;                // +0x08
    u8 m_Pad10[0x10];
    u16 m_wRoot20;                          // +0x20
};

struct B7_RBTree20
{
    u64 m_nPad00;
    B7_RBNode20* m_pNodes08;                // +0x08
    u8 m_Pad10[0x10];
    u16 m_wRoot20;                          // +0x20
};

struct B7_RBTree24Ins
{
    bool (*m_pfnLess00)(const void*, const void*); // +0x00
    RBNode24* m_pNodes08;                   // +0x08
    u8 m_Pad10[0x10];
    s32 m_nRoot20;                          // +0x20
    s32 m_nCount24;                         // +0x24
};

struct B7_IClear68
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0;
    virtual void Clear68() = 0;             // +0x68
};

struct B7_RBWrapObj
{
    u64 m_nPad00;
    B7_RBTree16 m_Tree08;                   // +0x08 (m_pNodes at +0x10, m_wRoot at +0x28)
};

struct B7_BitReader
{
    u8 m_Pad00[0x08];
    u8 m_bOverflow08;                       // +0x08
    u8 m_Pad09[0x17];
    u32 m_nBuf20;                           // +0x20
    s32 m_nBitsAvail24;                     // +0x24
    u32* m_pCur28;                          // +0x28
    u32* m_pEnd30;                          // +0x30
};

struct B7_ClientEvt59
{
    u8 m_Pad00[0x10];
    void (**m_ppFns10)(void*);              // +0x10
    u8 m_Pad18[0x10];
    s32 m_nCount28;                         // +0x28
};

struct B7_ClientEvtSlot32
{
    u8 m_Pad00[0x18];
    B7_ClientEvt59* m_pEvt18;               // +0x18
};
static_assert(sizeof(B7_ClientEvtSlot32) == 0x20, "B7_ClientEvtSlot32");

struct B7_SubRect16
{
    s32 x, y, w, h;
};

struct B7_Obj54d700
{
    u8 m_Pad00[0x10];
    void** m_ppPlanes10;                    // +0x10
    u64 m_nPad18;
    void** m_ppVerts20;                     // +0x20
    s32 m_nPlaneCount28;                    // +0x28
    u32 m_nPad2C;
    s32 m_nVertCount30;                     // +0x30
    u8 m_Pad34[0x0C];
    void* m_pOut40;                         // +0x40
};

struct B7_BoxNode40
{
    u8 m_Pad00[0x10];
    f32 m_flX10;
    f32 m_flY14;
    f32 m_flZ18;
    u32 m_nPad1C;
    f32 m_flScale20;
    u8 m_bEx24;
    u8 m_bEy25;
    u8 m_bEz26;
};

struct B7_BoxList
{
    u16 m_wPad00;
    u16 m_wCount02;
    u32 m_nPad04;
    B7_BoxNode40** m_ppNodes08;             // +0x08
};

struct B7_ISurfProp18
{
    virtual void V0() = 0; virtual void V1() = 0; virtual void V2() = 0;
    virtual s32 GetSurfIndex18(const char* pszName) = 0; // +0x18
};

struct B7_ParseObj
{
    void* m_pVtable00;
    const char* m_pCur08;                   // +0x08
};

struct B7_ArrGrow32
{
    s32* m_pData00;                         // +0x00
    s64 m_nCap08;                           // +0x08
    u64 m_nPad10;
    s32 m_nCount18;                         // +0x18
    u32 m_nPad1C;
};
static_assert(sizeof(B7_ArrGrow32) == 0x20, "B7_ArrGrow32");

struct B7_SkinMgr
{
    u8 m_Pad00[0x100];
    void* m_pDict100;                       // +0x100
    u8 m_Pad108[0x150];
    B7_ArrGrow32 m_Arrs258[2];              // +0x258, +0x278
};

extern "C" {
const char* B7_SymTableString(void* pTbl, const u16* pSym);
u16 B7_MapFind549e60(void* pMap, void* pKey);
bool B7_UtlBufCheckGet(void* pBuf, s64 nBytes);
void B7_UtlBufClear(void* pBuf);
extern bool (*g_pfnB7ReadFile)(void*, void*, u32, u32*, void*);
void B7_IVPRehash58a470(B7_IVPVHash* pThis, s32 nNewSize);
extern s32 g_nB7QhullStat1;
extern s32 g_nB7QhullStat2;
QhullSet2* B7_QhullSetNew(s32 nSize);
extern QhullSet2* g_pB7QhullTempSets;
void B7_QhullSetFree(QhullSet2** ppSet);
extern s32 g_nB7QhullHullDim;
void B7_QhullSetLarger(QhullSet2** ppSet);
void B7_QhullVertexDel(void* pVert);
void B7_QhullVertexAdd(void* pVert);
QhullFacetFull* B7_QhullNewFacet();
void B7_QhullFacetAdd(QhullFacetFull* pFacet);
s32 B7_RBNewNode(void* pTree);
void B7_RBInsertRebalance24(void* pTree, s32 nIdx);
B7_RBNode16* B7_RBLinks16(B7_RBTree16* pTree, u16 wIdx);
B7_RBNode20* B7_RBLinks20(B7_RBTree20* pTree, u16 wIdx);
B7_RBNode16* B7_RBLinksWrap(B7_RBTree16* pTree, u16 wIdx);
void B7_RBWrapPurge(B7_RBTree16* pTree);
void B7_RB16RotateLeft(B7_RBTree16* pTree, u16 wIdx);
void B7_RB16RotateRight(B7_RBTree16* pTree, u16 wIdx);
void B7_RB20RotateLeft(B7_RBTree20* pTree, u16 wIdx);
void B7_RB20RotateRight(B7_RBTree20* pTree, u16 wIdx);
void B7_RB24RotateLeft(RBTree24* pTree, s32 nIdx);
void B7_RB24RotateRight(RBTree24* pTree, s32 nIdx);
void B7_BitReadStr479fe0(B7_BitReader* pThis, char* pOut, s32 nMax, void* pUnused);
const char* B7_ParseToken(const char* pIn, char* pTok, s32 nMax);
char* B7_Strncpy(char* dst, const char* src, u64 n);
char* B7_Strlwr(char* s);
extern const char g_szB7CloseBrace[2];
extern QhullVertexLink* g_pB7QhullVertList;
s32 B7_QhullSetSize(QhullSet2* pSet);
s32 B7_QhullSub568a40(void* a, void* b, void* c, s32 d, s32 e);
extern B7_SkinMgr* g_pB7SkinMgr;
u16 B7_DictFind(void* pDict, const char* pszName);
bool B7_DictIsValid(void* pDict, u16 wIdx);
void* B7_DictGet(void* pDict, u16 wIdx);
void B7_ArrGrow(B7_ArrGrow32* pArr, s64 nDelta);
void B7_SkinTouch(void* pSkin);
extern u8 g_bB7SkinDirty;
extern s32 g_nB7QhullHasVertNeighbors;
extern s32 g_nB7QhullTrace;
extern void* g_pB7QhullLog;
extern s32 g_nB7QhullVisitId;
extern QhullFacetFull* g_pB7QhullFacetList;
extern B7_ISurfProp18* g_pB7SurfProps18;
s32 B7_Atoi(const char* s);
void B7_ParseAdvance(B7_ParseObj* pThis);
extern s32 g_nB7QhullSkipGood;
s32 B7_QhullSkipFacet(QhullFacetFull* pFacet);
extern s32 g_nB7QhullFacetVisit;
void* B7_QhullSub55c9b0(QhullSet2* pVerts);
extern s32 g_nB7QhullCenterStat;
void B7_QhullSub55b4f0(void* a, QhullFacetFull* b, f64* pOut);
void* B7_QhullSub55cfe0(void* a, QhullFacetFull* b, f64 d);
extern s32 g_nB7QhullCenterSize;
void B7_QhullMemFree(void* p, s32 nSize);
extern s32 g_nB7ClientEvtCount;
extern B7_ClientEvtSlot32* g_pB7ClientEvts;
extern s32 g_nB7QhullRandomDist;
extern s32 g_nB7QhullRandSeed;
extern f64 g_flB7QhullRandFactor;
f32 B7_Ceilf(f32 x);
void B7_QhullNormalize(f64* pVec, s32 nDim, s32 bTop);
void B7_QhullPrintSeg(void* fp, f64* pA, f64* pB, f64* pCol);
extern s32 g_nB7QhullExact;
extern f64 g_flB7QhullMaxOutside;
extern f64 g_flB7QhullDistRound;
void B7_QhullSub55ffe0(void* pFacet, f64* pMin, f64* pMax);
f64 B7_Sqrt(f64 x);
extern s32 g_nB7QhullTriangulate;
extern s32 g_nB7QhullJoggle;
extern f64 g_flB7QhullMaxVertex;
f64* B7_QhullSub567810(void* a, void* b, void* c, f64* pOut);
s32 B7_QhullPointId(void* pPt);
}

// @decomp va=0x140584480 symbol=QHull_SetPrint status=cleaned name=QHull_SetPrint subsys=physics
extern "C" DECOMP_NOINLINE void QHull_SetPrint(void* pFile, const char* pszMsg, QhullSet2* pSet)
{
    if (!pFile)
        return;
    if (!pSet)
    {
        PrintStream_1401DBCB0(pFile, "%s set is null\n", pszMsg);
        return;
    }
    s32 nMax = pSet->m_nMaxSize;
    s32 nLast = *(s32*)&pSet->m_pElems[nMax];
    s32 nSize = nLast ? (nLast - 1) : nMax;
    PrintStream_1401DBCB0(pFile, "%s set=%p maxsize=%d size=%d elems=", pszMsg, pSet, nMax, nSize);
    s32 nLim = pSet->m_nMaxSize;
    if (nSize > nLim)
        nSize = nLim + 1;
    for (s32 i = 0; i < nSize; ++i)
        PrintStream_1401DBCB0(pFile, " %p", pSet->m_pElems[i]);
    PrintStream_1401DBCB0(pFile, "\n");
}


// ---------------------------------------------------------------------------
// Batch 7 Part 2 structures & externs
// ---------------------------------------------------------------------------

struct B7_QhullVert
{
    B7_QhullVert* m_pNext00;                // +0x00
    u64 m_nPad08;
    void* m_pPoint10;                       // +0x10
    QhullSet2* m_pNeighbors18;              // +0x18
    s32 m_nVisitId20;                       // +0x20
    u32 m_nFlags24;                         // +0x24
};

struct B7_QhullFacet
{
    u8 m_Pad00[0x38];
    B7_QhullFacet* m_pNext38;               // +0x38
    QhullSet2* m_pVerts40;                  // +0x40
    QhullSet2* m_pRidges48;                 // +0x48
    QhullSet2* m_pNeighbors50;              // +0x50
    u64 m_nPad58;
    QhullSet2* m_pCoplanar60;               // +0x60
    s32 m_nVisitId68;                       // +0x68
    u32 m_nId6C;                            // +0x6C
    u32 m_nFlags70;                         // +0x70
};

struct B7_PackedEntry8
{
    u16 m_wType00;
    u16 m_wKind02;
    u16 m_wSub04;
    u16 m_wVal06;
};
static_assert(sizeof(B7_PackedEntry8) == 8, "B7_PackedEntry8");

struct B7_PackedParserObj
{
    void* m_pVtable00;
    PackedHdr8* m_pHeader08;                // +0x08
    B7_PackedEntry8* m_pEntries10;          // +0x10
    u16* m_pStrOffs18;                      // +0x18
    const char* m_pszStrTab20;              // +0x20
    s32 m_nCurIdx28;                        // +0x28
    s32 m_nFoundIdx2C;                      // +0x2C
};

struct B7_CompactLedgeHdr
{
    s32 m_nPointsOff00;                     // +0x00
    u32 m_nPad04;                           // +0x04
    u32 m_nFlags08;                         // +0x08
    u16 m_wTriCount0C;                      // +0x0C
    u16 m_wPad0E;                           // +0x0E
};
static_assert(sizeof(B7_CompactLedgeHdr) == 0x10, "B7_CompactLedgeHdr");

struct B7_ClientEvtData64
{
    u64 m_Data[8];
};
static_assert(sizeof(B7_ClientEvtData64) == 0x40, "B7_ClientEvtData64");

struct B7_ClientEvt59ByVal
{
    u8 m_Pad00[0x10];
    void (**m_ppFns10)(B7_ClientEvtData64); // +0x10
    u8 m_Pad18[0x10];
    s32 m_nCount28;                         // +0x28
};

struct B7_ClientEvtSlot32ByVal
{
    u8 m_Pad00[0x18];
    B7_ClientEvt59ByVal* m_pEvt18;          // +0x18
};
static_assert(sizeof(B7_ClientEvtSlot32ByVal) == 0x20, "B7_ClientEvtSlot32ByVal");

extern "C" {
extern B7_QhullFacet* g_pB7QhullNewFacetList;
extern s32 g_nB7QhullCheckStat;
s32 B7_QhullCheckPair(B7_QhullFacet* pA, B7_QhullFacet* pB);
extern PackedKind24 g_aB7PackedKinds[7];
extern B7_ClientEvtSlot32ByVal* g_pB7ClientEvtsByVal;
void B7_QhullVertexNeighborsCall();
}

// @decomp va=0x14059af00 symbol=Phys2_RB24InsertRebalance status=cleaned name=Phys2_RB24InsertRebalance subsys=physics
extern "C" DECOMP_NOINLINE void Phys2_RB24InsertRebalance(B7_RBTree24Ins* pTree, s32 nElem)
{
    while (nElem != pTree->m_nRoot20 && ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nElem))->m_nParent08))->m_nColor0C == 0)
    {
        s32 nParent = ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nElem))->m_nParent08;
        s32 nGrandParent = ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nParent))->m_nParent08;
        s32 nGrandLeft = ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nParent))->m_nParent08))->m_nLeft00;
        RBNode24* pGrand = (RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nGrandParent);
        if (nGrandLeft == nParent)
        {
            s32 nUncle = pGrand->m_nRight04;
            if (((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nUncle))->m_nColor0C == 0)
            {
                pTree->m_pNodes08[nParent].m_nColor0C = 1;
                pTree->m_pNodes08[nUncle].m_nColor0C = 1;
                pTree->m_pNodes08[nGrandParent].m_nColor0C = 0;
                nElem = nGrandParent;
            }
            else
            {
                if (((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nElem))->m_nParent08))->m_nRight04 == nElem)
                {
                    nElem = nParent;
                    B7_RB24RotateLeft((RBTree24*)pTree, nElem);
                    nParent = ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nElem))->m_nParent08;
                    nGrandParent = ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nParent))->m_nParent08;
                }
                pTree->m_pNodes08[nParent].m_nColor0C = 1;
                pTree->m_pNodes08[nGrandParent].m_nColor0C = 0;
                B7_RB24RotateRight((RBTree24*)pTree, nGrandParent);
            }
        }
        else
        {
            s32 nUncle = pGrand->m_nLeft00;
            if (((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nUncle))->m_nColor0C == 0)
            {
                pTree->m_pNodes08[nParent].m_nColor0C = 1;
                pTree->m_pNodes08[nUncle].m_nColor0C = 1;
                pTree->m_pNodes08[nGrandParent].m_nColor0C = 0;
                nElem = nGrandParent;
            }
            else
            {
                if (((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nElem))->m_nParent08))->m_nLeft00 == nElem)
                {
                    nElem = nParent;
                    B7_RB24RotateRight((RBTree24*)pTree, nElem);
                    nParent = ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nElem))->m_nParent08;
                    nGrandParent = ((RBNode24*)Phys2_RBNodeAt((RBTree24*)pTree, nParent))->m_nParent08;
                }
                pTree->m_pNodes08[nParent].m_nColor0C = 1;
                pTree->m_pNodes08[nGrandParent].m_nColor0C = 0;
                B7_RB24RotateLeft((RBTree24*)pTree, nGrandParent);
            }
        }
    }
    pTree->m_pNodes08[pTree->m_nRoot20].m_nColor0C = 1;
}

// @decomp va=0x14055ca80 symbol=Phys2_QhullFacetCenter status=cleaned name=Phys2_QhullFacetCenter subsys=physics
extern "C" DECOMP_NOINLINE void* Phys2_QhullFacetCenter(B7_QhullFacet* pFacet)
{
    f64 flDist = 0.0;
    void* pAvg = B7_QhullSub55c9b0(pFacet->m_pVerts40);
    ++g_nB7QhullCenterStat;
    B7_QhullSub55b4f0(pAvg, (QhullFacetFull*)pFacet, &flDist);
    f64 flD = flDist;
    void* pRes = B7_QhullSub55cfe0(pAvg, (QhullFacetFull*)pFacet, flD);
    B7_QhullMemFree(pAvg, g_nB7QhullCenterSize);
    if (g_nB7QhullTrace >= 4)
    {
        s32 nVerts = B7_QhullSetSize(pFacet->m_pVerts40);
        PrintStream_1401DBCB0(g_pB7QhullLog, "qh_getcentrum: for f%d, %d vertices dist= %2.2g\n", pFacet->m_nId6C, nVerts, flD);
    }
    return pRes;
}


// ---------------------------------------------------------------------------
// Batch 8 structures & externs
// ---------------------------------------------------------------------------

struct B8_EntSlot32
{
    struct B8_IEnt110* m_pEnt00;
    u32 m_nSerial08;
    u32 m_Pad0C[5];
};
static_assert(sizeof(B8_EntSlot32) == 0x20, "B8_EntSlot32");

struct B8_IEnt110
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0;
    virtual u64 Call110() = 0; // +0x110
};

struct B8_Obj5a9b00
{
    u8 m_Pad00[0x118];
    u32 m_hEnt118;
};

struct B8_IPackedHandler
{
    virtual void V00() = 0;
    virtual void SetDefaults08(void* pOut) = 0; // +0x08
};

struct B8_Fluid20
{
    u64 m_n00;
    u64 m_n08;
    u32 m_n10;
};

struct B8_RagdollParam8
{
    s32 m_n00;
    s32 m_n04;
};

struct B8_Solid0658
{
    u8 m_Data[0x650];
    u8 m_bFlag650;
    u8 m_Pad651[7];
};

struct B8_ConstraintB4
{
    u8 m_Data[0x78];
    s64 m_nNeg78;
    u8 m_Pad80[0x32];
    u8 m_bFlagB2;
    u8 m_PadB3;
};

struct B8_CustomHandler24
{
    void* m_pVtable00;
    u64 m_nPad08;
    void* m_pOut10;
    B8_IPackedHandler* m_pInner18;
};

struct B8_ITreeLeaf18
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0;
    virtual void Call18() = 0; // +0x18
};

struct B8_TreeChildVec
{
    struct B8_ITreeNode160** m_ppItems00;
    u8 m_Pad08[0x10];
    s32 m_nCount18;
};

struct B8_ITreeNode160
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual B8_TreeChildVec* GetChildren160() = 0; // +0x160
};

struct B8_TreeNodeFull : B8_ITreeNode160
{
    u8 m_Pad08[0x38];
    B8_ITreeLeaf18* m_pLeaf40; // +0x40
};

struct B8_QhullFacetFull
{
    f64 m_flDist00;
    u8 m_Pad08[0x30];
    B8_QhullFacetFull* m_pNext38;           // +0x38
    QhullSet2* m_pVerts40;                  // +0x40
    QhullSet2* m_pRidges48;                 // +0x48
    QhullSet2* m_pNeighbors50;              // +0x50
    void* m_pOuts58;                        // +0x58
    QhullSet2* m_pCoplanar60;               // +0x60
    s32 m_nVisitId68;                       // +0x68
    u32 m_nId6C;                            // +0x6C
    u32 m_nFlags70;                         // +0x70
};

struct B8_UtlVecPtrs
{
    void** m_ppData00;
    u8 m_Pad08[0x10];
    s32 m_nCount18;
};

struct B8_SurfVfunc111
{
    u8 m_Pad00[0xD0];
    B8_UtlVecPtrs m_VecD0;                  // +0xD0 (m_nCount at +0xE8)
};

struct B8_IMatFrame
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual s32 GetNumFrames38() = 0; // +0x38
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0;
    virtual u16 FindVar328(const char* pszName, void* pFound, bool bComplain) = 0; // +0x328
    virtual void V66() = 0; virtual void V67() = 0; virtual void V68() = 0; virtual void V69() = 0;
    virtual void V6A() = 0; virtual void V6B() = 0; virtual void V6C() = 0; virtual void V6D() = 0;
    virtual void V6E() = 0; virtual void V6F() = 0; virtual void V70() = 0; virtual void V71() = 0;
    virtual void V72() = 0; virtual void V73() = 0; virtual void V74() = 0; virtual void V75() = 0;
    virtual void SetVarInt3B0(u16 wVar, s32 nVal) = 0; // +0x3B0
};

struct B8_ITexMgr38
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual B8_IMatFrame* GetMat38(s32 nId) = 0; // +0x38
};

struct B8_RBNode32
{
    s32 m_nLeft00;
    s32 m_nRight04;
    s32 m_nParent08;
    s32 m_nColor0C;
    void* m_pKey10;
    s32 m_nIdx18;
    s32 m_nPad1C;
};
static_assert(sizeof(B8_RBNode32) == 0x20, "B8_RBNode32");

struct B8_RBTree32
{
    bool (*m_pfnLess00)(const void*, const void*);
    B8_RBNode32* m_pNodes08;
    u8 m_Pad10[0x10];
    s32 m_nRoot20;
};

struct B8_SurfVfunc152
{
    u8 m_Pad00[0x101F0];
    u16* m_pSyms101F0;                      // +0x101F0
    u8 m_Pad101F8[0x18];
    B8_RBTree32 m_Tree10210;                // +0x10210
};
static_assert(__builtin_offsetof(B8_SurfVfunc152, m_Tree10210) == 0x10210, "m_Tree10210");

struct B8_VtfRes16
{
    u32 m_nPad00;
    u32 m_nFlag04;
    void* m_pData08;
};
static_assert(sizeof(B8_VtfRes16) == 0x10, "B8_VtfRes16");

struct B8_VtfResVec16
{
    B8_VtfRes16* m_pData00;
    u8 m_Pad08[0x10];
    s32 m_nCount18;
    u32 m_nPad1C;
};
static_assert(sizeof(B8_VtfResVec16) == 0x20, "B8_VtfResVec16");

struct B8_VtfResObj
{
    u8 m_Pad00[0xA0];
    u64* m_pKeysA0;                         // +0xA0
    u8 m_PadA8[0x10];
    s32 m_nKeyCountB8;                      // +0xB8
    u32 m_nPadBC;
    B8_VtfResVec16 m_ActiveC0;              // +0xC0 (count at +0xD8)
    B8_VtfResVec16 m_FreeE0;                // +0xE0 (count at +0xF8)
};

struct B8_CvarVal
{
    u8 m_Pad00[0x68];
    f32 m_flVal68;                          // +0x68
    s32 m_nInt6C;                           // +0x6C
};

struct B8_IInput78
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0;
    virtual s32 GetDevType78() = 0;         // +0x78
};

struct B8_HashObj58a850
{
    s32 m_nSize00;
    s32 m_nMask04;
    s32 m_nCount08;
    u32 m_nPad0C;
    void* m_pElems10;
    void* m_pExtra18;
};

struct B8_HashObj5898d0
{
    s32 m_nKeySize00;
    s32 m_nSize04;
    void* m_pDefault08;
    void* m_pBuckets10;
};

extern "C" {
extern B8_EntSlot32 g_aB8EntList[1];
void B8_PackedParse(void* pThis, void* pOut, u64 uUnused1, u64 uUnused2, void* pHandler);
extern void* g_pB8CustomHandlerVtbl;
void B8_QhullSub57da10(B8_QhullFacetFull* pFacet);
void B8_QhullSub5833f0(B8_QhullFacetFull* pFacet, void* pList);
extern void* g_pB8QhullVisibleList;
void B8_Memmove(void* dst, const void* src, u64 n);
void B8_VecGrow29f440(B8_UtlVecPtrs* pVec);
void B8_QhullMakeNewVert57daa0(void* pV);
void B8_QhullAddVert57b7f0(void* pV);
B8_QhullFacetFull* B8_QhullNewFacet57d7c0();
void B8_QhullAppendFacet57b770(B8_QhullFacetFull* pF);
extern u8 g_B8TexMgr[8];
B8_RBNode32* B8_RBLinks32(B8_RBTree32* pTree, s32 nIdx);
void B8_TouchSym47fdc0(u16 wSym);
extern void* g_pB8SymTable;
const char* B8_SymString33d690(void* pTbl, const u16* pSym);
extern void (*g_pfnB8EnterCS)(void*);
extern void (*g_pfnB8LeaveCS)(void*);
void B8_VecAddRes33fae0(B8_VtfResVec16* pVec, s32 nAdd);
s32 B8_Sprintf(char* dst, const char* fmt, ...);
char* B8_Strncat(char* dst, const char* src, u64 n);
extern s32 g_nB8QhullLineLen;
extern char g_szB8QhullLineBuf[512];
extern B8_CvarVal* g_pB8CvarA;
extern B8_CvarVal* g_pB8CvarB;
extern B8_CvarVal* g_pB8CvarC;
extern B8_CvarVal* g_pB8CvarD;
extern B8_IInput78* g_pB8Input;
extern s32 g_nB8QhullKeepCoplanar;
extern s32 g_nB8QhullKeepInside;
extern f64 g_flB8QhullMinVertex;
extern f64 g_flB8QhullMaxOutside2;
extern s32 g_nB8QhullCoplanarStat;
void B8_QhullSetCompact(QhullSet2* pSet);
extern void* g_pB8VHashVtbl;
extern s64 g_nB8KVMemUsed;
}

// @decomp va=0x1405464f0 symbol=Phys2_RecurseTree464f0 status=cleaned name=Phys2_RecurseTree464f0 subsys=physics
extern "C" DECOMP_NOINLINE void Phys2_RecurseTree464f0(B8_TreeNodeFull* pNode)
{
    B8_TreeChildVec* pKids = pNode->GetChildren160();
    s64 nCount = (s64)pKids->m_nCount18;
    if (nCount > 0)
    {
        for (s64 i = 0; i < nCount; ++i)
            Phys2_RecurseTree464f0((B8_TreeNodeFull*)pKids->m_ppItems00[i]);
    }
    pNode->m_pLeaf40->Call18();
}

// ---------------------------------------------------------------------------
// Batch 9 kept fixes + Batch 10 structures and declarations
// ---------------------------------------------------------------------------

struct B9_MinHashElem
{
    B9_MinHashElem* m_pNext00;              // +0x00
    f32 m_flVal08;                          // +0x08
    s32 m_nTie0C;                           // +0x0C
    u64 m_uKey10;                           // +0x10
};

struct B9_MinHash
{
    u32 m_nSize00;                          // +0x00
    u32 m_nPad04;
    B9_MinHashElem** m_ppTree08;            // +0x08
    B9_MinHashElem** m_ppMin10;             // +0x10
    B9_MinHashElem** m_ppBuckets18;         // +0x18
    s32 m_nElemCount20;                     // +0x20
};

struct B9_QhullFacetCenter
{
    u8 m_Pad00[0x08];
    f64 m_flMaxOutside08;                   // +0x08
    u8 m_Pad10[0x08];
    void* m_pNormal18;                      // +0x18
    u8 m_Pad20[0x08];
    f64* m_pCenter28;                       // +0x28
    u8 m_Pad30[0x10];
    QhullSet2* m_pVerts40;                  // +0x40
    u8 m_Pad48[0x24];
    s32 m_nId6C;                            // +0x6C
    u32 m_nFlags70;                         // +0x70
};

struct B9_QhullVert
{
    u8 m_Pad00[0x10];
    f64* m_pPoint10;                        // +0x10
    u8 m_Pad18[0x0C];
    u32 m_nFlags24;                         // +0x24
};

// Batch 10 interfaces and structures
struct B10_IBlurSub70
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0;
    virtual bool WantsBlur70() = 0;         // +0x70
};

struct B10_IBlurMgr30
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0;
    virtual B10_IBlurSub70* GetSub30() = 0; // +0x30
};

struct B10_IFlags8890
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0;
    virtual void SetFlags88(u16 wFlags) = 0;// +0x88
    virtual u16 GetFlags90() = 0;           // +0x90
};

struct B10_IMatLoader68
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0;
    virtual void* LoadMat68(const char* pszName) = 0; // +0x68
};

struct B10_IRenderCtx
{
    virtual void V00() = 0;
    virtual void Release08() = 0;           // +0x08
    virtual void V02() = 0; virtual void V03() = 0; virtual void V04() = 0; virtual void V05() = 0;
    virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual void V0A() = 0; virtual void V0B() = 0; virtual void V0C() = 0; virtual void V0D() = 0;
    virtual void V0E() = 0; virtual void V0F() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual void V12() = 0;
    virtual void Bind98(void* pMat, void* pProxy) = 0; // +0x98
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0;
    virtual void PopMatrix1C8(s32 nMode) = 0; // +0x1C8
    virtual void V3A() = 0; virtual void V3B() = 0; virtual void V3C() = 0; virtual void V3D() = 0;
    virtual void V3E() = 0; virtual void V3F() = 0; virtual void V40() = 0; virtual void V41() = 0;
    virtual void V42() = 0; virtual void V43() = 0; virtual void V44() = 0; virtual void V45() = 0;
    virtual void V46() = 0; virtual void V47() = 0; virtual void V48() = 0; virtual void V49() = 0;
    virtual void V4A() = 0; virtual void V4B() = 0; virtual void V4C() = 0; virtual void V4D() = 0;
    virtual void V4E() = 0; virtual void V4F() = 0; virtual void V50() = 0; virtual void V51() = 0;
    virtual void V52() = 0;
    virtual void* LockMesh298(s32 nVerts, void* pDesc, s32 nMode) = 0; // +0x298
    virtual void V54() = 0;
    virtual void UnlockMesh2A8(s32 nVerts) = 0; // +0x2A8
    virtual void V56() = 0; virtual void V57() = 0; virtual void V58() = 0; virtual void V59() = 0;
    virtual void V5A() = 0; virtual void V5B() = 0; virtual void V5C() = 0; virtual void V5D() = 0;
    virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void DrawMesh300(void* pDesc, s32 nFlags) = 0; // +0x300
    virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0; virtual void V64() = 0;
    virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0; virtual void V68() = 0;
    virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0; virtual void V6C() = 0;
    virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0; virtual void V70() = 0;
    virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0; virtual void V74() = 0;
    virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0; virtual void V78() = 0;
    virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0; virtual void V7C() = 0;
    virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0; virtual void V80() = 0;
    virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0; virtual void V84() = 0;
    virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0; virtual void V88() = 0;
    virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0; virtual void V8C() = 0;
    virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void PopViewport480() = 0;      // +0x480
    virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0; virtual void V94() = 0;
    virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0; virtual void V98() = 0;
    virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0; virtual void V9C() = 0;
    virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0; virtual void VA0() = 0;
    virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0; virtual void VA4() = 0;
    virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void RemoveCC540(u32 hCC) = 0;  // +0x540
};

struct B10_IMatSys3F0
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0;
    virtual B10_IRenderCtx* GetRenderCtx3F0() = 0; // +0x3F0
};

struct B10_ITexMgr
{
    virtual s32 CreateTex00(bool bProcedural) = 0; // +0x00
    virtual void DestroyTex08(s32 nId) = 0;        // +0x08
    virtual void V02() = 0;
    virtual bool IsTexValid18(s32 nId) = 0;        // +0x18
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual void* GetMat38(s32 nId) = 0;           // +0x38
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0;
    virtual void SetTexRGBA58(s32 nId, const u8* pData, s32 w, s32 h, s32 nFlags, s32 nFmt) = 0; // +0x58
};

struct B10_SurfBatchObj
{
    u8 m_Pad00[0x3C];
    u32 m_nColor3C;                         // +0x3C
    u8 m_Pad40[0x10];
    void* m_pDefaultMat50;                  // +0x50
    u8 m_Pad58[0x68];
    void* m_pRootPanelC0;                   // +0xC0
    u8 m_PadC8[0x08];
    B8_UtlVecPtrs m_PopupsD0;               // +0xD0 (count at +0xE8)
    u8 m_PadF0[0x34];
    s32 m_nCurTexId124;                     // +0x124
    u8 m_BatchVerts128[0x10000];            // +0x128
    s32 m_nBatchCount10128;                 // +0x10128
    s32 m_nSaveX1012C;                      // +0x1012C
    s32 m_nSaveW10130;                      // +0x10130
    s32 m_nSaveY10134;                      // +0x10134
    s32 m_nSaveH10138;                      // +0x10138
    u32 m_nPad1013C;
    u8 m_nFlags10140;                       // +0x10140
};
static_assert(__builtin_offsetof(B10_SurfBatchObj, m_nFlags10140) == 0x10140, "m_nFlags10140");

struct B10_IPanelPopup
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual void SetPopup38(bool bVal) = 0; // +0x38
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0;
    virtual void SetTaskbar1A8(bool bVal) = 0; // +0x1A8
    virtual void SetMinimized1B0(bool bVal) = 0; // +0x1B0
};

struct B10_IVPanelMgr
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void SetParent100(B10_IPanelPopup* pPanel, void* pParent) = 0; // +0x100
    virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0; virtual void V24() = 0;
    virtual void V25() = 0; virtual void V26() = 0;
    virtual void* GetParent138(B10_IPanelPopup* pPanel) = 0; // +0x138
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0;
    virtual bool IsValid158(B10_IPanelPopup* pPanel) = 0; // +0x158
};

struct B10_CmdQueueBuf
{
    u64 m_nPad00;
    u8* m_pBase08;
    u32 m_nPos10;
};

struct B10_PitchObj
{
    u8 m_Pad00[0x2188];
    f32 m_flPitch2188;
    f32 m_flYaw218C;
};

struct B10_BitmapObj
{
    u64 m_pVTable00;
    u8 m_bUploaded08;                       // +0x08
    u8 m_bValid09;                          // +0x09
    u8 m_Pad0A[0x06];
    const u8* m_pData10;                    // +0x10
    u8 m_Pad18[0x0C];
    s32 m_nWidth24;                         // +0x24
    s32 m_nHeight28;                        // +0x28
    s32 m_nTexId2C;                         // +0x2C
};

struct B10_ITex28
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0;
    virtual s32 GetNumFrames28() = 0;       // +0x28
};

struct B10_IMatProxyMat
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0;
    virtual u16 FindVar318(const char* pszName, s32 nType, s32 nFlags) = 0; // +0x318
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0;
    virtual B10_ITex28* GetTexVar350(u16 wVar) = 0; // +0x350
    virtual void V6B() = 0; virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0;
    virtual void V6F() = 0; virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0;
    virtual void V73() = 0; virtual void V74() = 0; virtual void V75() = 0;
    virtual void SetIntVar3B0(u16 wVar, s32 nVal) = 0; // +0x3B0
};

struct B10_IAnimProxy
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0;
    virtual f32 GetStartTime30(void* pEnt) = 0; // +0x30
    virtual void OnWrap38(void* pEnt) = 0;      // +0x38
    B10_IMatProxyMat* m_pMat08;                 // +0x08
    u16 m_wTexVar10;                            // +0x10
    u16 m_wFrameVar12;                          // +0x12
    f32 m_flFrameRate14;                        // +0x14
    u8 m_bWrap18;                               // +0x18
    u8 m_Pad19[0x07];
    u8 m_SpecName20[0x10];                      // +0x20
};

struct B10_GlobalVars
{
    u8 m_Pad00[0x10];
    f32 m_flCurTime10;                          // +0x10
    u8 m_Pad14[0x1C];
    f32 m_flFrameTime30;                        // +0x30
};

struct B10_RefObj
{
    virtual void V00() = 0;
    virtual void Release08() = 0;               // +0x08
    s32 m_nRefCount08;                          // +0x08
};

struct B10_SQObject
{
    u32 m_nType00;                              // +0x00
    u32 m_nPad04;
    B10_RefObj* m_pObj08;                       // +0x08
};
static_assert(sizeof(B10_SQObject) == 0x10, "B10_SQObject");

struct B10_SQVM
{
    u8 m_Pad00[0x78];
    s32 m_nTop78;                               // +0x78
    u32 m_nPad7C;
    u64 m_nPad80;
    B10_SQObject* m_pStack88;                   // +0x88
};

struct B10_IConCmdBase
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0;
    virtual const char* GetName30() = 0;        // +0x30
    virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual bool IsRegistered50() = 0;          // +0x50
    B10_IConCmdBase* m_pNext08;                 // +0x08
    u8 m_bRegistered10;                         // +0x10
};

struct B10_CvarHashNode
{
    u32 m_nHash00;                              // +0x00
    u32 m_nPad04;
    B10_IConCmdBase* m_pCmd08;                  // +0x08
    B10_CvarHashNode* m_pPrev10;                // +0x10
    B10_CvarHashNode* m_pNext18;                // +0x18
};

struct B10_CvarHashTable
{
    B10_CvarHashNode** m_ppBuckets00;           // +0x00
    u8 m_Pad08[0x18];
    u8 m_Pool20[0x18];                          // +0x20
    B10_CvarHashNode* m_pHead38;                // +0x38
    B10_CvarHashNode* m_pTail40;                // +0x40
    u64 m_nPad48;
    u64 m_nCount50;                             // +0x50
};

struct B10_CCvarUnregObj
{
    u8 m_Pad00[0x50];
    B10_IConCmdBase* m_pCmdList50;              // +0x50
    B10_CvarHashNode** m_ppBuckets58;           // +0x58
    u8 m_Pad60[0x18];
    u8 m_Pool78[0x28];                          // +0x78
    B10_CvarHashNode* m_pFreeA0;                // +0xA0
};

struct B10_IEntTransform
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual const PhysVec3* GetAbsOrigin40() = 0; // +0x40
    virtual const PhysVec3* GetAbsAngles48() = 0; // +0x48
    u8 m_Pad08[0x868];
    f32 m_flMat870[3][4];                       // +0x870
};
static_assert(__builtin_offsetof(B10_IEntTransform, m_flMat870) == 0x870, "m_flMat870");

struct B10_PendingEntry32
{
    void* m_pObj00;
    s32 m_nState08;
    u32 m_nPad0C;
    s32* m_pHandle10;
    u16 m_wPrev18;
    u16 m_wNext1A;
    u32 m_nPad1C;
};
static_assert(sizeof(B10_PendingEntry32) == 0x20, "B10_PendingEntry32");

struct B10_PendingListHdr
{
    B10_PendingEntry32* m_pElems00;             // +0x00 (0x141f2f590)
    u8 m_Pad08[0x10];
    u16 m_wHead18;                              // +0x18 (0x141f2f5a8)
    u16 m_wTail1A;                              // +0x1A (0x141f2f5aa)
    u16 m_wPad1C;
    u16 m_wCount1E;                             // +0x1E (0x141f2f5ae)
};

struct B10_PipeBufObj
{
    u8* m_pMem00;                               // +0x00
    s64 m_nCap08;                               // +0x08
    s64 m_nGrow10;                              // +0x10
    u64 m_nPad18;
    s64 m_nPut20;                               // +0x20
    u8 m_nPad28;
    u8 m_nFlags29;                              // +0x29
    u8 m_Pad2A[0x0E];
    s64 m_nOffset38;                            // +0x38
    u64 m_nPad40;
    void (*m_pfnNotify48)(B10_PipeBufObj*, s64); // +0x48
};

struct B10_PipeReadObj
{
    u8 m_Pad00[0x10];
    void* m_hPipe10;                            // +0x10
    B10_PipeBufObj m_Buf18;                     // +0x18
};

struct B10_IAudioEngine
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0;
    virtual void VC8() = 0; virtual void VC9() = 0; virtual void VCA() = 0; virtual void VCB() = 0;
    virtual void VCC() = 0; virtual void VCD() = 0; virtual void VCE() = 0; virtual void VCF() = 0;
    virtual void VD0() = 0; virtual void VD1() = 0; virtual void VD2() = 0; virtual void VD3() = 0;
    virtual void VD4() = 0; virtual void VD5() = 0; virtual void VD6() = 0; virtual void VD7() = 0;
    virtual void VD8() = 0; virtual void VD9() = 0; virtual void VDA() = 0; virtual void VDB() = 0;
    virtual void VDC() = 0; virtual void VDD() = 0; virtual void VDE() = 0; virtual void VDF() = 0;
    virtual void VE0() = 0; virtual void VE1() = 0; virtual void VE2() = 0; virtual void VE3() = 0;
    virtual void VE4() = 0; virtual void VE5() = 0; virtual void VE6() = 0; virtual void VE7() = 0;
    virtual void VE8() = 0; virtual void VE9() = 0; virtual void VEA() = 0; virtual void VEB() = 0;
    virtual void VEC() = 0; virtual void VED() = 0; virtual void VEE() = 0; virtual void VEF() = 0;
    virtual void VF0() = 0; virtual void VF1() = 0; virtual void VF2() = 0; virtual void VF3() = 0;
    virtual void VF4() = 0; virtual void VF5() = 0; virtual void VF6() = 0; virtual void VF7() = 0;
    virtual void VF8() = 0; virtual void VF9() = 0; virtual void VFA() = 0; virtual void VFB() = 0;
    virtual void VFC() = 0; virtual void VFD() = 0; virtual void VFE() = 0; virtual void VFF() = 0;
    virtual void V100() = 0; virtual void V101() = 0; virtual void V102() = 0; virtual void V103() = 0;
    virtual void V104() = 0; virtual void V105() = 0; virtual void V106() = 0; virtual void V107() = 0;
    virtual void V108() = 0; virtual void V109() = 0; virtual void V10A() = 0; virtual void V10B() = 0;
    virtual void V10C() = 0; virtual void V10D() = 0; virtual void V10E() = 0; virtual void V10F() = 0;
    virtual void V110() = 0; virtual void V111() = 0; virtual void V112() = 0; virtual void V113() = 0;
    virtual void V114() = 0; virtual void V115() = 0; virtual void V116() = 0; virtual void V117() = 0;
    virtual void V118() = 0; virtual void V119() = 0; virtual void V11A() = 0; virtual void V11B() = 0;
    virtual void V11C() = 0; virtual void V11D() = 0; virtual void V11E() = 0; virtual void V11F() = 0;
    virtual void V120() = 0; virtual void V121() = 0; virtual void V122() = 0; virtual void V123() = 0;
    virtual void V124() = 0; virtual void V125() = 0; virtual void V126() = 0; virtual void V127() = 0;
    virtual void V128() = 0; virtual void V129() = 0; virtual void V12A() = 0; virtual void V12B() = 0;
    virtual void V12C() = 0; virtual void V12D() = 0; virtual void V12E() = 0; virtual void V12F() = 0;
    virtual void V130() = 0; virtual void V131() = 0; virtual void V132() = 0; virtual void V133() = 0;
    virtual bool IsWindowFocused9A0() = 0;      // +0x9A0
};

struct B10_IVoiceF0
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0;
    virtual void SetVolumeF0(s32 nVol) = 0;     // +0xF0
};

struct B10_GameModeObj
{
    u8 m_Pad00[0x3C];
    s32 m_nMode3C;                              // +0x3C
};

struct B10_IChlBindMgr
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0;
    virtual const char* GetBind1A8(s32 a, s32 b, s32 c) = 0; // +0x1A8
    virtual void V36() = 0;
    virtual s32 GetMaxBind1B8() = 0;                         // +0x1B8
};

extern "C" {
void* B9_QhullPointSub(void* pPt, void* pFacet, f64 flOff);
void B9_QhullFreeTemp(void* pPt, s32 nSize);
s32 B9_Fprintf(void* fp, const char* fmt, ...);
extern s32 g_nB9QhullPointSize;
extern s32 g_nB9QhullHullDim;
void B9_QhullDistPlane(f64* pPt, B9_QhullFacetCenter* pFacet, f64* pDist);
extern s32 g_nB9QhullVertDistCount;
s32 B9_QhullPointId(const f64* pPt);

// Batch 10B externs
u32 B10_HashStringI(const char* pszName);
B10_CvarHashNode* B10_CvarPoolAlloc(void* pPool);
void B10_CvarPoolInit(void* pPool, B10_CvarHashNode* pNode);
extern PhysVec3 g_vecB10ZeroAngles;
void B10_EntUpdateMatrix(B10_IEntTransform* pEnt);
extern u8 g_B10PendingCS[0x28];
extern void (*g_pfnB10EnterCS)(void*);
extern void (*g_pfnB10LeaveCS)(void*);
extern B10_PendingListHdr g_B10PendingList;
u16 B10_PendingAllocNode();
void B10_PendingPostAlloc();
extern s32 (*g_pfnB10PeekNamedPipe)(void*, void*, u32, u32*, u32*, u32*);
extern s32 (*g_pfnB10ReadFile)(void*, void*, u32, u32*, void*);
void B10_BufOnOverflow(B10_PipeBufObj* pBuf, s32 nMode);
void B10_BufEnsureCap(B10_PipeBufObj* pBuf, s64 nNeed);
void B10_BufUpdateMaxPut(B10_PipeBufObj* pBuf, s64 nPut);
s32 B10_Fputs(const char* pszStr, void* fp);
extern f64* g_pB10QhullGoodPoint;
extern f64* g_pB10QhullFirstPoint;
extern s32 g_nB10QhullNumPoints;
extern QhullSet2* g_pB10QhullOtherPoints;
f64* B10_QhullFacetCenterSub(B9_QhullVert* pV1, B9_QhullVert* pV2, void* pFacet, f64* pDist);
extern B10_IAudioEngine* g_pB10AudioEng;
extern B8_CvarVal* g_pB10CvarMuteUnfocus;
extern B8_CvarVal* g_pB10CvarForceVoice;
extern B8_CvarVal* g_pB10CvarMuteAll;
extern B8_CvarVal* g_pB10CvarVoiceVol;
extern B10_IVoiceF0* g_pB10Voice;
void B10_SetSoundMixVol(const char* pszName, f32 flVol);
extern B8_CvarVal* g_pB10CvarLobbyMusic;
extern B10_GameModeObj* g_pB10GameMode;
extern B8_CvarVal* g_pB10CvarGameMusicA;
extern B8_CvarVal* g_pB10CvarGameMusicB;
extern B8_CvarVal* g_pB10CvarDlgA;
extern B8_CvarVal* g_pB10CvarDlgB;
extern B8_CvarVal* g_pB10CvarSfxA;
extern B8_CvarVal* g_pB10CvarSfxB;
extern u8 g_B10BindMgrBuf[8];
}

#pragma float_control(precise, on, push)
// @decomp va=0x1405a97b0 symbol=Phys2_EntityWorldToLocal status=cleaned name=Phys2_EntityWorldToLocal subsys=physics
extern "C" DECOMP_NOINLINE void Phys2_EntityWorldToLocal(B10_IEntTransform* pEnt, const PhysVec3* pIn, PhysVec3* pOut)
{
    const PhysVec3* pAng = pEnt->GetAbsAngles48();
    if (g_vecB10ZeroAngles.x == pAng->x && g_vecB10ZeroAngles.y == pAng->y && g_vecB10ZeroAngles.z == pAng->z)
    {
        const PhysVec3* pOrg = pEnt->GetAbsOrigin40();
        pOut->x = pIn->x - pOrg->x;
        pOut->y = pIn->y - pOrg->y;
        pOut->z = pIn->z - pOrg->z;
        return;
    }
    B10_EntUpdateMatrix(pEnt);
    f32 dx = pIn->x - pEnt->m_flMat870[0][3];
    f32 dy = pIn->y - pEnt->m_flMat870[1][3];
    f32 dz = pIn->z - pEnt->m_flMat870[2][3];
    pOut->x = dx * pEnt->m_flMat870[0][0] + dy * pEnt->m_flMat870[1][0] + dz * pEnt->m_flMat870[2][0];
    pOut->y = dx * pEnt->m_flMat870[0][1] + dy * pEnt->m_flMat870[1][1] + dz * pEnt->m_flMat870[2][1];
    pOut->z = dx * pEnt->m_flMat870[0][2] + dy * pEnt->m_flMat870[1][2] + dz * pEnt->m_flMat870[2][2];
}
#pragma float_control(pop)



// ---------------------------------------------------------------------------
// Batch 13: CCvar::vfunc_38
// ---------------------------------------------------------------------------

struct B13_CvarCbEntry38
{
    void* m_pCb00;
    u32 m_n08;
    u8 m_Pad0C[0x0C];
    u8 m_Str18[0x20];
};
static_assert(sizeof(B13_CvarCbEntry38) == 0x38, "B13_CvarCbEntry38");

struct B13_CvarCbVec
{
    B13_CvarCbEntry38* m_pData00;
};

struct B13_CvarObj38
{
    u8 m_Pad00[0x130];
    B13_CvarCbVec m_Vec130;
};

extern "C" {
s32 B13_UtlVecAddToTail(B13_CvarCbVec* pVec);
void B13_UtlStrSet(void* pStr, const char* psz, s64 nLen);
}

// @decomp va=0x1405988c0 symbol=CCvar_vfunc38 status=cleaned name=CCvar::vfunc_38 subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_vfunc38(B13_CvarObj38* pThis, void* pCb, const char* pszName)
{
    s32 nIdx = B13_UtlVecAddToTail(&pThis->m_Vec130);
    pThis->m_Vec130.m_pData00[nIdx].m_pCb00 = pCb;
    pThis->m_Vec130.m_pData00[nIdx].m_n08 = 0;
    void* pDst = pThis->m_Vec130.m_pData00[nIdx].m_Str18;
    s64 nLen = 0;
    if (pszName)
        nLen = s64(strlen(pszName) + 1);
    B13_UtlStrSet(pDst, pszName, nLen);
}


// ---------------------------------------------------------------------------
// Batch 14: CCvar::vfunc_12
// ---------------------------------------------------------------------------

struct B14_ICmdExec48
{
    virtual void Pad00() = 0; virtual void Pad08() = 0; virtual void Pad10() = 0; virtual void Pad18() = 0;
    virtual void Pad20() = 0; virtual void Pad28() = 0; virtual void Pad30() = 0; virtual void Pad38() = 0;
    virtual void Pad40() = 0;
    virtual void Exec48(const char* pszCmd, s32 nFlags) = 0;
};

extern "C" {
extern u8 g_B14CmdExecBuf[8];
extern u8 g_bB14CmdReady;
void* B14_Memcpy(void* dst, const void* src, u64 n);
}

// @decomp va=0x140598430 symbol=CCvar_vfunc12 status=cleaned name=CCvar::vfunc_12 subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_vfunc12(void* pThis, const char* pszName)
{
    (void)pThis;
    u64 nLen = strlen(pszName);
    char* pBuf = (char*)_alloca(((nLen + 2) + 15) & ~(u64)15);
    pBuf[0] = '+';
    B14_Memcpy(pBuf + 1, pszName, nLen + 1);
    B14_ICmdExec48* pExec = (!g_bB14CmdReady) ? nullptr : (B14_ICmdExec48*)g_B14CmdExecBuf;
    pExec->Exec48(pBuf, 0);
}
