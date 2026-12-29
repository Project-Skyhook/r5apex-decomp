#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

// ============================================================================
// RPak, MaterialSubRect, Zip & IME Operations (subsys=files_and_rpak)
// ============================================================================

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##a) VPAD4(n##b) VPAD4(n##c) VPAD4(n##d)

extern "C" __declspec(dllimport) int32 __stdcall CloseHandle(void* h);
extern "C" __declspec(dllimport) int32 __stdcall DeleteFileA(const char* name);

// ============================================================================
// 1. 0x14038f670 CZipTemp_Reset (104B)
// ============================================================================

struct ZipTempObjSub
{
    uint8  m_pad00[0x10];
    uint8  m_Sub10[0x38];  // +0x10
    uint8  m_bReopen48;    // +0x48
    uint8  m_pad49[7];
    void*  m_hFile50;      // +0x50
    char*  m_pszPath58;    // +0x58
    uint8  m_pad60[0x10];
    uint64 m_nPathLen70;   // +0x70
    uint8  m_Sub78[0x20];  // +0x78
};
extern "C" void  ZipSub_Clear3928F0(void* sub);
extern "C" void* ZipSub_Open38F110(void* sub78, char** pPath);

// @decomp va=0x14038f670 symbol=CZipTemp_Reset status=cleaned name=CZipTemp_Reset subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZipTemp_Reset(ZipTempObjSub* self)
{
    auto* pathPtr = &self->m_pszPath58;
    ZipSub_Clear3928F0(self->m_Sub10);
    if (self->m_hFile50 != (void*)(intptr_t)-1)
    {
        CloseHandle(self->m_hFile50);
        const char* path = "";
        if (self->m_nPathLen70 != 0)
            path = self->m_pszPath58;
        DeleteFileA(path);
        self->m_hFile50 = (void*)(intptr_t)-1;
    }
    if (self->m_bReopen48)
        self->m_hFile50 = ZipSub_Open38F110(self->m_Sub78, pathPtr);
}

// ============================================================================
// 2. 0x1403b01a0 CMaterial_DeleteIfUnreferenced (32B)
// ============================================================================

class IMatSysRefreshSub
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3) VPAD16(4) VPAD16(5)
    VPAD16(6) VPAD16(7) VPAD16(8) VPAD16(9) VPAD16(10)
    VPAD4(11a) VPAD4(11b)
    virtual void Refresh5C0(void* mat) = 0; // +0x5C0
};
struct MatRefCountSub
{
    uint8 pad00[0x28];
    volatile int32 nRef28; // +0x28
};
extern "C" uint8 g_MatSysGlobalSubRaw[16];

// @decomp va=0x1403b01a0 symbol=CMaterial_DeleteIfUnreferenced status=cleaned name=CMaterial::vfunc_91 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_DeleteIfUnreferenced(MatRefCountSub* self)
{
    if (self->nRef28 <= 0)
        ((IMatSysRefreshSub*)g_MatSysGlobalSubRaw)->Refresh5C0(self);
}

// ============================================================================
// 3-20. ImeTextStore Multiple-Inheritance Adjustor Thunks (18 x 9B = 162B)
// ============================================================================

class IImeBase0 { public: virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; };
class IImeBase1 { public: virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; };
class IImeBase2 { public: virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; };
class IImeBase3 { public: virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; };
class IImeBase4 { public: virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; };
class IImeBase5 { public: virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; };
class IImeBase6 { public: virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; };

extern "C" void ImeTextStore_ImplV0(void* p);
extern "C" void ImeTextStore_ImplV1(void* p);
extern "C" void ImeTextStore_ImplV2(void* p);

class CImeTextStoreMI
    : public IImeBase0, public IImeBase1, public IImeBase2, public IImeBase3
    , public IImeBase4, public IImeBase5, public IImeBase6
{
public:
    DECOMP_NOINLINE void v0() override;
    DECOMP_NOINLINE void v1() override;
    DECOMP_NOINLINE void v2() override;
};

DECOMP_NOINLINE void CImeTextStoreMI::v0() { ImeTextStore_ImplV0(this); }
DECOMP_NOINLINE void CImeTextStoreMI::v1() { ImeTextStore_ImplV1(this); }
DECOMP_NOINLINE void CImeTextStoreMI::v2() { ImeTextStore_ImplV2(this); }

CImeTextStoreMI g_ImeTextStoreMI_Force;

// @decomp va=0x14039e320 symbol=?v0@CImeTextStoreMI@@W7EAAXXZ status=cleaned name=ImeTextStore::vfunc_0 subsys=files_and_rpak
// @decomp va=0x14039e35c symbol=?v0@CImeTextStoreMI@@WBA@EAAXXZ status=cleaned name=ImeTextStore::vfunc_0 subsys=files_and_rpak
// @decomp va=0x14039e2cc symbol=?v0@CImeTextStoreMI@@WBI@EAAXXZ status=cleaned name=ImeTextStore::vfunc_0 subsys=files_and_rpak
// @decomp va=0x14039e2fc symbol=?v0@CImeTextStoreMI@@WCA@EAAXXZ status=cleaned name=ImeTextStore::vfunc_0 subsys=files_and_rpak
// @decomp va=0x14039e32c symbol=?v0@CImeTextStoreMI@@WCI@EAAXXZ status=cleaned name=ImeTextStore::vfunc_0 subsys=files_and_rpak
// @decomp va=0x14039e374 symbol=?v0@CImeTextStoreMI@@WDA@EAAXXZ status=cleaned name=ImeTextStore::vfunc_0 subsys=files_and_rpak

// @decomp va=0x14039e344 symbol=?v1@CImeTextStoreMI@@W7EAAXXZ status=cleaned name=ImeTextStore::vfunc_1 subsys=files_and_rpak
// @decomp va=0x14039e2b4 symbol=?v1@CImeTextStoreMI@@WBA@EAAXXZ status=cleaned name=ImeTextStore::vfunc_1 subsys=files_and_rpak
// @decomp va=0x14039e2f0 symbol=?v1@CImeTextStoreMI@@WBI@EAAXXZ status=cleaned name=ImeTextStore::vfunc_1 subsys=files_and_rpak
// @decomp va=0x14039e314 symbol=?v1@CImeTextStoreMI@@WCA@EAAXXZ status=cleaned name=ImeTextStore::vfunc_1 subsys=files_and_rpak
// @decomp va=0x14039e350 symbol=?v1@CImeTextStoreMI@@WCI@EAAXXZ status=cleaned name=ImeTextStore::vfunc_1 subsys=files_and_rpak
// @decomp va=0x14039e2c0 symbol=?v1@CImeTextStoreMI@@WDA@EAAXXZ status=cleaned name=ImeTextStore::vfunc_1 subsys=files_and_rpak

// @decomp va=0x14039e368 symbol=?v2@CImeTextStoreMI@@W7EAAXXZ status=cleaned name=ImeTextStore::vfunc_2 subsys=files_and_rpak
// @decomp va=0x14039e2d8 symbol=?v2@CImeTextStoreMI@@WBA@EAAXXZ status=cleaned name=ImeTextStore::vfunc_2 subsys=files_and_rpak
// @decomp va=0x14039e308 symbol=?v2@CImeTextStoreMI@@WBI@EAAXXZ status=cleaned name=ImeTextStore::vfunc_2 subsys=files_and_rpak
// @decomp va=0x14039e338 symbol=?v2@CImeTextStoreMI@@WCA@EAAXXZ status=cleaned name=ImeTextStore::vfunc_2 subsys=files_and_rpak
// @decomp va=0x14039e380 symbol=?v2@CImeTextStoreMI@@WCI@EAAXXZ status=cleaned name=ImeTextStore::vfunc_2 subsys=files_and_rpak
// @decomp va=0x14039e2e4 symbol=?v2@CImeTextStoreMI@@WDA@EAAXXZ status=cleaned name=ImeTextStore::vfunc_2 subsys=files_and_rpak
