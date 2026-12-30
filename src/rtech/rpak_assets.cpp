#include <intrin.h>
#include "tier0/platform.h"
#include <cstring>

// ============================================================================
// RPak, MaterialSystem, SubRect Forwarding Thunks & FileSystem Small Ops
// ============================================================================

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void FS_ResolvePath(void* fs, const char** pFileName, const char** pPathID, char* outBuf);
extern "C" bool KeyValues_LoadFromFile(void* kv, void* fs, const char* fileName, const char* pathID, void* pfn);
extern "C" void Localize_ClearSub(void* sub);
extern "C" void* g_pLocalizeHook;
extern "C" void MatSys_DetachFactory(void* self);
extern "C" uint8 g_FsLockCS[40];
extern "C" void UtlVec_AddPtr(void* vec, void** elem);

struct ImeBuf94Small { uint16 m_szText[64]; uint32 m_nLen; uint8 m_pad84[0x10]; };
static_assert(sizeof(ImeBuf94Small) == 0x94, "ImeBuf94Small");
struct ImeStoreSmall { uint8 m_pad00[0x78]; ImeBuf94Small m_CompBufs[2]; ImeBuf94Small m_ReadBufs[2]; uint8 m_pad2C8[0x152A]; uint8 m_nWriteIdx; uint8 m_nReadIdx; };
static_assert(offsetof(ImeStoreSmall, m_nReadIdx) == 0x17F3, "m_nReadIdx");

class IMaterialParentThunks
{
public:
    virtual void v0() = 0; // +0x0
    virtual void v1() = 0; // +0x8
    virtual void v2() = 0; // +0x10
    virtual void v3() = 0; // +0x18
    virtual void v4() = 0; // +0x20
    virtual void v5() = 0; // +0x28
    virtual void v6() = 0; // +0x30
    virtual void v7() = 0; // +0x38
    virtual void v8() = 0; // +0x40
    virtual void v9() = 0; // +0x48
    virtual void v10() = 0; // +0x50
    virtual void v11() = 0; // +0x58
    virtual void v12() = 0; // +0x60
    virtual void v13() = 0; // +0x68
    virtual void v14() = 0; // +0x70
    virtual void v15() = 0; // +0x78
    virtual void v16() = 0; // +0x80
    virtual void v17() = 0; // +0x88
    virtual void v18() = 0; // +0x90
    virtual void v19() = 0; // +0x98
    virtual void v20() = 0; // +0xa0
    virtual void v21() = 0; // +0xa8
    virtual void v22() = 0; // +0xb0
    virtual void v23() = 0; // +0xb8
    virtual void v24() = 0; // +0xc0
    virtual void v25() = 0; // +0xc8
    virtual void v26() = 0; // +0xd0
    virtual void v27() = 0; // +0xd8
    virtual void v28() = 0; // +0xe0
    virtual void v29() = 0; // +0xe8
    virtual void v30() = 0; // +0xf0
    virtual void v31() = 0; // +0xf8
    virtual void v32() = 0; // +0x100
    virtual void v33() = 0; // +0x108
    virtual void v34() = 0; // +0x110
    virtual void v35() = 0; // +0x118
    virtual void v36() = 0; // +0x120
    virtual void v37() = 0; // +0x128
    virtual void v38() = 0; // +0x130
    virtual void v39() = 0; // +0x138
    virtual void v40() = 0; // +0x140
    virtual void v41() = 0; // +0x148
    virtual void v42() = 0; // +0x150
    virtual void v43() = 0; // +0x158
    virtual void v44() = 0; // +0x160
    virtual void v45() = 0; // +0x168
    virtual void v46() = 0; // +0x170
    virtual void v47() = 0; // +0x178
    virtual void v48() = 0; // +0x180
    virtual void v49() = 0; // +0x188
    virtual void v50() = 0; // +0x190
    virtual void v51() = 0; // +0x198
    virtual void v52() = 0; // +0x1a0
    virtual void v53() = 0; // +0x1a8
    virtual void v54() = 0; // +0x1b0
    virtual void v55() = 0; // +0x1b8
    virtual void v56() = 0; // +0x1c0
    virtual void v57() = 0; // +0x1c8
    virtual void v58() = 0; // +0x1d0
    virtual void v59() = 0; // +0x1d8
    virtual void v60() = 0; // +0x1e0
    virtual void v61() = 0; // +0x1e8
    virtual void v62() = 0; // +0x1f0
    virtual void v63() = 0; // +0x1f8
    virtual void v64() = 0; // +0x200
    virtual void v65() = 0; // +0x208
    virtual void v66() = 0; // +0x210
    virtual void v67() = 0; // +0x218
    virtual void v68() = 0; // +0x220
    virtual void v69() = 0; // +0x228
    virtual void v70() = 0; // +0x230
    virtual void v71() = 0; // +0x238
    virtual void v72() = 0; // +0x240
    virtual void v73() = 0; // +0x248
    virtual void v74() = 0; // +0x250
    virtual void v75() = 0; // +0x258
    virtual void v76() = 0; // +0x260
    virtual void v77() = 0; // +0x268
    virtual void v78() = 0; // +0x270
    virtual void v79() = 0; // +0x278
    virtual void v80() = 0; // +0x280
    virtual void v81() = 0; // +0x288
    virtual void v82() = 0; // +0x290
    virtual void v83() = 0; // +0x298
    virtual void v84() = 0; // +0x2a0
    virtual void v85() = 0; // +0x2a8
    virtual void v86() = 0; // +0x2b0
    virtual void v87() = 0; // +0x2b8
    virtual void v88() = 0; // +0x2c0
    virtual void v89() = 0; // +0x2c8
    virtual void v90() = 0; // +0x2d0
    virtual void v91() = 0; // +0x2d8
    virtual void v92() = 0; // +0x2e0
    virtual void v93() = 0; // +0x2e8
    virtual void v94() = 0; // +0x2f0
    virtual void v95() = 0; // +0x2f8
    virtual void v96() = 0; // +0x300
    virtual void v97() = 0; // +0x308
    virtual void v98() = 0; // +0x310
    virtual void v99() = 0; // +0x318
    virtual void v100() = 0; // +0x320
    virtual void v101() = 0; // +0x328
    virtual void v102() = 0; // +0x330
    virtual void v103() = 0; // +0x338
    virtual void v104() = 0; // +0x340
    virtual void v105() = 0; // +0x348
    virtual void v106() = 0; // +0x350
    virtual void v107() = 0; // +0x358
    virtual void v108() = 0; // +0x360
    virtual void v109() = 0; // +0x368
    virtual void v110() = 0; // +0x370
    virtual void v111() = 0; // +0x378
    virtual void v112() = 0; // +0x380
    virtual void v113() = 0; // +0x388
    virtual void v114() = 0; // +0x390
    virtual void v115() = 0; // +0x398
    virtual void v116() = 0; // +0x3a0
    virtual void v117() = 0; // +0x3a8
    virtual void v118() = 0; // +0x3b0
    virtual void v119() = 0; // +0x3b8
    virtual void v120() = 0; // +0x3c0
    virtual void v121() = 0; // +0x3c8
    virtual void v122() = 0; // +0x3d0
    virtual void v123() = 0; // +0x3d8
    virtual void v124() = 0; // +0x3e0
    virtual void v125() = 0; // +0x3e8
    virtual void v126() = 0; // +0x3f0
    virtual void v127() = 0; // +0x3f8
    virtual void v128() = 0; // +0x400
    virtual void v129() = 0; // +0x408
    virtual void v130() = 0; // +0x410
    virtual void v131() = 0; // +0x418
    virtual void v132() = 0; // +0x420
    virtual void v133() = 0; // +0x428
    virtual void v134() = 0; // +0x430
    virtual void v135() = 0; // +0x438
    virtual void v136(uint8 f, int32 a, int32 b, void* c) = 0; // +0x440
    virtual void v137() = 0; // +0x448
    virtual void v138() = 0; // +0x450
    virtual void v139() = 0; // +0x458
    virtual void v140() = 0; // +0x460
    virtual void v141() = 0; // +0x468
    virtual void v142() = 0; // +0x470
    virtual void v143() = 0; // +0x478
    virtual void v144() = 0; // +0x480
    virtual void v145() = 0; // +0x488
    virtual void v146() = 0; // +0x490
    virtual void v147() = 0; // +0x498
    virtual void v148() = 0; // +0x4a0
    virtual void v149() = 0; // +0x4a8
    virtual void v150() = 0; // +0x4b0
};

class CMatSubRectProxy
{
public:
    void*                  vtable;
    IMaterialParentThunks* m_pParent;
};

// @decomp va=0x140387aa0 symbol=CBaseFileSystem_LoadKeyValues status=cleaned name=CBaseFileSystem::vfunc_65 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CBaseFileSystem_LoadKeyValues(uint8* self, void* kv, int32 unused, const char* fileName, const char* pathID)
{
    char resolved[0x104];
    resolved[0] = 0;
    if (fileName) FS_ResolvePath(self, &fileName, &pathID, resolved);
    return KeyValues_LoadFromFile(kv, self ? (self + 8) : NULL, fileName, pathID, NULL);
}

// @decomp va=0x1403a5fc0 symbol=CLocalize_ShutdownHook status=cleaned name=CLocalize::vfunc_36 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CLocalize_ShutdownHook(uint8* self) { self[0x19A] = 0; Localize_ClearSub(self + 0xE0); g_pLocalizeHook = NULL; }

// @decomp va=0x1403bd4f0 symbol=CMaterialSystem_SetFactory status=cleaned name=CMaterialSystem::vfunc_91 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_SetFactory(uint8* self, void* factory) { MatSys_DetachFactory(self); *reinterpret_cast<void**>(self + 0x918) = factory; }

// @decomp va=0x1403ad570 symbol=MatVar_SetVec3AndBump status=cleaned name=MatVar_SetVec3AndBump subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatVar_SetVec3AndBump(uint8* self, float x, float y, float z) { float* dst = *reinterpret_cast<float**>(self + 0x48); dst[2] = x; dst[3] = y; dst[4] = z; uint8* f = *reinterpret_cast<uint8**>(self + 0x38); *reinterpret_cast<int32*>(self + 0x124) += (f[0x11] & 1); }

// @decomp va=0x14038d140 symbol=FsPool_UnlockBarrier status=cleaned name=FsPool_UnlockBarrier subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FsPool_UnlockBarrier() { EnterCriticalSection(g_FsLockCS); LeaveCriticalSection(g_FsLockCS); }

// @decomp va=0x1403b6060 symbol=CMaterialSubRect_MarkDirty6 status=cleaned name=CMaterialSubRect::vfunc_84 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_MarkDirty6(IMaterialParentThunks* self) { self->v136(6, 0, 0, NULL); }

// @decomp va=0x140383670 symbol=CBaseFileSystem_SyncMutex status=cleaned name=CBaseFileSystem::vfunc_50 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_SyncMutex(uint8* self) { EnterCriticalSection(self + 0x50); LeaveCriticalSection(self + 0x50); }

// @decomp va=0x1403bd3c0 symbol=CMaterialSystem_SetCallbacks4 status=cleaned name=CMaterialSystem::vfunc_64 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_SetCallbacks4(uint8* self, void* a, void* b, void* c, void* d) { *reinterpret_cast<void**>(self + 0x9E0) = d; *reinterpret_cast<void**>(self + 0x9C8) = a; *reinterpret_cast<void**>(self + 0x9D0) = b; *reinterpret_cast<void**>(self + 0x9D8) = c; }

// @decomp va=0x14039caa0 symbol=ImeTextStore_ClearReadingString status=cleaned name=ImeTextStore::vfunc_9 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ImeTextStore_ClearReadingString(ImeStoreSmall* self) { ImeBuf94Small* buf = &self->m_ReadBufs[self->m_nReadIdx]; buf->m_szText[0] = 0; buf->m_nLen = 0; }

// @decomp va=0x1403bdcd0 symbol=CMaterialSystem_AddListener status=cleaned name=CMaterialSystem::vfunc_79 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_AddListener(uint8* self, void* listener) { UtlVec_AddPtr(self + 0x940, &listener); }

// @decomp va=0x1403b4330 symbol=CMaterialGlue_GetEffectiveMaterial status=cleaned name=CMaterialGlue::vfunc_29 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialGlue_GetEffectiveMaterial(uint8* self) { void* o = *reinterpret_cast<void**>(self + 0x50); return o ? o : self; }

// @decomp va=0x1403b4790 symbol=CMaterialGlue_GetShaderGlueInfo status=cleaned name=CMaterialGlue::vfunc_96 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialGlue_GetShaderGlueInfo(uint8* self, uint64* outPtr, uint32* outCount) { *outPtr = *reinterpret_cast<uint64*>(self + 0x68); *outCount = *reinterpret_cast<uint16*>(self + 0x70); }

// @decomp va=0x1403b5250 symbol=CMaterialSubRect__vfunc_3 status=cleaned name=CMaterialSubRect::vfunc_3 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_3(CMatSubRectProxy* self) { self->m_pParent->v3(); }
// @decomp va=0x1403b5260 symbol=CMaterialSubRect__vfunc_4 status=cleaned name=CMaterialSubRect::vfunc_4 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_4(CMatSubRectProxy* self) { self->m_pParent->v4(); }
// @decomp va=0x1403b5270 symbol=CMaterialSubRect__vfunc_8 status=cleaned name=CMaterialSubRect::vfunc_8 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_8(CMatSubRectProxy* self) { self->m_pParent->v8(); }
// @decomp va=0x1403b5280 symbol=CMaterialSubRect__vfunc_7 status=cleaned name=CMaterialSubRect::vfunc_7 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_7(CMatSubRectProxy* self) { self->m_pParent->v7(); }
// @decomp va=0x1403b5290 symbol=CMaterialSubRect__vfunc_18 status=cleaned name=CMaterialSubRect::vfunc_18 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_18(CMatSubRectProxy* self) { self->m_pParent->v18(); }
// @decomp va=0x1403b52a0 symbol=CMaterialSubRect__vfunc_19 status=cleaned name=CMaterialSubRect::vfunc_19 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_19(CMatSubRectProxy* self) { self->m_pParent->v19(); }
// @decomp va=0x1403b52b0 symbol=CMaterialSubRect__vfunc_20 status=cleaned name=CMaterialSubRect::vfunc_20 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_20(CMatSubRectProxy* self) { self->m_pParent->v20(); }
// @decomp va=0x1403b52c0 symbol=CMaterialSubRect__vfunc_21 status=cleaned name=CMaterialSubRect::vfunc_21 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_21(CMatSubRectProxy* self) { self->m_pParent->v21(); }
// @decomp va=0x1403b52d0 symbol=CMaterialSubRect__vfunc_22 status=cleaned name=CMaterialSubRect::vfunc_22 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_22(CMatSubRectProxy* self) { self->m_pParent->v22(); }
// @decomp va=0x1403b52e0 symbol=CMaterialSubRect__vfunc_23 status=cleaned name=CMaterialSubRect::vfunc_23 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_23(CMatSubRectProxy* self) { self->m_pParent->v23(); }
// @decomp va=0x1403b52f0 symbol=CMaterialSubRect__vfunc_24 status=cleaned name=CMaterialSubRect::vfunc_24 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_24(CMatSubRectProxy* self) { self->m_pParent->v24(); }
// @decomp va=0x1403b5300 symbol=CMaterialSubRect__vfunc_25 status=cleaned name=CMaterialSubRect::vfunc_25 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_25(CMatSubRectProxy* self) { self->m_pParent->v25(); }
// @decomp va=0x1403b5310 symbol=CMaterialSubRect__vfunc_26 status=cleaned name=CMaterialSubRect::vfunc_26 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_26(CMatSubRectProxy* self) { self->m_pParent->v26(); }
// @decomp va=0x1403b5320 symbol=CMaterialSubRect__vfunc_33 status=cleaned name=CMaterialSubRect::vfunc_33 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_33(CMatSubRectProxy* self) { self->m_pParent->v33(); }
// @decomp va=0x1403b5330 symbol=CMaterialSubRect__vfunc_34 status=cleaned name=CMaterialSubRect::vfunc_34 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_34(CMatSubRectProxy* self) { self->m_pParent->v34(); }
// @decomp va=0x1403b5340 symbol=CMaterialSubRect__vfunc_35 status=cleaned name=CMaterialSubRect::vfunc_35 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_35(CMatSubRectProxy* self) { self->m_pParent->v35(); }
// @decomp va=0x1403b5350 symbol=CMaterialSubRect__vfunc_36 status=cleaned name=CMaterialSubRect::vfunc_36 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_36(CMatSubRectProxy* self) { self->m_pParent->v36(); }
// @decomp va=0x1403b5360 symbol=CMaterialSubRect__vfunc_37 status=cleaned name=CMaterialSubRect::vfunc_37 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_37(CMatSubRectProxy* self) { self->m_pParent->v37(); }
// @decomp va=0x1403b5370 symbol=CMaterialSubRect__vfunc_38 status=cleaned name=CMaterialSubRect::vfunc_38 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_38(CMatSubRectProxy* self) { self->m_pParent->v38(); }
// @decomp va=0x1403b5380 symbol=CMaterialSubRect__vfunc_39 status=cleaned name=CMaterialSubRect::vfunc_39 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_39(CMatSubRectProxy* self) { self->m_pParent->v39(); }
// @decomp va=0x1403b5390 symbol=CMaterialSubRect__vfunc_40 status=cleaned name=CMaterialSubRect::vfunc_40 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_40(CMatSubRectProxy* self) { self->m_pParent->v40(); }
// @decomp va=0x1403b53a0 symbol=CMaterialSubRect__vfunc_41 status=cleaned name=CMaterialSubRect::vfunc_41 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_41(CMatSubRectProxy* self) { self->m_pParent->v41(); }
// @decomp va=0x1403b53b0 symbol=CMaterialSubRect__vfunc_42 status=cleaned name=CMaterialSubRect::vfunc_42 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_42(CMatSubRectProxy* self) { self->m_pParent->v42(); }
// @decomp va=0x1403b53c0 symbol=CMaterialSubRect__vfunc_43 status=cleaned name=CMaterialSubRect::vfunc_43 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_43(CMatSubRectProxy* self) { self->m_pParent->v43(); }
// @decomp va=0x1403b53d0 symbol=CMaterialSubRect__vfunc_44 status=cleaned name=CMaterialSubRect::vfunc_44 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_44(CMatSubRectProxy* self) { self->m_pParent->v44(); }
// @decomp va=0x1403b53e0 symbol=CMaterialSubRect__vfunc_47 status=cleaned name=CMaterialSubRect::vfunc_47 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_47(CMatSubRectProxy* self) { self->m_pParent->v47(); }
// @decomp va=0x1403b53f0 symbol=CMaterialSubRect__vfunc_48 status=cleaned name=CMaterialSubRect::vfunc_48 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_48(CMatSubRectProxy* self) { self->m_pParent->v48(); }
// @decomp va=0x1403b5400 symbol=CMaterialSubRect__vfunc_49 status=cleaned name=CMaterialSubRect::vfunc_49 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_49(CMatSubRectProxy* self) { self->m_pParent->v49(); }
// @decomp va=0x1403b5410 symbol=CMaterialSubRect__vfunc_50 status=cleaned name=CMaterialSubRect::vfunc_50 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_50(CMatSubRectProxy* self) { self->m_pParent->v50(); }
// @decomp va=0x1403b5420 symbol=CMaterialSubRect__vfunc_51 status=cleaned name=CMaterialSubRect::vfunc_51 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_51(CMatSubRectProxy* self) { self->m_pParent->v51(); }
// @decomp va=0x1403b5430 symbol=CMaterialSubRect__vfunc_52 status=cleaned name=CMaterialSubRect::vfunc_52 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_52(CMatSubRectProxy* self) { self->m_pParent->v52(); }
// @decomp va=0x1403b5440 symbol=CMaterialSubRect__vfunc_53 status=cleaned name=CMaterialSubRect::vfunc_53 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_53(CMatSubRectProxy* self) { self->m_pParent->v53(); }
// @decomp va=0x1403b5450 symbol=CMaterialSubRect__vfunc_54 status=cleaned name=CMaterialSubRect::vfunc_54 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_54(CMatSubRectProxy* self) { self->m_pParent->v54(); }
// @decomp va=0x1403b5460 symbol=CMaterialSubRect__vfunc_55 status=cleaned name=CMaterialSubRect::vfunc_55 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_55(CMatSubRectProxy* self) { self->m_pParent->v55(); }
// @decomp va=0x1403b5470 symbol=CMaterialSubRect__vfunc_56 status=cleaned name=CMaterialSubRect::vfunc_56 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_56(CMatSubRectProxy* self) { self->m_pParent->v56(); }
// @decomp va=0x1403b5480 symbol=CMaterialSubRect__vfunc_57 status=cleaned name=CMaterialSubRect::vfunc_57 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_57(CMatSubRectProxy* self) { self->m_pParent->v57(); }
// @decomp va=0x1403b5490 symbol=CMaterialSubRect__vfunc_58 status=cleaned name=CMaterialSubRect::vfunc_58 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_58(CMatSubRectProxy* self) { self->m_pParent->v58(); }
// @decomp va=0x1403b54a0 symbol=CMaterialSubRect__vfunc_59 status=cleaned name=CMaterialSubRect::vfunc_59 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_59(CMatSubRectProxy* self) { self->m_pParent->v59(); }
// @decomp va=0x1403b54b0 symbol=CMaterialSubRect__vfunc_60 status=cleaned name=CMaterialSubRect::vfunc_60 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_60(CMatSubRectProxy* self) { self->m_pParent->v60(); }
// @decomp va=0x1403b54c0 symbol=CMaterialSubRect__vfunc_61 status=cleaned name=CMaterialSubRect::vfunc_61 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_61(CMatSubRectProxy* self) { self->m_pParent->v61(); }
// @decomp va=0x1403b54d0 symbol=CMaterialSubRect__vfunc_62 status=cleaned name=CMaterialSubRect::vfunc_62 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_62(CMatSubRectProxy* self) { self->m_pParent->v62(); }
// @decomp va=0x1403b54e0 symbol=CMaterialSubRect__vfunc_63 status=cleaned name=CMaterialSubRect::vfunc_63 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_63(CMatSubRectProxy* self) { self->m_pParent->v63(); }
// @decomp va=0x1403b54f0 symbol=CMaterialSubRect__vfunc_64 status=cleaned name=CMaterialSubRect::vfunc_64 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_64(CMatSubRectProxy* self) { self->m_pParent->v64(); }
// @decomp va=0x1403b5500 symbol=CMaterialSubRect__vfunc_65 status=cleaned name=CMaterialSubRect::vfunc_65 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_65(CMatSubRectProxy* self) { self->m_pParent->v65(); }
// @decomp va=0x1403b5510 symbol=CMaterialSubRect__vfunc_66 status=cleaned name=CMaterialSubRect::vfunc_66 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_66(CMatSubRectProxy* self) { self->m_pParent->v66(); }
// @decomp va=0x1403b5520 symbol=CMaterialSubRect__vfunc_67 status=cleaned name=CMaterialSubRect::vfunc_67 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_67(CMatSubRectProxy* self) { self->m_pParent->v67(); }
// @decomp va=0x1403b5530 symbol=CMaterialSubRect__vfunc_68 status=cleaned name=CMaterialSubRect::vfunc_68 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_68(CMatSubRectProxy* self) { self->m_pParent->v68(); }
// @decomp va=0x1403b5540 symbol=CMaterialSubRect__vfunc_69 status=cleaned name=CMaterialSubRect::vfunc_69 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_69(CMatSubRectProxy* self) { self->m_pParent->v69(); }
// @decomp va=0x1403b5550 symbol=CMaterialSubRect__vfunc_70 status=cleaned name=CMaterialSubRect::vfunc_70 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_70(CMatSubRectProxy* self) { self->m_pParent->v70(); }
// @decomp va=0x1403b5560 symbol=CMaterialSubRect__vfunc_71 status=cleaned name=CMaterialSubRect::vfunc_71 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_71(CMatSubRectProxy* self) { self->m_pParent->v71(); }
// @decomp va=0x1403b5570 symbol=CMaterialSubRect__vfunc_72 status=cleaned name=CMaterialSubRect::vfunc_72 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_72(CMatSubRectProxy* self) { self->m_pParent->v72(); }
// @decomp va=0x1403b5580 symbol=CMaterialSubRect__vfunc_73 status=cleaned name=CMaterialSubRect::vfunc_73 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_73(CMatSubRectProxy* self) { self->m_pParent->v73(); }
// @decomp va=0x1403b5590 symbol=CMaterialSubRect__vfunc_74 status=cleaned name=CMaterialSubRect::vfunc_74 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_74(CMatSubRectProxy* self) { self->m_pParent->v74(); }
// @decomp va=0x1403b55a0 symbol=CMaterialSubRect__vfunc_75 status=cleaned name=CMaterialSubRect::vfunc_75 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_75(CMatSubRectProxy* self) { self->m_pParent->v75(); }
// @decomp va=0x1403b55b0 symbol=CMaterialSubRect__vfunc_76 status=cleaned name=CMaterialSubRect::vfunc_76 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_76(CMatSubRectProxy* self) { self->m_pParent->v76(); }
// @decomp va=0x1403b55c0 symbol=CMaterialSubRect__vfunc_77 status=cleaned name=CMaterialSubRect::vfunc_77 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_77(CMatSubRectProxy* self) { self->m_pParent->v77(); }
// @decomp va=0x1403b55d0 symbol=CMaterialSubRect__vfunc_78 status=cleaned name=CMaterialSubRect::vfunc_78 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_78(CMatSubRectProxy* self) { self->m_pParent->v78(); }
// @decomp va=0x1403b55e0 symbol=CMaterialSubRect__vfunc_79 status=cleaned name=CMaterialSubRect::vfunc_79 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_79(CMatSubRectProxy* self) { self->m_pParent->v79(); }
// @decomp va=0x1403b55f0 symbol=CMaterialSubRect__vfunc_80 status=cleaned name=CMaterialSubRect::vfunc_80 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_80(CMatSubRectProxy* self) { self->m_pParent->v80(); }
// @decomp va=0x1403b5600 symbol=CMaterialSubRect__vfunc_81 status=cleaned name=CMaterialSubRect::vfunc_81 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_81(CMatSubRectProxy* self) { self->m_pParent->v81(); }
// @decomp va=0x1403b5610 symbol=CMaterialSubRect__vfunc_87 status=cleaned name=CMaterialSubRect::vfunc_87 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_87(CMatSubRectProxy* self) { self->m_pParent->v87(); }
// @decomp va=0x1403b5620 symbol=CMaterialSubRect__vfunc_88 status=cleaned name=CMaterialSubRect::vfunc_88 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_88(CMatSubRectProxy* self) { self->m_pParent->v88(); }
// @decomp va=0x1403b5630 symbol=CMaterialSubRect__vfunc_145 status=cleaned name=CMaterialSubRect::vfunc_145 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_145(CMatSubRectProxy* self) { self->m_pParent->v145(); }
// @decomp va=0x1403b5640 symbol=CMaterialSubRect__vfunc_143 status=cleaned name=CMaterialSubRect::vfunc_143 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_143(CMatSubRectProxy* self) { self->m_pParent->v143(); }
// @decomp va=0x1403b5650 symbol=CMaterialSubRect__vfunc_144 status=cleaned name=CMaterialSubRect::vfunc_144 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_144(CMatSubRectProxy* self) { self->m_pParent->v144(); }
// @decomp va=0x1403b5660 symbol=CMaterialSubRect__vfunc_141 status=cleaned name=CMaterialSubRect::vfunc_141 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_141(CMatSubRectProxy* self) { self->m_pParent->v141(); }
// @decomp va=0x1403b5670 symbol=CMaterialSubRect__vfunc_137 status=cleaned name=CMaterialSubRect::vfunc_137 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_137(CMatSubRectProxy* self) { self->m_pParent->v137(); }
// @decomp va=0x1403b5680 symbol=CMaterialSubRect__vfunc_138 status=cleaned name=CMaterialSubRect::vfunc_138 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_138(CMatSubRectProxy* self) { self->m_pParent->v138(); }
// @decomp va=0x1403b5690 symbol=CMaterialSubRect__vfunc_94 status=cleaned name=CMaterialSubRect::vfunc_94 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_94(CMatSubRectProxy* self) { self->m_pParent->v94(); }
// @decomp va=0x1403b56a0 symbol=CMaterialSubRect__vfunc_90 status=cleaned name=CMaterialSubRect::vfunc_90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_90(CMatSubRectProxy* self) { self->m_pParent->v90(); }
// @decomp va=0x1403b56b0 symbol=CMaterialSubRect__vfunc_31 status=cleaned name=CMaterialSubRect::vfunc_31 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_31(CMatSubRectProxy* self) { self->m_pParent->v31(); }
// @decomp va=0x1403b56c0 symbol=CMaterialSubRect__vfunc_32 status=cleaned name=CMaterialSubRect::vfunc_32 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_32(CMatSubRectProxy* self) { self->m_pParent->v32(); }
// @decomp va=0x1403b56d0 symbol=CMaterialSubRect__vfunc_95 status=cleaned name=CMaterialSubRect::vfunc_95 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_95(CMatSubRectProxy* self) { self->m_pParent->v95(); }
// @decomp va=0x1403b56e0 symbol=CMaterialSubRect__vfunc_27 status=cleaned name=CMaterialSubRect::vfunc_27 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_27(CMatSubRectProxy* self) { self->m_pParent->v27(); }
// @decomp va=0x1403b56f0 symbol=CMaterialSubRect__vfunc_28 status=cleaned name=CMaterialSubRect::vfunc_28 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_28(CMatSubRectProxy* self) { self->m_pParent->v28(); }
// @decomp va=0x1403b5700 symbol=CMaterialSubRect__vfunc_29 status=cleaned name=CMaterialSubRect::vfunc_29 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_29(CMatSubRectProxy* self) { self->m_pParent->v29(); }
// @decomp va=0x1403b5710 symbol=CMaterialSubRect__vfunc_30 status=cleaned name=CMaterialSubRect::vfunc_30 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_30(CMatSubRectProxy* self) { self->m_pParent->v30(); }
// @decomp va=0x1403b5720 symbol=CMaterialSubRect__vfunc_92 status=cleaned name=CMaterialSubRect::vfunc_92 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_92(CMatSubRectProxy* self) { self->m_pParent->v92(); }
// @decomp va=0x1403b5730 symbol=CMaterialSubRect__vfunc_93 status=cleaned name=CMaterialSubRect::vfunc_93 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_93(CMatSubRectProxy* self) { self->m_pParent->v93(); }
// @decomp va=0x1403b5740 symbol=CMaterialSubRect__vfunc_82 status=cleaned name=CMaterialSubRect::vfunc_82 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_82(CMatSubRectProxy* self) { self->m_pParent->v82(); }
// @decomp va=0x1403b5750 symbol=CMaterialSubRect__vfunc_96 status=cleaned name=CMaterialSubRect::vfunc_96 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_96(CMatSubRectProxy* self) { self->m_pParent->v96(); }
// @decomp va=0x1403b5760 symbol=CMaterialSubRect__vfunc_85 status=cleaned name=CMaterialSubRect::vfunc_85 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_85(CMatSubRectProxy* self) { self->m_pParent->v85(); }
// @decomp va=0x1403b5770 symbol=shared_vfunc_3b5770 status=cleaned name=CMatSubRectProxy::ForwardParentV17 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void shared_vfunc_3b5770(CMatSubRectProxy* self) { self->m_pParent->v17(); }
// @decomp va=0x1403b5780 symbol=CMaterialSubRect__vfunc_149 status=cleaned name=CMaterialSubRect::vfunc_149 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_149(CMatSubRectProxy* self) { self->m_pParent->v149(); }
// @decomp va=0x1403b5790 symbol=CMaterialSubRect__vfunc_150 status=cleaned name=CMaterialSubRect::vfunc_150 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_150(CMatSubRectProxy* self) { self->m_pParent->v150(); }
// @decomp va=0x1403b57a0 symbol=CMaterialSubRect__vfunc_146 status=cleaned name=CMaterialSubRect::vfunc_146 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_146(CMatSubRectProxy* self) { self->m_pParent->v146(); }
// @decomp va=0x1403b57b0 symbol=CMaterialSubRect__vfunc_147 status=cleaned name=CMaterialSubRect::vfunc_147 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_147(CMatSubRectProxy* self) { self->m_pParent->v147(); }
// @decomp va=0x1403b57c0 symbol=CMaterialSubRect__vfunc_98 status=cleaned name=CMaterialSubRect::vfunc_98 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_98(CMatSubRectProxy* self) { self->m_pParent->v98(); }
// @decomp va=0x1403b6600 symbol=CMaterialSubRect__vfunc_102 status=cleaned name=CMaterialSubRect::vfunc_102 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_102(CMatSubRectProxy* self) { self->m_pParent->v102(); }

// ============================================================================
// Additional Verified Helpers
// ============================================================================

extern "C" uint32 g_val_14171A9B0;
extern "C" uint32 g_val_163F0F324;
extern "C" uint32 g_val_163F0F320;
extern "C" uint32 g_val_163F0F328;
extern "C" uint64 g_set_167170C88;
extern "C" uint64 g_val_1671FC8B8;
extern "C" uint8 g_ptr_1635A3FC0[16];
extern "C" uint8 g_ptr_14171A9B8[16];
extern "C" uint8 g_ptr_1696A9F60[16];
extern "C" uint8 g_ptr_1635A6390[16];
extern "C" uint8 g_ptr_1635A6508[16];
extern "C" uint8 g_ptr_14C1DB068[16];
extern "C" uint8 g_set_1671061C6;
extern "C" uint8 g_set_14C198A9A;
extern "C" uint8 g_set_14C19A625;
extern "C" uint8 g_set_141718B1A;
extern "C" uint8 g_val_141718B1A;
extern "C" uint8 g_val_14D3F143C;
extern "C" void fn_tgt_140399E10();
extern "C" void fn_tgt_140384330();
extern "C" void fn_tgt_140385980();
extern "C" void fn_tgt_140480740(uint8*);
extern "C" void fn_tgt_140390F70(uint8*);
extern "C" void fn_tgt_1403911E0(uint8*);
extern "C" void fn_tgt_14038F670(uint8*);
extern "C" void fn_tgt_14039e2b4(uint8*);
extern "C" void fn_tgt_14039e2c0(uint8*);
extern "C" void fn_tgt_14039e2cc(uint8*);
extern "C" void fn_tgt_14039e2d8(uint8*);
extern "C" void fn_tgt_14039e2e4(uint8*);
extern "C" void fn_tgt_14039e2f0(uint8*);
extern "C" void fn_tgt_14039e2fc(uint8*);
extern "C" void fn_tgt_14039e308(uint8*);
extern "C" void fn_tgt_14039e314(uint8*);
extern "C" void fn_tgt_14039e320(uint8*);
extern "C" void fn_tgt_14039e32c(uint8*);
extern "C" void fn_tgt_14039e338(uint8*);
extern "C" void fn_tgt_14039e344(uint8*);
extern "C" void fn_tgt_14039e350(uint8*);
extern "C" void fn_tgt_14039e35c(uint8*);
extern "C" void fn_tgt_14039e368(uint8*);
extern "C" void fn_tgt_14039e374(uint8*);
extern "C" void fn_tgt_14039e380(uint8*);
extern "C" void fn_tgt_1403A1C50();
extern "C" void fn_tgt_1403AB3C0();
extern "C" void fn_tgt_1403B3720();
extern "C" void fn_tgt_1403B20E0(uint8*);

// @decomp va=0x14037ff80 symbol=CBaseFileSystem__vfunc_78_14037ff80 status=cleaned name=CBaseFileSystem::vfunc_78 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem__vfunc_78_14037ff80() { g_set_1671061C6 = (uint8)0x1ULL; }
// @decomp va=0x14037ff90 symbol=CBaseFileSystem__vfunc_79_14037ff90 status=cleaned name=CBaseFileSystem::vfunc_79 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem__vfunc_79_14037ff90() { g_set_1671061C6 = (uint8)0x2ULL; }
// @decomp va=0x140380070 symbol=CBaseFileSystem__vfunc_87_140380070 status=cleaned name=CBaseFileSystem::vfunc_87 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem__vfunc_87_140380070() { fn_tgt_140399E10(); }
// @decomp va=0x140380080 symbol=CBaseFileSystem__vfunc_100_140380080 status=cleaned name=CBaseFileSystem::vfunc_100 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CBaseFileSystem__vfunc_100_140380080() { return g_val_14171A9B0; }
// @decomp va=0x140380220 symbol=CBaseFileSystem__vfunc_86_140380220 status=cleaned name=CBaseFileSystem::vfunc_86 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem__vfunc_86_140380220(void* self, uint64 v) { g_set_167170C88 = v; }
// @decomp va=0x140380230 symbol=CBaseFileSystem__vfunc_84_140380230 status=cleaned name=CBaseFileSystem::vfunc_84 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem__vfunc_84_140380230(void* self, uint8 v) { g_set_14C198A9A = v; }
// @decomp va=0x140381980 symbol=CZipPackFile__vfunc_10_140381980 status=cleaned name=CZipPackFile::vfunc_10 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CZipPackFile__vfunc_10_140381980(const uint8* self) { return *reinterpret_cast<const uint32*>(self + 0x144); }
// @decomp va=0x1403842b0 symbol=CBaseFileSystem__vfunc_97_1403842b0 status=cleaned name=CBaseFileSystem::vfunc_97 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CBaseFileSystem__vfunc_97_1403842b0() { return g_ptr_1635A3FC0; }
// @decomp va=0x140384790 symbol=CBaseFileSystem__vfunc_12_140384790 status=cleaned name=CBaseFileSystem::vfunc_12 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem__vfunc_12_140384790() { fn_tgt_140384330(); }
// @decomp va=0x140387a90 symbol=CBaseFileSystem__vfunc_60_140387a90 status=cleaned name=CBaseFileSystem::vfunc_60 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem__vfunc_60_140387a90() { fn_tgt_140385980(); }
// @decomp va=0x14038bdf0 symbol=CBaseFileSystem__vfunc_51_14038bdf0 status=cleaned name=CBaseFileSystem::vfunc_51 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem__vfunc_51_14038bdf0(uint8* self, uint64 v) { *reinterpret_cast<uint64*>(self + 0x1E8) = v; }
// @decomp va=0x14038be00 symbol=CBaseFileSystem__vfunc_52_14038be00 status=cleaned name=CBaseFileSystem::vfunc_52 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem__vfunc_52_14038be00(uint8* self, uint32 v) { *reinterpret_cast<uint32*>(self + 0x1E0) = v; }
// @decomp va=0x14038be10 symbol=CBaseFileSystem__vfunc_58_14038be10 status=cleaned name=CBaseFileSystem::vfunc_58 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint8* CBaseFileSystem__vfunc_58_14038be10(uint8* self) { return self + 0x170; }
// @decomp va=0x14038c7f0 symbol=CBaseFileSystem__vfunc_62_14038c7f0 status=cleaned name=CBaseFileSystem::vfunc_62 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem__vfunc_62_14038c7f0(uint8* self) { fn_tgt_140480740(self + 0x1F0); }
// @decomp va=0x140392300 symbol=CZip__vfunc_3_140392300 status=cleaned name=CZip::vfunc_3 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZip__vfunc_3_140392300(uint8* self) { fn_tgt_140390F70(self + 0x8); }
// @decomp va=0x140392310 symbol=CZip__vfunc_5_140392310 status=cleaned name=CZip::vfunc_5 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZip__vfunc_5_140392310(uint8* self) { fn_tgt_1403911E0(self + 0x8); }
// @decomp va=0x1403923f0 symbol=CZip__vfunc_0_1403923f0 status=cleaned name=CZip::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZip__vfunc_0_1403923f0(uint8* self) { fn_tgt_14038F670(self + 0x8); }
// @decomp va=0x14039c630 symbol=ImeTextStore__vfunc_2_14039c630 status=cleaned name=ImeTextStore::vfunc_2 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 ImeTextStore__vfunc_2_14039c630(const uint8* self) { return *reinterpret_cast<const uint16*>(self + 0x17E4); }
// @decomp va=0x14039cfa0 symbol=ImeTextStore__vfunc_8_14039cfa0 status=cleaned name=ImeTextStore::vfunc_8 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 ImeTextStore__vfunc_8_14039cfa0() { return 0x80004001u; }
// @decomp va=0x14039e480 symbol=CInputStackSystem__vfunc_6_14039e480 status=cleaned name=CInputStackSystem::vfunc_6 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CInputStackSystem__vfunc_6_14039e480() { return g_ptr_14171A9B8; }
// @decomp va=0x14039f100 symbol=CInputSystem__vfunc_10_14039f100 status=cleaned name=CInputSystem::vfunc_10 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem__vfunc_10_14039f100(uint8* self, uint8 v) { *reinterpret_cast<uint8*>(self + 0x18) = v; }
// @decomp va=0x14039f110 symbol=CInputSystem__vfunc_11_14039f110 status=cleaned name=CInputSystem::vfunc_11 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem__vfunc_11_14039f110(uint8* self, uint8 v) { *reinterpret_cast<uint8*>(self + 0x19) = v; }
// @decomp va=0x1403a0120 symbol=CInputSystem__vfunc_20_1403a0120 status=cleaned name=CInputSystem::vfunc_20 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CInputSystem__vfunc_20_1403a0120(const uint8* self) { return *reinterpret_cast<const uint32*>(self + 0xCEC); }
// @decomp va=0x1403a0130 symbol=CInputSystem__vfunc_12_1403a0130 status=cleaned name=CInputSystem::vfunc_12 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CInputSystem__vfunc_12_1403a0130(const uint8* self) { return *reinterpret_cast<const uint32*>(self + 0xCD8); }
// @decomp va=0x1403a05b0 symbol=CInputSystem__vfunc_39_1403a05b0 status=cleaned name=CInputSystem::vfunc_39 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem__vfunc_39_1403a05b0(uint8* self, uint8 v) { *reinterpret_cast<uint8*>(self + 0x1C) = v; }
// @decomp va=0x1403a05c0 symbol=CInputSystem__vfunc_40_1403a05c0 status=cleaned name=CInputSystem::vfunc_40 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem__vfunc_40_1403a05c0(uint8* self, uint8 v) { *reinterpret_cast<uint8*>(self + 0x1D) = v; }
// @decomp va=0x1403a1db0 symbol=sub_1403a1db0_1403a1db0 status=cleaned name=CLocalize::ForwardThunk subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void sub_1403a1db0_1403a1db0() { fn_tgt_1403A1C50(); }
// @decomp va=0x1403a3dc0 symbol=CLocalize__vfunc_31_1403a3dc0 status=cleaned name=CLocalize::vfunc_31 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CLocalize__vfunc_31_1403a3dc0(uint8* self, uint64 v) { *reinterpret_cast<uint64*>(self + 0x118) = v; }
// @decomp va=0x1403a6140 symbol=shared_vfunc_3a6140_1403a6140 status=cleaned name=GetU32Field_0xD8 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 shared_vfunc_3a6140_1403a6140(const uint8* self) { return *reinterpret_cast<const uint32*>(self + 0xD8); }
// @decomp va=0x1403aaf40 symbol=sub_1403aaf40_1403aaf40 status=cleaned name=CMaterial::SetGlobalFlag subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void sub_1403aaf40_1403aaf40(uint8 v) { g_set_14C19A625 = v; }
// @decomp va=0x1403ab470 symbol=CMaterial__vfunc_83_1403ab470 status=cleaned name=CMaterial::vfunc_83 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial__vfunc_83_1403ab470() { fn_tgt_1403AB3C0(); }
// @decomp va=0x1403ab4d0 symbol=CMaterial__vfunc_150_1403ab4d0 status=cleaned name=CMaterial::vfunc_150 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CMaterial__vfunc_150_1403ab4d0(const uint8* self) { return *reinterpret_cast<const uint32*>(self + 0x124); }
// @decomp va=0x1403adf40 symbol=CMaterial__vfunc_1_1403adf40 status=cleaned name=CMaterial::vfunc_1 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint8 CMaterial__vfunc_1_1403adf40(const uint8* self) { return *reinterpret_cast<const uint8*>(self + 0x52); }
// @decomp va=0x1403ae040 symbol=CMaterial__vfunc_133_1403ae040 status=cleaned name=CMaterial::vfunc_133 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial__vfunc_133_1403ae040(uint8* self, uint16 v) { *reinterpret_cast<uint16*>(self + 0x24) = v; }
// @decomp va=0x1403ae050 symbol=CMaterial__vfunc_16_1403ae050 status=cleaned name=CMaterial::vfunc_16 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 CMaterial__vfunc_16_1403ae050(const uint8* self) { return *reinterpret_cast<const uint16*>(self + 0x24); }
// @decomp va=0x1403b3710 symbol=CShaderGlue__vfunc_2_1403b3710 status=cleaned name=CShaderGlue::vfunc_2 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CShaderGlue__vfunc_2_1403b3710() { return g_ptr_1696A9F60; }
// @decomp va=0x1403b4190 symbol=CMaterialGlue__vfunc_1_1403b4190 status=cleaned name=CMaterialGlue::vfunc_1 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint8 CMaterialGlue__vfunc_1_1403b4190(const uint8* self) { return *reinterpret_cast<const uint8*>(self + 0xF2); }
// @decomp va=0x1403b4230 symbol=CMaterialGlue__vfunc_5_1403b4230 status=cleaned name=CMaterialGlue::vfunc_5 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 CMaterialGlue__vfunc_5_1403b4230(const uint8* self) { return *reinterpret_cast<const uint16*>(self + 0x72); }
// @decomp va=0x1403b4240 symbol=CMaterialGlue__vfunc_6_1403b4240 status=cleaned name=CMaterialGlue::vfunc_6 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 CMaterialGlue__vfunc_6_1403b4240(const uint8* self) { return *reinterpret_cast<const uint16*>(self + 0x74); }
// @decomp va=0x1403b4250 symbol=CMaterialGlue__vfunc_7_1403b4250 status=cleaned name=CMaterialGlue::vfunc_7 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 CMaterialGlue__vfunc_7_1403b4250(const uint8* self) { return *reinterpret_cast<const uint16*>(self + 0xF0); }
// @decomp va=0x1403b4260 symbol=CMaterialGlue__vfunc_8_1403b4260 status=cleaned name=CMaterialGlue::vfunc_8 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint64 CMaterialGlue__vfunc_8_1403b4260(const uint8* self) { return *reinterpret_cast<const uint64*>(self + 0xF8); }
// @decomp va=0x1403b4660 symbol=CMaterialGlue__vfunc_90_1403b4660 status=cleaned name=CMaterialGlue::vfunc_90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* CMaterialGlue__vfunc_90_1403b4660() { return "Uber"; }
// @decomp va=0x1403b4860 symbol=CMaterialGlue__vfunc_114_1403b4860 status=cleaned name=CMaterialGlue::vfunc_114 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialGlue__vfunc_114_1403b4860() { return g_ptr_1635A6390; }
// @decomp va=0x1403b4870 symbol=CMaterialGlue__vfunc_138_1403b4870 status=cleaned name=CMaterialGlue::vfunc_138 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint64 CMaterialGlue__vfunc_138_1403b4870(const uint8* self) { return *reinterpret_cast<const uint64*>(self + 0x58); }
// @decomp va=0x1403b51a0 symbol=sub_1403b51a0_1403b51a0 status=cleaned name=CMaterialSubRect::ForwardThunk subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void sub_1403b51a0_1403b51a0() { fn_tgt_1403B3720(); }
// @decomp va=0x1403b5b00 symbol=CMaterialSubRect__vfunc_1_1403b5b00 status=cleaned name=CMaterialSubRect::vfunc_1 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint8 CMaterialSubRect__vfunc_1_1403b5b00(const uint8* self) { return *reinterpret_cast<const uint8*>(self + 0x5A); }
// @decomp va=0x1403b5b90 symbol=CMaterialSubRect__vfunc_133_1403b5b90 status=cleaned name=CMaterialSubRect::vfunc_133 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect__vfunc_133_1403b5b90(uint8* self, uint16 v) { *reinterpret_cast<uint16*>(self + 0x30) = v; }
// @decomp va=0x1403b5ba0 symbol=CMaterialSubRect__vfunc_16_1403b5ba0 status=cleaned name=CMaterialSubRect::vfunc_16 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 CMaterialSubRect__vfunc_16_1403b5ba0(const uint8* self) { return *reinterpret_cast<const uint16*>(self + 0x30); }
// @decomp va=0x1403b5bb0 symbol=CMaterialSubRect__vfunc_131_1403b5bb0 status=cleaned name=CMaterialSubRect::vfunc_131 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 CMaterialSubRect__vfunc_131_1403b5bb0(const uint8* self) { return *reinterpret_cast<const int16*>(self + 0x32); }
// @decomp va=0x1403b6f00 symbol=CMatQueuedRenderContext__vfunc_195_1403b6f00 status=cleaned name=CMatQueuedRenderContext::vfunc_195 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext__vfunc_195_1403b6f00(uint8* self, float v) { *reinterpret_cast<float*>(self + 0xA8) = v; }
// @decomp va=0x1403b6f20 symbol=shared_vfunc_3b6f20_1403b6f20 status=cleaned name=GetU64Field_0x50 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint64 shared_vfunc_3b6f20_1403b6f20(const uint8* self) { return *reinterpret_cast<const uint64*>(self + 0x50); }
// @decomp va=0x1403b6f30 symbol=CMatRenderContextBase__vfunc_17_1403b6f30 status=cleaned name=CMatRenderContextBase::vfunc_17 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatRenderContextBase__vfunc_17_1403b6f30(uint8* self, uint64 v) { *reinterpret_cast<uint64*>(self + 0x50) = v; }
// @decomp va=0x1403ba120 symbol=CMaterialSystem__vfunc_186_1403ba120 status=cleaned name=CMaterialSystem::vfunc_186 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint64 CMaterialSystem__vfunc_186_1403ba120(const uint8* self) { return *reinterpret_cast<const uint64*>(self + 0x9E8); }
// @decomp va=0x1403ba2a0 symbol=CMaterialSystem__vfunc_109_1403ba2a0 status=cleaned name=CMaterialSystem::vfunc_109 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 CMaterialSystem__vfunc_109_1403ba2a0(const uint8* self) { return *reinterpret_cast<const uint16*>(self + 0x3F2); }
// @decomp va=0x1403ba2b0 symbol=CMaterialSystem__vfunc_183_1403ba2b0 status=cleaned name=CMaterialSystem::vfunc_183 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem__vfunc_183_1403ba2b0(uint8* self) { fn_tgt_1403B20E0(self + 0x3D0); }
// @decomp va=0x1403ba4f0 symbol=CMaterialSystem__vfunc_144_1403ba4f0 status=cleaned name=CMaterialSystem::vfunc_144 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CMaterialSystem__vfunc_144_1403ba4f0(const uint8* self) { return *reinterpret_cast<const uint32*>(self + 0x460); }
// @decomp va=0x1403ba560 symbol=CMaterialSystem__vfunc_182_1403ba560 status=cleaned name=CMaterialSystem::vfunc_182 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint64 CMaterialSystem__vfunc_182_1403ba560(const uint8* self) { return *reinterpret_cast<const uint64*>(self + 0x788); }
// @decomp va=0x1403ba780 symbol=CMaterialSystem__vfunc_29_1403ba780 status=cleaned name=CMaterialSystem::vfunc_29 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialSystem__vfunc_29_1403ba780() { return g_ptr_1635A6508; }
// @decomp va=0x1403bca10 symbol=CMaterialSystem__vfunc_11_1403bca10 status=cleaned name=CMaterialSystem::vfunc_11 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem__vfunc_11_1403bca10(void* self, uint8 v) { g_set_141718B1A = v; }
// @decomp va=0x1403bca20 symbol=CMaterialSystem__vfunc_12_1403bca20 status=cleaned name=CMaterialSystem::vfunc_12 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint8 CMaterialSystem__vfunc_12_1403bca20() { return g_val_141718B1A; }
// @decomp va=0x1403bcee0 symbol=CMaterialSystem__vfunc_17_1403bcee0 status=cleaned name=CMaterialSystem::vfunc_17 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem__vfunc_17_1403bcee0(uint8* self) { *reinterpret_cast<uint64*>(self + 0x918) = (uint64)0x0ULL; }
// @decomp va=0x1403bd300 symbol=CMaterialSystem__vfunc_34_1403bd300 status=cleaned name=CMaterialSystem::vfunc_34 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CMaterialSystem__vfunc_34_1403bd300() { return g_val_163F0F324; }
// @decomp va=0x1403bd4e0 symbol=CMaterialSystem__vfunc_90_1403bd4e0 status=cleaned name=CMaterialSystem::vfunc_90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint64 CMaterialSystem__vfunc_90_1403bd4e0(const uint8* self) { return *reinterpret_cast<const uint64*>(self + 0x918); }
// @decomp va=0x1403bd540 symbol=CMaterialSystem__vfunc_143_1403bd540 status=cleaned name=CMaterialSystem::vfunc_143 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint8 CMaterialSystem__vfunc_143_1403bd540() { return g_val_14D3F143C; }
// @decomp va=0x1403bd590 symbol=CMaterialSystem__vfunc_32_1403bd590 status=cleaned name=CMaterialSystem::vfunc_32 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CMaterialSystem__vfunc_32_1403bd590() { return g_val_163F0F320; }
// @decomp va=0x1403bd5a0 symbol=CMaterialSystem__vfunc_33_1403bd5a0 status=cleaned name=CMaterialSystem::vfunc_33 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CMaterialSystem__vfunc_33_1403bd5a0() { return g_val_163F0F328; }
// @decomp va=0x1403bd740 symbol=CMaterialSystem__vfunc_48_1403bd740 status=cleaned name=CMaterialSystem::vfunc_48 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialSystem__vfunc_48_1403bd740() { return g_ptr_14C1DB068; }
// @decomp va=0x1403bedc0 symbol=CMaterialSystem__vfunc_119_1403bedc0 status=cleaned name=CMaterialSystem::vfunc_119 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint64 CMaterialSystem__vfunc_119_1403bedc0() { return g_val_1671FC8B8; }

// ============================================================================
// Additional Verified Leaf Helpers, Bitfield Accessors & VCall Thunks
// ============================================================================
class IAuto2VCall {
public:
    virtual void* v0() = 0;
    virtual void* v1() = 0;
    virtual void* v2() = 0;
    virtual void* v3() = 0;
    virtual void* v4() = 0;
    virtual void* v5() = 0;
    virtual void* v6() = 0;
    virtual void* v7() = 0;
    virtual void* v8() = 0;
    virtual void* v9() = 0;
    virtual void* v10() = 0;
    virtual void* v11() = 0;
    virtual void* v12() = 0;
    virtual void* v13() = 0;
    virtual void* v14() = 0;
    virtual void* v15() = 0;
    virtual void* v16() = 0;
    virtual void* v17() = 0;
    virtual void* v18() = 0;
    virtual void* v19() = 0;
    virtual void* v20() = 0;
    virtual void* v21() = 0;
    virtual void* v22() = 0;
    virtual void* v23() = 0;
    virtual void* v24() = 0;
    virtual void* v25() = 0;
    virtual void* v26() = 0;
    virtual void* v27() = 0;
    virtual void* v28() = 0;
    virtual void* v29() = 0;
    virtual void* v30() = 0;
    virtual void* v31() = 0;
    virtual void* v32() = 0;
    virtual void* v33() = 0;
    virtual void* v34() = 0;
    virtual void* v35() = 0;
    virtual void* v36() = 0;
    virtual void* v37() = 0;
    virtual void* v38() = 0;
    virtual void* v39() = 0;
    virtual void* v40() = 0;
    virtual void* v41() = 0;
    virtual void* v42() = 0;
    virtual void* v43() = 0;
    virtual void* v44() = 0;
    virtual void* v45() = 0;
    virtual void* v46() = 0;
    virtual void* v47() = 0;
    virtual void* v48() = 0;
    virtual void* v49() = 0;
    virtual void* v50() = 0;
    virtual void* v51() = 0;
    virtual void* v52() = 0;
    virtual void* v53() = 0;
    virtual void* v54() = 0;
    virtual void* v55() = 0;
    virtual void* v56() = 0;
    virtual void* v57() = 0;
    virtual void* v58() = 0;
    virtual void* v59() = 0;
    virtual void* v60() = 0;
    virtual void* v61() = 0;
    virtual void* v62() = 0;
    virtual void* v63() = 0;
    virtual void* v64() = 0;
    virtual void* v65() = 0;
    virtual void* v66() = 0;
    virtual void* v67() = 0;
    virtual void* v68() = 0;
    virtual void* v69() = 0;
    virtual void* v70() = 0;
    virtual void* v71() = 0;
    virtual void* v72() = 0;
    virtual void* v73() = 0;
    virtual void* v74() = 0;
    virtual void* v75() = 0;
    virtual void* v76() = 0;
    virtual void* v77() = 0;
    virtual void* v78() = 0;
    virtual void* v79() = 0;
    virtual void* v80() = 0;
    virtual void* v81() = 0;
    virtual void* v82() = 0;
    virtual void* v83() = 0;
    virtual void* v84() = 0;
    virtual void* v85() = 0;
    virtual void* v86() = 0;
    virtual void* v87() = 0;
    virtual void* v88() = 0;
    virtual void* v89() = 0;
    virtual void* v90() = 0;
    virtual void* v91() = 0;
    virtual void* v92() = 0;
    virtual void* v93() = 0;
    virtual void* v94() = 0;
    virtual void* v95() = 0;
    virtual void* v96() = 0;
    virtual void* v97() = 0;
    virtual void* v98() = 0;
    virtual void* v99() = 0;
    virtual void* v100() = 0;
    virtual void* v101() = 0;
    virtual void* v102() = 0;
    virtual void* v103() = 0;
    virtual void* v104() = 0;
    virtual void* v105() = 0;
    virtual void* v106() = 0;
    virtual void* v107() = 0;
    virtual void* v108() = 0;
    virtual void* v109() = 0;
    virtual void* v110() = 0;
    virtual void* v111() = 0;
    virtual void* v112() = 0;
    virtual void* v113() = 0;
    virtual void* v114() = 0;
    virtual void* v115() = 0;
    virtual void* v116() = 0;
    virtual void* v117() = 0;
    virtual void* v118() = 0;
    virtual void* v119() = 0;
    virtual void* v120() = 0;
    virtual void* v121() = 0;
    virtual void* v122() = 0;
    virtual void* v123() = 0;
    virtual void* v124() = 0;
    virtual void* v125() = 0;
    virtual void* v126() = 0;
    virtual void* v127() = 0;
    virtual void* v128() = 0;
    virtual void* v129() = 0;
    virtual void* v130() = 0;
    virtual void* v131() = 0;
    virtual void* v132() = 0;
    virtual void* v133() = 0;
    virtual void* v134() = 0;
    virtual void* v135() = 0;
    virtual void* v136() = 0;
    virtual void* v137() = 0;
    virtual void* v138() = 0;
    virtual void* v139() = 0;
    virtual void* v140() = 0;
    virtual void* v141() = 0;
    virtual void* v142() = 0;
    virtual void* v143() = 0;
    virtual void* v144() = 0;
    virtual void* v145() = 0;
    virtual void* v146() = 0;
    virtual void* v147() = 0;
    virtual void* v148() = 0;
    virtual void* v149() = 0;
    virtual void* v150() = 0;
    virtual void* v151() = 0;
    virtual void* v152() = 0;
    virtual void* v153() = 0;
    virtual void* v154() = 0;
    virtual void* v155() = 0;
    virtual void* v156() = 0;
    virtual void* v157() = 0;
    virtual void* v158() = 0;
    virtual void* v159() = 0;
    virtual void* v160() = 0;
    virtual void* v161() = 0;
    virtual void* v162() = 0;
    virtual void* v163() = 0;
    virtual void* v164() = 0;
    virtual void* v165() = 0;
    virtual void* v166() = 0;
    virtual void* v167() = 0;
    virtual void* v168() = 0;
    virtual void* v169() = 0;
    virtual void* v170() = 0;
    virtual void* v171() = 0;
    virtual void* v172() = 0;
    virtual void* v173() = 0;
    virtual void* v174() = 0;
    virtual void* v175() = 0;
    virtual void* v176() = 0;
    virtual void* v177() = 0;
    virtual void* v178() = 0;
    virtual void* v179() = 0;
    virtual void* v180() = 0;
    virtual void* v181() = 0;
    virtual void* v182() = 0;
    virtual void* v183() = 0;
    virtual void* v184() = 0;
    virtual void* v185() = 0;
    virtual void* v186() = 0;
    virtual void* v187() = 0;
    virtual void* v188() = 0;
    virtual void* v189() = 0;
    virtual void* v190() = 0;
    virtual void* v191() = 0;
    virtual void* v192() = 0;
    virtual void* v193() = 0;
    virtual void* v194() = 0;
    virtual void* v195() = 0;
    virtual void* v196() = 0;
    virtual void* v197() = 0;
    virtual void* v198() = 0;
    virtual void* v199() = 0;
};
class IAuto2VCallP {
public:
    virtual void v0() = 0;
    virtual void* vp1(void*) = 0;
};
class IAuto2VCallI {
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void* vi8(int32) = 0;
};
extern "C" {
    void* FileSystem_Query_140458F60(void*);
    void Precache_140399F80(void*);
    void CInputSystem_SetCaptureWindow(void*, void*);
    void CMaterial_vfunc_135(void*);
    bool Material_QueryFlag_1403AE6E0(void*, const char*);
    void RefreshMaterials_1403B3720();
    void ShaderDevice_SetWindowMode(bool);
    extern int32 g_FileCounter_14171A578;
    extern uint8 g_FileSystemFlag_1671061C6;
    extern int32 g_FileIndices_167171340[256];
    extern uint8 g_MaterialFlag_167171C49;
    extern int32 g_MaterialMode_14171A9B4;
    extern int32 g_MaterialState_1635A72B8;
}

// @decomp va=0x140364680 symbol=Auto2_fil_140364680 status=cleaned name=RTech::IncrementCounter subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_140364680()
{
    ++g_FileCounter_14171A578;
}

// @decomp va=0x14037f2a0 symbol=Auto2_fil_14037f2a0 status=cleaned name=CBaseFileSystem::vfunc_10 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_14037f2a0()
{
    return FileSystem_Query_140458F60(nullptr);
}

// @decomp va=0x14037f2b0 symbol=Auto2_fil_14037f2b0 status=cleaned name=CBaseFileSystem::vfunc_11 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_14037f2b0(void* self, void* a)
{
    return FileSystem_Query_140458F60(a);
}

// @decomp va=0x14037ff70 symbol=Auto2_fil_14037ff70 status=cleaned name=CBaseFileSystem::vfunc_80 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_14037ff70()
{
    return g_FileSystemFlag_1671061C6 != 0;
}

// @decomp va=0x140380090 symbol=Auto2_fil_140380090 status=cleaned name=CBaseFileSystem::vfunc_81 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_140380090(void* self, void* a)
{
    return Precache_140399F80(a);
}

// @decomp va=0x14038c830 symbol=Auto2_fil_14038c830 status=cleaned name=CBaseFileSystem::vfunc_102 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 Auto2_fil_14038c830(void* self, const uint16* p)
{
    return *p;
}

// @decomp va=0x14038e0e0 symbol=Auto2_fil_14038e0e0 status=cleaned name=CFileSystem_Stdio::vfunc_109 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_14038e0e0(void* self, IAuto2VCallP* obj, void* arg)
{
    return obj->vp1(arg);
}

// @decomp va=0x14038e230 symbol=Auto2_fil_14038e230 status=cleaned name=CFileSystem_Stdio::vfunc_112 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_14038e230(void* self, IAuto2VCall* obj)
{
    return obj->v4();
}

// @decomp va=0x14038e240 symbol=Auto2_fil_14038e240 status=cleaned name=CFileSystem_Stdio::vfunc_113 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_14038e240(void* self, IAuto2VCall* obj)
{
    return obj->v5();
}

// @decomp va=0x14038e2f0 symbol=Auto2_fil_14038e2f0 status=cleaned name=CFileSystem_Stdio::vfunc_115 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_14038e2f0(void* self, void* a, void* b, IAuto2VCall* obj)
{
    return obj->v7();
}

// @decomp va=0x14038e300 symbol=Auto2_fil_14038e300 status=cleaned name=CFileSystem_Stdio::vfunc_116 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_14038e300(void* self, IAuto2VCallI* obj, int32 arg)
{
    return obj->vi8(arg);
}

// @decomp va=0x14038e330 symbol=Auto2_fil_14038e330 status=cleaned name=CFileSystem_Stdio::vfunc_118 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_14038e330(void* self, IAuto2VCall* obj)
{
    return obj->v10();
}

// @decomp va=0x14038e340 symbol=Auto2_fil_14038e340 status=cleaned name=CFileSystem_Stdio::vfunc_119 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_14038e340(void* self, IAuto2VCall* obj)
{
    return obj->v11();
}

// @decomp va=0x14038e350 symbol=Auto2_fil_14038e350 status=cleaned name=CFileSystem_Stdio::vfunc_120 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_14038e350(void* self, void* a, void* b, IAuto2VCall* obj)
{
    return obj->v12();
}

// @decomp va=0x14038e420 symbol=Auto2_fil_14038e420 status=cleaned name=CFileSystem_Stdio::vfunc_126 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_14038e420(void* self, IAuto2VCall* obj)
{
    return obj->v13();
}

// @decomp va=0x14038e430 symbol=Auto2_fil_14038e430 status=cleaned name=CFileSystem_Stdio::vfunc_44 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_14038e430(void* self, void* a, uint32* b, uint8* c)
{
    *b = 0;
    *c = 1;
    return true;
}

// @decomp va=0x14039cc70 symbol=Auto2_fil_14039cc70 status=cleaned name=ImeTextStore::vfunc_1 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 Auto2_fil_14039cc70(uint8* self)
{
    return ++self[0x17df];
}

// @decomp va=0x14039cc80 symbol=Auto2_fil_14039cc80 status=cleaned name=ImeTextStore::vfunc_2 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 Auto2_fil_14039cc80(uint8* self)
{
    return --self[0x17df];
}

// @decomp va=0x14039cf90 symbol=Auto2_fil_14039cf90 status=cleaned name=ImeTextStore::vfunc_3 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 Auto2_fil_14039cf90(void* self, void* a, void* b, int32* out)
{
    if (out) *out = 0;
    return 0;
}

// @decomp va=0x14039d020 symbol=Auto2_fil_14039d020 status=cleaned name=ImeTextStore::vfunc_7 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 Auto2_fil_14039d020(const uint8* self, uint64* out)
{
    *out = *reinterpret_cast<const uint64*>(self + 0x60);
    return 0;
}

// @decomp va=0x14039d210 symbol=Auto2_fil_14039d210 status=cleaned name=ImeTextStore::vfunc_3 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 Auto2_fil_14039d210(uint8* self, void* a, uint16 v)
{
    *reinterpret_cast<uint16*>(self + 0x17c4) = v;
    return 0;
}

// @decomp va=0x14039ef70 symbol=Auto2_fil_14039ef70 status=cleaned name=CInputSystem::vfunc_31 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_14039ef70(uint8* self)
{
    ++(*reinterpret_cast<uint32*>(self + 0x1780));
}

// @decomp va=0x14039ef80 symbol=Auto2_fil_14039ef80 status=cleaned name=CInputSystem::vfunc_32 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_14039ef80(uint8* self)
{
    --(*reinterpret_cast<uint32*>(self + 0x1780));
}

// @decomp va=0x14039f460 symbol=Auto2_fil_14039f460 status=cleaned name=CInputSystem::vfunc_29 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 Auto2_fil_14039f460(void* self, int32 idx)
{
    return g_FileIndices_167171340[idx];
}

// @decomp va=0x1403a0160 symbol=Auto2_fil_1403a0160 status=cleaned name=CInputSystem::vfunc_14 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 Auto2_fil_1403a0160(const uint8* self, int32 idx)
{
    return *reinterpret_cast<const uint32*>(self + 0xd8 + (int64)idx * 4);
}

// @decomp va=0x1403a11d0 symbol=Auto2_fil_1403a11d0 status=cleaned name=CInputSystem::vfunc_33 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint64 Auto2_fil_1403a11d0(const uint8* self, int32 idx)
{
    return *reinterpret_cast<const uint64*>(self + 0x17d0 + (int64)idx * 8);
}

// @decomp va=0x1403a15d0 symbol=Auto2_fil_1403a15d0 status=cleaned name=CInputSystem::vfunc_37 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403a15d0(uint8* self)
{
    return CInputSystem_SetCaptureWindow(self, *reinterpret_cast<void**>(self + 0x10));
}

// @decomp va=0x1403a6ae0 symbol=Auto2_fil_1403a6ae0 status=cleaned name=RTech::IndexU16Ptr subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16* Auto2_fil_1403a6ae0(uint16** self, int32 idx)
{
    return *self + idx;
}

// @decomp va=0x1403ab3a0 symbol=Auto2_fil_1403ab3a0 status=cleaned name=CMaterial::vfunc_139 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ab3a0(const uint8* self)
{
    return (self[0x26] >> 2) & 1;
}

// @decomp va=0x1403ab3b0 symbol=Auto2_fil_1403ab3b0 status=cleaned name=CMaterial::vfunc_140 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ab3b0(const uint8* self)
{
    return (self[0x26] >> 4) & 1;
}

// @decomp va=0x1403ab4c0 symbol=Auto2_fil_1403ab4c0 status=cleaned name=CMaterial::vfunc_149 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403ab4c0(uint8* self)
{
    ++(*reinterpret_cast<uint32*>(self + 0x124));
}

// @decomp va=0x1403ad7d0 symbol=Auto2_fil_1403ad7d0 status=cleaned name=CMaterial::vfunc_148 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ad7d0(const uint8* self)
{
    return (self[0x26] >> 6) & 1;
}

// @decomp va=0x1403addf0 symbol=Auto2_fil_1403addf0 status=cleaned name=CMaterial::vfunc_134 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403addf0(uint8* self)
{
    if ((self[0x26] & 0x41) == 0)
        CMaterial_vfunc_135(self);
}

// @decomp va=0x1403adf00 symbol=Auto2_fil_1403adf00 status=cleaned name=CMaterial::vfunc_85 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403adf00(uint8* self)
{
    *reinterpret_cast<uint16*>(self + 0x26) |= 1;
}

// @decomp va=0x1403adff0 symbol=Auto2_fil_1403adff0 status=cleaned name=CMaterial::vfunc_12 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403adff0(uint8* self)
{
    _InterlockedIncrement(reinterpret_cast<volatile long*>(self + 0x28));
}

// @decomp va=0x1403ae000 symbol=Auto2_fil_1403ae000 status=cleaned name=CMaterial::vfunc_13 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403ae000(uint8* self)
{
    _InterlockedDecrement(reinterpret_cast<volatile long*>(self + 0x28));
}

// @decomp va=0x1403ae010 symbol=Auto2_fil_1403ae010 status=cleaned name=CMaterial::vfunc_14 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403ae010(uint8* self)
{
    _InterlockedIncrement(reinterpret_cast<volatile long*>(self + 0x28));
    _InterlockedIncrement(reinterpret_cast<volatile long*>(self + 0x2c));
}

// @decomp va=0x1403ae020 symbol=Auto2_fil_1403ae020 status=cleaned name=CMaterial::vfunc_15 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403ae020(uint8* self)
{
    _InterlockedDecrement(reinterpret_cast<volatile long*>(self + 0x28));
    _InterlockedDecrement(reinterpret_cast<volatile long*>(self + 0x2c));
}

// @decomp va=0x1403ae790 symbol=Auto2_fil_1403ae790 status=cleaned name=CMaterial::vfunc_52 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae790(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compileBlockLOS");
}

// @decomp va=0x1403ae7a0 symbol=Auto2_fil_1403ae7a0 status=cleaned name=CMaterial::vfunc_55 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae7a0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compileClip");
}

// @decomp va=0x1403ae7b0 symbol=Auto2_fil_1403ae7b0 status=cleaned name=CMaterial::vfunc_56 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae7b0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compileDetail");
}

// @decomp va=0x1403ae7c0 symbol=Auto2_fil_1403ae7c0 status=cleaned name=CMaterial::vfunc_57 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae7c0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compileNoDraw");
}

// @decomp va=0x1403ae7d0 symbol=Auto2_fil_1403ae7d0 status=cleaned name=CMaterial::vfunc_58 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae7d0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compileNoLight");
}

// @decomp va=0x1403ae7e0 symbol=Auto2_fil_1403ae7e0 status=cleaned name=CMaterial::vfunc_59 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae7e0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compileNonSolid");
}

// @decomp va=0x1403ae7f0 symbol=Auto2_fil_1403ae7f0 status=cleaned name=CMaterial::vfunc_60 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae7f0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compileNoShadows");
}

// @decomp va=0x1403ae800 symbol=Auto2_fil_1403ae800 status=cleaned name=CMaterial::vfunc_62 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae800(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compilePassBullets");
}

// @decomp va=0x1403ae810 symbol=Auto2_fil_1403ae810 status=cleaned name=CMaterial::vfunc_64 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae810(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compileSkip");
}

// @decomp va=0x1403ae820 symbol=Auto2_fil_1403ae820 status=cleaned name=CMaterial::vfunc_65 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae820(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compileSky");
}

// @decomp va=0x1403ae830 symbol=Auto2_fil_1403ae830 status=cleaned name=CMaterial::vfunc_66 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae830(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compileTrigger");
}

// @decomp va=0x1403ae840 symbol=Auto2_fil_1403ae840 status=cleaned name=CMaterial::vfunc_67 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae840(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%compileWater");
}

// @decomp va=0x1403ae850 symbol=Auto2_fil_1403ae850 status=cleaned name=CMaterial::vfunc_68 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae850(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%noClimb");
}

// @decomp va=0x1403ae860 symbol=Auto2_fil_1403ae860 status=cleaned name=CMaterial::vfunc_69 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae860(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%noGrapple");
}

// @decomp va=0x1403ae870 symbol=Auto2_fil_1403ae870 status=cleaned name=CMaterial::vfunc_70 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae870(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%noAirdrop");
}

// @decomp va=0x1403ae880 symbol=Auto2_fil_1403ae880 status=cleaned name=CMaterial::vfunc_71 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae880(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%noToolTexture");
}

// @decomp va=0x1403ae890 symbol=Auto2_fil_1403ae890 status=cleaned name=CMaterial::vfunc_72 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae890(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%operatorfloor");
}

// @decomp va=0x1403ae8a0 symbol=Auto2_fil_1403ae8a0 status=cleaned name=CMaterial::vfunc_73 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae8a0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%PlayerClip");
}

// @decomp va=0x1403ae8b0 symbol=Auto2_fil_1403ae8b0 status=cleaned name=CMaterial::vfunc_74 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae8b0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%PlayerClip_Human");
}

// @decomp va=0x1403ae8c0 symbol=Auto2_fil_1403ae8c0 status=cleaned name=CMaterial::vfunc_75 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae8c0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%PlayerClip_Titan");
}

// @decomp va=0x1403ae8d0 symbol=Auto2_fil_1403ae8d0 status=cleaned name=CMaterial::vfunc_76 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae8d0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%PlayerClip_Operator");
}

// @decomp va=0x1403ae8e0 symbol=Auto2_fil_1403ae8e0 status=cleaned name=CMaterial::vfunc_77 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae8e0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%OccludeSound");
}

// @decomp va=0x1403ae8f0 symbol=Auto2_fil_1403ae8f0 status=cleaned name=CMaterial::vfunc_78 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae8f0(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%SoundTrigger");
}

// @decomp va=0x1403ae900 symbol=Auto2_fil_1403ae900 status=cleaned name=CMaterial::vfunc_61 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403ae900(void* self)
{
    return Material_QueryFlag_1403AE6E0(self, "%CompileNpcClip");
}

// @decomp va=0x1403b3a40 symbol=Auto2_fil_1403b3a40 status=cleaned name=RTech::SetByteAndNotify subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403b3a40(uint8 v)
{
    g_MaterialFlag_167171C49 = v;
    RefreshMaterials_1403B3720();
}

// @decomp va=0x1403b42b0 symbol=Auto2_fil_1403b42b0 status=cleaned name=CMaterialGlue::vfunc_19 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b42b0(const uint8* self)
{
    return (self[0x88] & 0xa) != 0;
}

// @decomp va=0x1403b42c0 symbol=Auto2_fil_1403b42c0 status=cleaned name=CMaterialGlue::vfunc_21 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b42c0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x88) >> 4) & 1;
}

// @decomp va=0x1403b42d0 symbol=Auto2_fil_1403b42d0 status=cleaned name=CMaterialGlue::vfunc_22 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b42d0(const uint8* self)
{
    return self[0xb4] & 1;
}

// @decomp va=0x1403b42e0 symbol=Auto2_fil_1403b42e0 status=cleaned name=CMaterialGlue::vfunc_23 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b42e0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x88) >> 2) & 1;
}

// @decomp va=0x1403b42f0 symbol=Auto2_fil_1403b42f0 status=cleaned name=CMaterialGlue::vfunc_24 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b42f0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x88) >> 5) & 1;
}

// @decomp va=0x1403b4300 symbol=Auto2_fil_1403b4300 status=cleaned name=CMaterialGlue::vfunc_25 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4300(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x88) >> 9) & 1;
}

// @decomp va=0x1403b4310 symbol=Auto2_fil_1403b4310 status=cleaned name=CMaterialGlue::vfunc_26 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4310(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x88) >> 12) & 1;
}

// @decomp va=0x1403b4320 symbol=Auto2_fil_1403b4320 status=cleaned name=CMaterialGlue::vfunc_28 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_1403b4320(uint8* self, uint32 idx)
{
    return *reinterpret_cast<void**>(self + 0x30 + (uint64)idx * 8);
}

// @decomp va=0x1403b4340 symbol=Auto2_fil_1403b4340 status=cleaned name=CMaterialGlue::vfunc_30 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint64 Auto2_fil_1403b4340(const uint8* self)
{
    const uint8* p = *reinterpret_cast<const uint8* const*>(self + 0x58);
    return *reinterpret_cast<const uint64*>(p + 0x10);
}

// @decomp va=0x1403b4350 symbol=Auto2_fil_1403b4350 status=cleaned name=CMaterialGlue::vfunc_33 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4350(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x88) >> 30) & 1;
}

// @decomp va=0x1403b4360 symbol=Auto2_fil_1403b4360 status=cleaned name=CMaterialGlue::vfunc_36 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4360(const uint8* self)
{
    return self[0x8a] & 1;
}

// @decomp va=0x1403b4410 symbol=Auto2_fil_1403b4410 status=cleaned name=CMaterialGlue::vfunc_48 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4410(const uint8* self)
{
    return self[0x88] & 1;
}

// @decomp va=0x1403b4420 symbol=Auto2_fil_1403b4420 status=cleaned name=CMaterialGlue::vfunc_49 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4420(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x88) >> 7) & 1;
}

// @decomp va=0x1403b4430 symbol=Auto2_fil_1403b4430 status=cleaned name=CMaterialGlue::vfunc_50 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4430(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x88) >> 8) & 1;
}

// @decomp va=0x1403b4440 symbol=Auto2_fil_1403b4440 status=cleaned name=CMaterialGlue::vfunc_51 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4440(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 21) & 1;
}

// @decomp va=0x1403b4450 symbol=Auto2_fil_1403b4450 status=cleaned name=CMaterialGlue::vfunc_52 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4450(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 8) & 1;
}

// @decomp va=0x1403b4460 symbol=Auto2_fil_1403b4460 status=cleaned name=CMaterialGlue::vfunc_53 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4460(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 23) & 1;
}

// @decomp va=0x1403b4470 symbol=Auto2_fil_1403b4470 status=cleaned name=CMaterialGlue::vfunc_54 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4470(const uint8* self)
{
    return self[0x8f] & 1;
}

// @decomp va=0x1403b4480 symbol=Auto2_fil_1403b4480 status=cleaned name=CMaterialGlue::vfunc_55 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4480(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 9) & 1;
}

// @decomp va=0x1403b4490 symbol=Auto2_fil_1403b4490 status=cleaned name=CMaterialGlue::vfunc_56 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4490(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 2) & 1;
}

// @decomp va=0x1403b44a0 symbol=Auto2_fil_1403b44a0 status=cleaned name=CMaterialGlue::vfunc_57 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b44a0(const uint8* self)
{
    return self[0x8c] & 1;
}

// @decomp va=0x1403b44b0 symbol=Auto2_fil_1403b44b0 status=cleaned name=CMaterialGlue::vfunc_58 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b44b0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 5) & 1;
}

// @decomp va=0x1403b44c0 symbol=Auto2_fil_1403b44c0 status=cleaned name=CMaterialGlue::vfunc_59 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b44c0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 6) & 1;
}

// @decomp va=0x1403b44d0 symbol=Auto2_fil_1403b44d0 status=cleaned name=CMaterialGlue::vfunc_60 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b44d0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 3) & 1;
}

// @decomp va=0x1403b44e0 symbol=Auto2_fil_1403b44e0 status=cleaned name=CMaterialGlue::vfunc_61 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b44e0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 14) & 1;
}

// @decomp va=0x1403b44f0 symbol=Auto2_fil_1403b44f0 status=cleaned name=CMaterialGlue::vfunc_62 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b44f0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 1) & 1;
}

// @decomp va=0x1403b4500 symbol=Auto2_fil_1403b4500 status=cleaned name=CMaterialGlue::vfunc_63 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4500(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 25) & 1;
}

// @decomp va=0x1403b4510 symbol=Auto2_fil_1403b4510 status=cleaned name=CMaterialGlue::vfunc_64 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4510(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 11) & 1;
}

// @decomp va=0x1403b4520 symbol=Auto2_fil_1403b4520 status=cleaned name=CMaterialGlue::vfunc_65 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4520(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 12) & 1;
}

// @decomp va=0x1403b4530 symbol=Auto2_fil_1403b4530 status=cleaned name=CMaterialGlue::vfunc_66 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4530(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 7) & 1;
}

// @decomp va=0x1403b4540 symbol=Auto2_fil_1403b4540 status=cleaned name=CMaterialGlue::vfunc_67 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4540(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 19) & 1;
}

// @decomp va=0x1403b4550 symbol=Auto2_fil_1403b4550 status=cleaned name=CMaterialGlue::vfunc_68 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4550(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 13) & 1;
}

// @decomp va=0x1403b4560 symbol=Auto2_fil_1403b4560 status=cleaned name=CMaterialGlue::vfunc_69 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4560(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 22) & 1;
}

// @decomp va=0x1403b4570 symbol=Auto2_fil_1403b4570 status=cleaned name=CMaterialGlue::vfunc_70 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4570(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 27) & 1;
}

// @decomp va=0x1403b4580 symbol=Auto2_fil_1403b4580 status=cleaned name=CMaterialGlue::vfunc_71 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4580(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 4) & 1;
}

// @decomp va=0x1403b4590 symbol=Auto2_fil_1403b4590 status=cleaned name=CMaterialGlue::vfunc_72 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4590(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 10) & 1;
}

// @decomp va=0x1403b45a0 symbol=Auto2_fil_1403b45a0 status=cleaned name=CMaterialGlue::vfunc_73 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b45a0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 15) & 1;
}

// @decomp va=0x1403b45b0 symbol=Auto2_fil_1403b45b0 status=cleaned name=CMaterialGlue::vfunc_74 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b45b0(const uint8* self)
{
    return self[0x8e] & 1;
}

// @decomp va=0x1403b45c0 symbol=Auto2_fil_1403b45c0 status=cleaned name=CMaterialGlue::vfunc_75 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b45c0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 17) & 1;
}

// @decomp va=0x1403b45d0 symbol=Auto2_fil_1403b45d0 status=cleaned name=CMaterialGlue::vfunc_76 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b45d0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 18) & 1;
}

// @decomp va=0x1403b45e0 symbol=Auto2_fil_1403b45e0 status=cleaned name=CMaterialGlue::vfunc_77 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b45e0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 26) & 1;
}

// @decomp va=0x1403b45f0 symbol=Auto2_fil_1403b45f0 status=cleaned name=CMaterialGlue::vfunc_78 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b45f0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 28) & 1;
}

// @decomp va=0x1403b4600 symbol=Auto2_fil_1403b4600 status=cleaned name=CMaterialGlue::vfunc_79 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4600(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x8c) >> 20) & 1;
}

// @decomp va=0x1403b4670 symbol=Auto2_fil_1403b4670 status=cleaned name=CMaterialGlue::vfunc_92 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b4670(const uint8* self)
{
    return self[0xf3] == 4;
}

// @decomp va=0x1403b4840 symbol=Auto2_fil_1403b4840 status=cleaned name=CMaterialGlue::vfunc_98 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_1403b4840(uint8* self, uint32 idx)
{
    return *reinterpret_cast<void**>(self + 0x20 + (uint64)idx * 8);
}

// @decomp va=0x1403b5b10 symbol=Auto2_fil_1403b5b10 status=cleaned name=CMaterialSubRect::vfunc_5 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 Auto2_fil_1403b5b10(const uint8* self)
{
    return (int32)*reinterpret_cast<const float*>(self + 0x28);
}

// @decomp va=0x1403b5b20 symbol=Auto2_fil_1403b5b20 status=cleaned name=CMaterialSubRect::vfunc_6 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 Auto2_fil_1403b5b20(const uint8* self)
{
    return (int32)*reinterpret_cast<const float*>(self + 0x2c);
}

// @decomp va=0x1403b5b50 symbol=Auto2_fil_1403b5b50 status=cleaned name=CMaterialSubRect::vfunc_12 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403b5b50(uint8* self)
{
    ++(*reinterpret_cast<uint16*>(self + 0x32));
}

// @decomp va=0x1403b5b70 symbol=Auto2_fil_1403b5b70 status=cleaned name=CMaterialSubRect::vfunc_14 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403b5b70(uint8* self)
{
    ++(*reinterpret_cast<uint16*>(self + 0x32));
    ++(*reinterpret_cast<uint16*>(self + 0x34));
}

// @decomp va=0x1403b5bc0 symbol=Auto2_fil_1403b5bc0 status=cleaned name=CMaterialSubRect::vfunc_132 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 Auto2_fil_1403b5bc0(const uint8* self)
{
    return (int32)*reinterpret_cast<const int16*>(self + 0x32) - (int32)*reinterpret_cast<const int16*>(self + 0x34);
}

// @decomp va=0x1403b5bd0 symbol=Auto2_fil_1403b5bd0 status=cleaned name=CMaterialSubRect::vfunc_139 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b5bd0(const uint8* self)
{
    return self[0x38] & 1;
}

// @decomp va=0x1403b5be0 symbol=Auto2_fil_1403b5be0 status=cleaned name=CMaterialSubRect::vfunc_140 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b5be0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x38) >> 1) & 1;
}

// @decomp va=0x1403b5bf0 symbol=Auto2_fil_1403b5bf0 status=cleaned name=CMaterialSubRect::vfunc_148 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403b5bf0(const uint8* self)
{
    return (*reinterpret_cast<const uint32*>(self + 0x38) >> 2) & 1;
}

// @decomp va=0x1403b63b0 symbol=Auto2_fil_1403b63b0 status=cleaned name=CMaterialSubRect::vfunc_134 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_1403b63b0(IAuto2VCall* self)
{
    return self->v135();
}

// @decomp va=0x1403b6f10 symbol=Auto2_fil_1403b6f10 status=cleaned name=CMatQueuedRenderContext::vfunc_164 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Auto2_fil_1403b6f10(IAuto2VCall* self)
{
    return self->v191();
}

// @decomp va=0x1403ba080 symbol=Auto2_fil_1403ba080 status=cleaned name=CMaterialSystem::vfunc_53 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403ba080(void* self, bool v)
{
    return ShaderDevice_SetWindowMode(v);
}

// @decomp va=0x1403bd100 symbol=Auto2_fil_1403bd100 status=cleaned name=CMaterialSystem::vfunc_19 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403bd100()
{
    return g_MaterialMode_14171A9B4 == 1;
}

// @decomp va=0x1403bd110 symbol=Auto2_fil_1403bd110 status=cleaned name=CMaterialSystem::vfunc_20 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403bd110()
{
    return g_MaterialMode_14171A9B4 >= 2;
}

// @decomp va=0x1403bd280 symbol=Auto2_fil_1403bd280 status=cleaned name=CMaterialSystem::vfunc_22 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Auto2_fil_1403bd280()
{
    return g_MaterialState_1635A72B8 != 0;
}

// @decomp va=0x1403bd3b0 symbol=Auto2_fil_1403bd3b0 status=cleaned name=CMaterialSystem::vfunc_63 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Auto2_fil_1403bd3b0(void* self, uint32* a, uint32* b, const uint8* cfg)
{
    uint32 v = *reinterpret_cast<const uint32*>(cfg + 0x28);
    *a = v;
    *b = v;
}

