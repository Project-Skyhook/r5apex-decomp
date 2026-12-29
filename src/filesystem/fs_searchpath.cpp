// Source Engine filesystem: search path, material/input/localize helper, and pool management routines.
#include "tier0/platform.h"

#include <cstring>
#include <cstdarg>
#include <intrin.h>

#pragma function(memset)
#pragma function(memcpy)
#pragma intrinsic(strlen)

static __forceinline int32 FsInlineStrcmp(const char* a, const char* b)
{
    int32 d;
    while (true)
    {
        uint8 ca = static_cast<uint8>(*a);
        uint8 cb = static_cast<uint8>(*b);
        d = static_cast<int32>(ca) - static_cast<int32>(cb);
        if (d != 0)
            break;
        ++a;
        ++b;
        if (cb == 0)
            break;
    }
    return d;
}

// ============================================================================
// FileSystem, Zip, Input, IME, Localize, ColorCorrection & Material Ops
// ============================================================================

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);
extern "C" __declspec(dllimport) int32 __stdcall FreeLibrary(void* hMod);
extern "C" __declspec(dllimport) void __stdcall WakeAllConditionVariable(void* cv);
extern "C" __declspec(dllimport) uint32 __stdcall SetFilePointer(void* hFile, int32 distLow, int32* distHigh, uint32 moveMethod);
extern "C" __declspec(dllimport) uint32 __stdcall GetLastError();
extern "C" __declspec(dllimport) void __stdcall SetLastError(uint32 err);
extern "C" __declspec(dllimport) int64 __stdcall SetWindowLongPtrA(void* hwnd, int32 index, int64 newLong);

class IBaseFileSystemOps
{
public:
    virtual int64 Read(void* buf, int64 size, void* file) = 0;                                  // +0x00
    virtual int64 Write(const void* buf, int64 size, void* file) = 0;                           // +0x08
    virtual void* Open(const char* file, const char* mode, const char* path, int32 flags) = 0;  // +0x10
    virtual void Close(void* file) = 0;                                                         // +0x18
};

struct InputSystemDtorRaw
{
    void* vtable;             // +0x0000
    void* m_pPrevWndProc;     // +0x0008
    void* m_hWnd;             // +0x0010
    uint8 m_pad18[0x128];
    uint8 m_KeyCS[40];        // +0x0140
    uint8 m_pad168[8];
    uint8 m_EventCS[40];      // +0x0170
    uint8 m_pad198[0x15F0];
    uint8 m_MouseCS[40];      // +0x1788
    uint8 m_pad17B0[0x90];
    uint8 m_SubObj1840[0x80]; // +0x1840
    void* m_hDllA;            // +0x18C0
    void* m_hDllB;            // +0x18C8
};

struct RBTree16Node { uint16 m_Left; };
struct RBTree32Node { int32 m_Left; };
struct Guid16 { uint64 lo; uint64 hi; };

class IComAddRef
{
public:
    virtual void v0() = 0;
    virtual uint32 AddRef() = 0; // +0x08
};

class IFsSeekTarget
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0;
    virtual void Seek378(void* h, int64 pos, int32 whence) = 0; // +0x378
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0;
    virtual void Flush3B8(void* h) = 0; // +0x3B8
};

class IMatSubRectParent
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0;
    virtual int32 GetIntVar358(int16 idx) = 0;                  // +0x358
    virtual void v108() = 0; virtual void v109() = 0;
    virtual void GetVec2Var370(int16 idx, uint32* out) = 0;     // +0x370
    virtual void GetVec3Var378(int16 idx, uint32* out) = 0;     // +0x378
    virtual void GetVec4Var380(int16 idx, uint32* out) = 0;     // +0x380
    virtual void* GetTexVar388(int16 idx) = 0;                  // +0x388
    virtual const char* GetVarStr390(uint16 idx) = 0;           // +0x390
    virtual void v115() = 0; virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0;
    virtual void v119() = 0; virtual void v120() = 0;
    virtual void SetVec2Var3C8(int16 idx, float x, float y) = 0; // +0x3C8
};

class IMatSysRelease
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0;
    virtual void v128() = 0; virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0;
    virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0;
    virtual void v136() = 0; virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0;
    virtual void v140() = 0; virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0;
    virtual void v144() = 0; virtual void v145() = 0; virtual void v146() = 0; virtual void v147() = 0;
    virtual void v148() = 0; virtual void v149() = 0; virtual void v150() = 0; virtual void v151() = 0;
    virtual void v152() = 0; virtual void v153() = 0; virtual void v154() = 0; virtual void v155() = 0;
    virtual void v156() = 0; virtual void v157() = 0; virtual void v158() = 0; virtual void v159() = 0;
    virtual void v160() = 0; virtual void v161() = 0; virtual void v162() = 0; virtual void v163() = 0;
    virtual void v164() = 0; virtual void v165() = 0; virtual void v166() = 0; virtual void v167() = 0;
    virtual void v168() = 0; virtual void v169() = 0; virtual void v170() = 0; virtual void v171() = 0;
    virtual void v172() = 0; virtual void v173() = 0; virtual void v174() = 0; virtual void v175() = 0;
    virtual void v176() = 0; virtual void v177() = 0; virtual void v178() = 0; virtual void v179() = 0;
    virtual void v180() = 0; virtual void v181() = 0; virtual void v182() = 0; virtual void v183() = 0;
    virtual void ReleaseMat5C0(void* mat) = 0;     // +0x5C0
    virtual void ReleaseSubRect5C8(void* mat) = 0; // +0x5C8
};

class IFsMemAlloc
{
public:
    virtual void v0() = 0;
    virtual void* Alloc08(size_t sz) = 0; // +0x08
    virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual void Free28(void* p) = 0;     // +0x28
};

class IMatShaderFlagsFs
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual uint32 GetFlags18() = 0; // +0x18
};

class IMatShaderQueryFs
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0;
    virtual bool IsModeA8() = 0; // +0xA8
    virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0; virtual void v25() = 0;
    virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v40() = 0; virtual void v41() = 0;
    virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0; virtual void v45() = 0;
    virtual void v46() = 0; virtual void v47() = 0; virtual void v48() = 0;
    virtual bool IsFlag188() = 0; // +0x188
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0;
    virtual void v58() = 0; virtual void v59() = 0; virtual void v60() = 0; virtual void v61() = 0;
    virtual void v62() = 0; virtual void v63() = 0; virtual void v64() = 0; virtual void v65() = 0;
    virtual void v66() = 0; virtual void v67() = 0; virtual void v68() = 0; virtual void v69() = 0;
    virtual void v70() = 0; virtual void v71() = 0; virtual void v72() = 0; virtual void v73() = 0;
    virtual void v74() = 0; virtual void v75() = 0; virtual void v76() = 0; virtual void v77() = 0;
    virtual void v78() = 0; virtual void v79() = 0; virtual void v80() = 0; virtual void v81() = 0;
    virtual void v82() = 0; virtual void v83() = 0; virtual void v84() = 0; virtual void v85() = 0;
    virtual void v86() = 0; virtual void v87() = 0; virtual void v88() = 0; virtual void v89() = 0;
    virtual void v90() = 0; virtual void v91() = 0; virtual void v92() = 0; virtual void v93() = 0;
    virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0; virtual void v97() = 0;
    virtual void v98() = 0; virtual void v99() = 0; virtual void v100() = 0; virtual void v101() = 0;
    virtual void v102() = 0; virtual void v103() = 0; virtual void v104() = 0; virtual void v105() = 0;
    virtual void v106() = 0; virtual void v107() = 0; virtual void v108() = 0; virtual void v109() = 0;
    virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0; virtual void v113() = 0;
    virtual void v114() = 0; virtual void v115() = 0; virtual void v116() = 0; virtual void v117() = 0;
    virtual void v118() = 0; virtual void v119() = 0; virtual void v120() = 0; virtual void v121() = 0;
    virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0; virtual void v125() = 0;
    virtual void v126() = 0; virtual void v127() = 0; virtual void v128() = 0; virtual void v129() = 0;
    virtual void v130() = 0; virtual void v131() = 0; virtual void v132() = 0; virtual void v133() = 0;
    virtual void v134() = 0; virtual void v135() = 0; virtual void v136() = 0; virtual void v137() = 0;
    virtual IMatShaderFlagsFs* GetShader450() = 0; // +0x450
};

class IMatShaderApplyFs
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0;
    virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0;
    virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0;
    virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0;
    virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0; virtual void v40() = 0;
    virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0;
    virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0; virtual void v48() = 0;
    virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0;
    virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0;
    virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0; virtual void v60() = 0;
    virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0; virtual void v64() = 0;
    virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0; virtual void v68() = 0;
    virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0; virtual void v72() = 0;
    virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0; virtual void v76() = 0;
    virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0; virtual void v80() = 0;
    virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0; virtual void v84() = 0;
    virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0; virtual void v88() = 0;
    virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0; virtual void v92() = 0;
    virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0;
    virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0; virtual void v100() = 0;
    virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0; virtual void v104() = 0;
    virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0; virtual void v108() = 0;
    virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0;
    virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0; virtual void v116() = 0;
    virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0; virtual void v120() = 0;
    virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0;
    virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0; virtual void v128() = 0;
    virtual void v129() = 0;
    virtual void Apply410(void* mat) = 0; // +0x410
};

class IZipFsHelper
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0;
    virtual void GetString150(const void* sym, char* dst, int64 maxLen) = 0; // +0x150
};

class IImeReadSource
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0;
    virtual int32 GetCount48(void* outCount) = 0; // +0x48
};

class IMatTextureRef
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0;
    virtual void AddRef98() = 0; // +0x98
};

struct MatSubVarEntry { uint16 name; uint16 off; uint8 type; uint8 pad; };
static_assert(sizeof(MatSubVarEntry) == 6, "MatSubVarEntry");

// ============================================================================
// External Symbols & Globals
// ============================================================================

extern "C" void __fastcall FS_ResolvePathName(void* fs, const char** pFileName, const char** pPathID, char* outBuf);
extern "C" void* g_InputSysVtable;
extern "C" void* g_InputSysBaseVtable;
extern "C" void __fastcall InputSys_CleanupSub(void* sub);
extern "C" uint8 g_FsPoolCS[40];
extern "C" int32 g_nFsPoolCount;
extern "C" void** g_ppFsPoolItems;
extern "C" void __fastcall operator_delete_sized(void* ptr, size_t sz);
extern "C" RBTree16Node* __fastcall RBTree16_GetNode(void* tree, uint16 idx);
extern "C" RBTree32Node* __fastcall RBTree32_GetNode(void* tree, int32 idx);
extern "C" Guid16 g_IID_IUnknown;
extern "C" Guid16 g_IID_ITfEditSession;
extern "C" bool __fastcall PathTable_FindLocal(void* tbl, char* dst, uint64 maxLen, const char* src);
extern "C" bool __fastcall CMaterial_IsLoaded(void* self);
extern "C" void __fastcall CMaterial_LoadNow(void* self);
extern "C" void __fastcall CMaterial_SetVec3Impl(void* self, uint16 varId, float x, float y, float z);
extern "C" uint8 g_MatSysGlobalObj[16];

// Batch 3 externs
extern "C" void* __fastcall MatVar_GetDefaultTexFs();
extern "C" int32 __cdecl V_snprintf_fs(char* dst, int32 maxLen, const char* fmt, ...);
extern "C" void* __fastcall Vpk_LookupFile(void* vpk, const char* path);
extern "C" void __fastcall wcsncpy_s_fs(uint16* dst, size_t dstWords, const uint16* src, size_t maxCount);
extern "C" void __fastcall FsVec48_EnsureCap(void* vec, int32 delta);
extern "C" void __fastcall FsVec48_InitElem(void* elem);
extern "C" uint8 g_bFsAsyncBusy;
extern "C" uint32 g_nFsAsyncJobId;
extern "C" void __fastcall JT_WaitFs(uint32 id, int32 a, int64 b);
extern "C" bool __fastcall JT_TryDispatchFs(void* fn, void* arg, int64 a, int32 b);
extern "C" void __fastcall JT_ScheduleFs(void* fn, void* arg, int64 a, int32 b, void* c, uint8 d);
extern "C" void __fastcall FsAsync_WorkerFn();
extern "C" void __fastcall FsAsync_Drain();
extern "C" void __fastcall InputSys_PostAxisEvent(void* self, int32 idx, int32 type, int32 time, int32 d1, int32 d2, int32 d3);
extern "C" void __fastcall InputSys_PostGenericEvent(void* self, int32 type, int32 time, int32 d1, int32 d2, int32 d3);
extern "C" uint32 g_nFsAsyncPriority;
extern "C" uint8 g_FsAsyncWakeCS[40];
extern "C" uint8 g_bFsAsyncWakeDirty;
extern "C" uint8 g_FsAsyncWakeCV[8];
extern "C" IMatShaderApplyFs* g_MatShaderTable[128];
extern "C" void __fastcall ImeTextStore_ReadCandidates(void* self, void* src);
extern "C" uint8 g_FsLookupTableA[0x1000];
extern "C" uint8 g_FsLookupTableB[0x1000];
extern "C" uint8 g_FsLookupEntries[0x1000];
extern "C" bool __fastcall Fs_SearchTable(void* a, const char* key, void* b, int32 c, uint8 d, void** outNode, void* outIdx);
extern "C" int32 __fastcall crt_ftell(void* fp);
extern "C" void __fastcall InputSys_ReleaseKeys(void* self, int32 first, int32 last);
extern "C" void __fastcall InputSys_ClearAxes(void* self, int32 first, int32 last);
extern "C" void __fastcall InputSys_SetActive(void* self, uint8 active);
extern "C" int32 g_nMatSysInitParam;
extern "C" void* g_pMatSysInitArgA;
extern "C" void* g_pMatSysInitArgB;
extern "C" bool __fastcall MatSys_LoadConfig(void* self, void* fn);
extern "C" void __fastcall MatSys_ConfigCallback();
extern "C" int32 __fastcall MatSys_InitHardware(void* self);
extern "C" void __fastcall MatSys_CreateInterfaceExport();
extern "C" IFsMemAlloc* g_pFsMemAlloc;
extern "C" IFsMemAlloc* __fastcall FsMem_CreateAlloc();
extern "C" IMatTextureRef* __fastcall MatTex_Find(const char* name);
extern "C" IMatTextureRef* __fastcall MatTex_Create(const char* name, int32 a, int32 b, int32 c, int32 d);
extern "C" void __fastcall CMaterial_PrecacheVarsFs(void* self, int32 a, int32 b, int32 c);
extern "C" int32 __fastcall V_stricmp_fs(const char* a, const char* b);
extern "C" uint8 g_MatSysInterfaceObj[16];
extern "C" void* __fastcall Sys_DefaultCreateInterface(const char* name);
extern "C" int32 __fastcall CBaseFileSystem_FindVpkIndex(void* self, const char* name);
extern "C" uint32 g_ColorCorrIds[32];
extern "C" uint8 g_ColorCorrSlots[32 * 0x2C];
extern "C" int32 __fastcall crt_stat64(const char* path, void* buf);
extern "C" struct { uint8 pad[0x6C]; int32 val; }* g_pCvarImeOn;
extern "C" void* g_pImeManagerObj;
extern "C" uint8 g_MatGluePoolBase[0x10000];

// ============================================================================
// Verified Matches (16 funcs = 1,107 B)
// ============================================================================

// @decomp va=0x140387ee0 symbol=CBaseFileSystem_Precache status=cleaned name=CBaseFileSystem::Precache subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CBaseFileSystem_Precache(IBaseFileSystemOps* self, const char* fileName, const char* pathID)
{
    char resolved[0x104];
    resolved[0] = '\0';
    if (fileName)
        FS_ResolvePathName(reinterpret_cast<uint8*>(self) - 8, &fileName, &pathID, resolved);

    void* fh = self->Open(fileName, "rb", pathID, 0);
    if (!fh)
        return false;

    uint8 buf[0x4000];
    while (self->Read(buf, sizeof(buf), fh) == sizeof(buf))
    {
    }
    self->Close(fh);
    return true;
}

// @decomp va=0x14039e920 symbol=CInputSystem_Dtor status=cleaned name=CInputSystem_Dtor subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem_Dtor(InputSystemDtorRaw* self)
{
    self->vtable = &g_InputSysVtable;
    if (self->m_hDllA)
    {
        FreeLibrary(self->m_hDllA);
        self->m_hDllA = NULL;
    }
    if (self->m_hDllB)
    {
        FreeLibrary(self->m_hDllB);
        self->m_hDllB = NULL;
    }
    InputSys_CleanupSub(self->m_SubObj1840);
    DeleteCriticalSection(self->m_MouseCS);
    DeleteCriticalSection(self->m_EventCS);
    DeleteCriticalSection(self->m_KeyCS);
    self->vtable = &g_InputSysBaseVtable;
}

// @decomp va=0x14038d170 symbol=FsPool_ClearAll status=cleaned name=FsPool_ClearAll subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FsPool_ClearAll()
{
    EnterCriticalSection(g_FsPoolCS);
    for (int32 i = 0; i < g_nFsPoolCount; ++i)
    {
        operator_delete_sized(g_ppFsPoolItems[i], 0x10C);
        g_ppFsPoolItems[i] = NULL;
    }
    g_nFsPoolCount = 0;
    LeaveCriticalSection(g_FsPoolCS);
}

// @decomp va=0x1403ba130 symbol=CMaterialSystem_FirstMaterial status=cleaned name=CMaterialSystem::FirstMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 CMaterialSystem_FirstMaterial(uint8* self)
{
    uint8* tree = self + 0x3D0;
    uint16 idx = *reinterpret_cast<uint16*>(tree + 0x20);
    while (RBTree16_GetNode(tree, idx)->m_Left != 0xFFFF)
        idx = RBTree16_GetNode(tree, idx)->m_Left;
    return idx;
}

// @decomp va=0x1403a5c80 symbol=CLocalize_FirstString status=cleaned name=CLocalize::FirstString subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 CLocalize_FirstString(uint8* self)
{
    uint8* tree = self + 0x48;
    int32 idx = *reinterpret_cast<int32*>(tree + 0x20);
    while (RBTree32_GetNode(tree, idx)->m_Left != -1)
        idx = RBTree32_GetNode(tree, idx)->m_Left;
    return idx;
}

// @decomp va=0x14039bd50 symbol=ImeEditSession_QueryInterface status=cleaned name=ImeEditSession::QueryInterface subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 ImeEditSession_QueryInterface(IComAddRef* self, const Guid16* riid, void** ppv)
{
    if (!ppv)
        return (int32)0x80070057;
    void* out = NULL;
    *ppv = NULL;
    if (memcmp(riid, &g_IID_IUnknown, 16) == 0)
    {
        *ppv = self;
        out = self;
    }
    if (memcmp(riid, &g_IID_ITfEditSession, 16) == 0)
    {
        *ppv = self;
        out = self;
    }
    if (out)
    {
        self->AddRef();
        return 0;
    }
    return (int32)0x80004002;
}

// @decomp va=0x140393f50 symbol=ZipEntry_CompareSort status=cleaned name=ZipEntry_CompareSort subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 ZipEntry_CompareSort(const uint8* a, const uint8* b)
{
    int32 d = (int32)(*reinterpret_cast<const int16*>(a + 0x38)) - (int32)(*reinterpret_cast<const int16*>(b + 0x38));
    if (d == 0)
    {
        int64 off = *reinterpret_cast<const int64*>(a + 0x28) - *reinterpret_cast<const int64*>(b + 0x28);
        if (off < 0)
            return -1;
        return (off > 0) ? 1 : 0;
    }
    return d;
}

// @decomp va=0x14038c800 symbol=CBaseFileSystem_GetLocalPath status=cleaned name=CBaseFileSystem::GetLocalPath subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CBaseFileSystem_GetLocalPath(uint8* self, const char* src, char* dst, uint64 maxLen)
{
    dst[0] = '\0';
    if (!src)
        return false;
    return PathTable_FindLocal(self + 0x1F0, dst, maxLen, src);
}

// @decomp va=0x1403a8960 symbol=ColorCorr_CompareWeight status=cleaned name=ColorCorr_CompareWeight subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 ColorCorr_CompareWeight(const uint8* const* a, const uint8* const* b)
{
    float fa = *reinterpret_cast<const float*>(*a + 0x1C);
    float fb = *reinterpret_cast<const float*>(*b + 0x1C);
    if (fb > fa)
        return 1;
    return (fa > fb) ? -1 : 0;
}

// @decomp va=0x1403ad050 symbol=CMaterial_IncrementRef status=cleaned name=CMaterial::IncrementRef subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_IncrementRef(uint8* self)
{
    if (!CMaterial_IsLoaded(self))
        CMaterial_LoadNow(self);
    (*reinterpret_cast<int32*>(self + 0x124))++;
}

// @decomp va=0x1403b14f0 symbol=CMaterial_SetVec3Var status=cleaned name=CMaterial::SetVec3Var subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_SetVec3Var(void* self, uint16 varId, const float* vec)
{
    CMaterial_SetVec3Impl(self, varId, vec[0], vec[1], vec[2]);
}

// @decomp va=0x1403b6b00 symbol=CMaterialSubRect_SetVec2Var status=cleaned name=CMaterialSubRect::SetVec2Var subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_SetVec2Var(uint8* self, int16 idx, const float* v)
{
    if (idx < 1000)
        (*reinterpret_cast<IMatSubRectParent**>(self + 8))->SetVec2Var3C8(idx, v[0], v[1]);
}

// @decomp va=0x140387eb0 symbol=CBaseFileSystem_FlushHandle status=cleaned name=CBaseFileSystem::FlushHandle subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_FlushHandle(void* self, uint8* handle)
{
    if (handle)
    {
        void* inner = *reinterpret_cast<void**>(handle + 0x78);
        if (inner)
            (*reinterpret_cast<IFsSeekTarget**>(handle + 0x80))->Flush3B8(inner);
    }
}

// @decomp va=0x1403b63c0 symbol=CMaterialSubRect_ReleaseIfZero status=cleaned name=CMaterialSubRect::ReleaseIfZero subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_ReleaseIfZero(uint8* self)
{
    if (*reinterpret_cast<int16*>(self + 0x32) <= 0)
        reinterpret_cast<IMatSysRelease*>(g_MatSysGlobalObj)->ReleaseSubRect5C8(self);
}

// @decomp va=0x14038d760 symbol=FsDir_CompareEntry status=cleaned name=FsDir_CompareEntry subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 FsDir_CompareEntry(void* ctx, const uint8* a, const uint8* b)
{
    uint32 va = *reinterpret_cast<const uint32*>(a + 8);
    uint32 vb = *reinterpret_cast<const uint32*>(b + 8);
    if (va < vb)
        return -1;
    return (vb < va) ? 1 : 0;
}

// @decomp va=0x140383e00 symbol=CBaseFileSystem_IsVpkFile status=cleaned name=CBaseFileSystem::IsVpkFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CBaseFileSystem_IsVpkFile(void* self, const uint8* fh)
{
    if (fh)
        return *reinterpret_cast<const int32*>(fh + 0x18) != -1;
    return false;
}

// ============================================================================
// Batch 3 Clean files_and_rpak Functions
// ============================================================================

// @decomp va=0x1403628d0 symbol=Fs_LookupEntryPtr status=cleaned name=Fs_LookupEntryPtr subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Fs_LookupEntryPtr(const char* name, void** outPtr)
{
    uint8* node;
    int64 dummyIdx;
    if (!Fs_SearchTable(g_FsLookupTableA, name, g_FsLookupTableB, 0, 1, reinterpret_cast<void**>(&node), &dummyIdx))
        return false;
    int64 val = *reinterpret_cast<int64*>(node + 0x18);
    if (val <= 0)
        val = *reinterpret_cast<int64*>(g_FsLookupEntries - val * 40);
    *outPtr = reinterpret_cast<void*>(val);
    return true;
}


// ============================================================================
// Batch D — Clean Loop-Free FileSystem, Input & Material Chains (subsys=files_and_rpak)
// ============================================================================

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSectionAndSpinCount(void* cs, uint32 spin);
extern "C" __declspec(dllimport) uint32 __stdcall WaitForSingleObject(void* h, uint32 ms);
extern "C" __declspec(dllimport) int32 __stdcall CloseHandle(void* h);
extern "C" __declspec(dllimport) int32 __stdcall GetCursorPos(void* pt);
extern "C" __declspec(dllimport) int32 __stdcall ScreenToClient(void* hwnd, void* pt);
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(const char* name);
extern "C" __declspec(dllimport) int32 __stdcall DeleteFileA(const char* path);
extern "C" __declspec(dllimport) int32 __stdcall WideCharToMultiByte(
    uint32 cp, uint32 flags, const uint16* src, int32 cchWide, char* dst, int32 cbMulti, const char* defChar, int32* usedDef);
extern "C" __declspec(dllimport) uint32 __stdcall MsgWaitForMultipleObjects(
    uint32 nCount, void* const* pHandles, int32 bWaitAll, uint32 dwMs, uint32 dwWakeMask);

struct BatchD_SortItem32
{
    uint64 m_A;
    uint64 m_B;
    uint32 m_C;
    uint32 m_D;
    uint32 m_E;
    uint32 m_F;
};
static_assert(sizeof(BatchD_SortItem32) == 32, "BatchD_SortItem32");

struct BatchD_MatOut40
{
    void*  m_p00;
    void*  m_p08;
    void*  m_p10;
    void*  m_p18;
    uint32 m_n20;
};

class IBatchD_MatShader68
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void SetParams68(void* a, void* b) = 0; // +0x68
};

class IBatchD_MatSubParent
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0;
    virtual uint16 FindVar99(const char* name, int32 a, int32 flags) = 0;                                // +0x318
    virtual uint16 FindVar100(const char* name, void* b, int32 c, int32 flags, void* out) = 0;           // +0x320
};

class IBatchD_VoiceCodecInner
{
public:
    virtual void v0() = 0;
    virtual bool Init08(int32 a, int32 b, int32* pFrameBytes, void* pRaw) = 0; // +0x08
    virtual void Release10() = 0;                                              // +0x10
};

class IBatchD_CursorXform
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0;
    virtual void v128() = 0; virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0;
    virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0;
    virtual void v136() = 0; virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0;
    virtual void v140() = 0; virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0;
    virtual void v144() = 0; virtual void v145() = 0; virtual void v146() = 0;
    virtual void TransformCursor498(int32* x, int32* y) = 0; // +0x498
};

class IBatchD_MatAddRef60
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void AddRef60() = 0; // +0x60
};

class IBatchD_MatSubFlags
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0;
    virtual void v128() = 0; virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0;
    virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0;
    virtual void v136() = 0; virtual void v137() = 0; virtual void v138() = 0;
    virtual bool CheckFlag458() = 0; // +0x458
    virtual bool CheckFlag460() = 0; // +0x460
};

class IBatchD_SpeexCodec
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0;
    virtual void SetCtl50(int32 ctl, int32 val) = 0; // +0x50
    virtual void SetCtl58(int32 ctl, int32 val) = 0; // +0x58
};

struct BatchD_InputEvent20
{
    int32 m_nType;
    int32 m_nTick;
    int32 m_nData;
    int32 m_nData2;
    int32 m_nData3;
};

struct BatchD_AsyncSlot16
{
    int32 m_nSeq;
    int32 m_nRefCount;
    void* m_hFile;
};
static_assert(sizeof(BatchD_AsyncSlot16) == 16, "BatchD_AsyncSlot16");

extern "C" bool __fastcall BatchD_SortLess(void* pred, BatchD_SortItem32* a, BatchD_SortItem32* b);
extern "C" void* g_BatchD_PackBaseVtbl;
extern "C" void* g_BatchD_PackVtbl;
extern "C" void __fastcall BatchD_PackInitSub(void* sub);
extern "C" void __fastcall BatchD_InputPostRaw(uint8* self, int32 type, int32 tick, int32 code, int32 data2, int32 data3);
extern "C" void __fastcall BatchD_InputPostSlot(uint8* self, int32 slot, int32 type, int32 tick, int32 d1, int32 d2, int32 d3);
extern "C" void __fastcall BatchD_PakRelA(void* self);
extern "C" void __fastcall BatchD_PakRelB(void* a, void* b, void* c, void* d, uint64 z);
extern "C" void __fastcall BatchD_PakRelC(void* self, void* dep);
extern "C" uint8 g_BatchD_PakGlobalBase[0x900000];
extern "C" uint32 g_nBatchD_MatFrameFlags;
extern "C" uint8 g_BatchD_MatSymA;
extern "C" uint8 g_BatchD_MatSymB;
extern "C" IBatchD_MatShader68* __fastcall BatchD_DynCastShader(void* obj, int32 a, void* b, void* c, int32 d);
extern "C" IMatShaderApplyFs* g_BatchD_ShaderApplyTable[256];
extern "C" uint16 __fastcall BatchD_MatSubFind100(void* sub, const char* name, void* b, int32 c, int32 flags, void* out);
extern "C" uint16 __fastcall BatchD_MatSubFind99(void* sub, const char* name, int32 a, int32 flags);
extern "C" BatchD_AsyncSlot16 g_BatchD_AsyncSlots[1024];
extern "C" uint8 g_BatchD_AsyncCS[40];
extern "C" uint8 g_BatchD_AsyncPool[64];
extern "C" void __fastcall BatchD_AsyncPoolFree(void* pool, uint32 idx);
extern "C" IBatchD_CursorXform* g_pBatchD_CursorXform;
extern "C" char* __fastcall BatchD_Strncpy(char* dst, const char* src, int64 n);
extern "C" void __fastcall BatchD_Vec48Grow(void* vec, int32 add);
extern "C" void* __fastcall BatchD_Memmove(void* dst, const void* src, size_t n);
extern "C" void __fastcall BatchD_Vec48Construct(void* elem);
extern "C" uint8 g_BatchD_JobCS[40];
extern "C" int32 g_nBatchD_JobPending;
extern "C" uint8 g_BatchD_JobCondVar[8];
extern "C" int32 __fastcall BatchD_Ftell(void* fp);
extern "C" void __fastcall BatchD_InputClearButtons(uint8* self, int32 lo, int32 hi);
extern "C" void __fastcall BatchD_InputClearAnalogs(uint8* self, int32 lo, int32 hi);
extern "C" void __fastcall BatchD_InputResetState(uint8* self, bool bFull);
extern "C" void __fastcall BatchD_MatPrecache(void* mat, int32 a, int32 b, int32 c);
extern "C" void __fastcall BatchD_ZipClearSub(void* sub);
extern "C" void* __fastcall BatchD_ZipOpenFile(void* dir, void* path);
extern "C" void __fastcall BatchD_Vec16Grow(void* vec, int32 add);
extern "C" uint32 g_nBatchD_FsMaxThreads;
extern "C" uint8 g_bBatchD_FsDirty;
extern "C" IMatTextureRef* __fastcall BatchD_TexFind(const char* name);
extern "C" IMatTextureRef* __fastcall BatchD_TexCreate(const char* name, void* a, void* b, int32 flags, void* z);
extern "C" void* g_BatchD_NetMsgVtbl;
extern "C" void __fastcall BatchD_SendNetMsg(void* cl, void* msg, bool a, bool b, bool c);
extern "C" IBatchD_MatAddRef60* __fastcall BatchD_MatCreate(const char* name, bool bFlag, int32 kind);
extern "C" void __fastcall BatchD_MatRegister(void* tbl, IBatchD_MatAddRef60* mat);
extern "C" int32 __fastcall BatchD_Vsnprintf(char* dst, int64 maxLen, const char* fmt, va_list ap);
extern "C" int32 __fastcall BatchD_Stricmp(const char* a, const char* b);
extern "C" uint8 g_BatchD_MatSysIface;
extern "C" void* __fastcall BatchD_FallbackIface(const char* name);
extern "C" int32 __fastcall BatchD_LocFindIdx(void* self, const char* name);
extern "C" int32 __fastcall BatchD_VpkFindIdx(void* self, const char* name);

// @decomp va=0x1403a0210 symbol=CInputSystem_SetFocusEvent status=cleaned name=CInputSystem::SetFocusEvent subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem_SetFocusEvent(uint8* self, int32 evType)
{
    if (*reinterpret_cast<int32*>(self + 0x1780) <= 0)
        return;
    switch (evType)
    {
    case 0xCE: self[0x1B] = 1; break;
    case 0xD0: self[0x1B] = 0; break;
    }
    BatchD_InputPostRaw(self, evType, *reinterpret_cast<int32*>(self + 0xCDC), 0, 0, 0);
}


// ============================================================================
// Batch H — FileSystem, MaterialSystem, ColorCorr & Input Loops (subsys=files_and_rpak)
// ============================================================================

extern "C" __declspec(dllimport) void __stdcall VariantInit(void* pvarg);

class IBatchH_ImeProp
{
public:
    virtual void v0() = 0; virtual void v1() = 0;
    virtual uint32 Release10() = 0;                                                       // +0x10
    virtual void v3() = 0;
    virtual int32 EnumRanges20(uint32 a, void* outEnum, void* z) = 0;                     // +0x20
    virtual int32 GetValue28(uint32 a, void* range, void* outVar) = 0;                    // +0x28
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
    virtual int32 Clear50(uint32 a, void* range) = 0;                                     // +0x50
    virtual void v11() = 0;
    virtual int32 GetProperty60(const void* guid, IBatchH_ImeProp** outProp) = 0;         // +0x60
};

class IBatchH_ZipRelease98
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0;
    virtual void Release98(int32 flags) = 0; // +0x98
};

class IBatchH_CCReset88
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void Reset88(int32 a, int32 b, int32 c) = 0; // +0x88
};

class IBatchH_InputStackHost
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual void ReleaseCursor58(int32 cursor) = 0; // +0x58
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
    virtual void SetCursor118(void* cur) = 0; // +0x118
    virtual void v36() = 0;
    virtual void ShowCursor128() = 0;         // +0x128
    virtual void HideCursor130() = 0;         // +0x130
};

struct BatchH_FsIter
{
    int32 m_nIdx;          // +0x00
    uint8 m_pad04[0x1C];
    int32 m_nDirect;       // +0x20
    uint8 m_pad24[0x1C];
    int32 m_nPos;          // +0x40
    uint8 m_pad44[4];
    uint8 m_DirectPath[0x148]; // +0x48
    uint8 m_bFlag190;      // +0x190
    uint8 m_pad191[7];
};

struct BatchH_ZipListNode16
{
    IBatchH_ZipRelease98* m_pObj;
    uint16                m_nPrev;
    uint16                m_nNext;
    uint32                m_pad0C;
};
static_assert(sizeof(BatchH_ZipListNode16) == 16, "BatchH_ZipListNode16");

extern "C" void __fastcall BatchH_FsIterInit(BatchH_FsIter* it, void* fs, const char** pName, const char* pathId, int32 z);
extern "C" void* __fastcall BatchH_FsIterNext(BatchH_FsIter* it);
extern "C" int64 __fastcall BatchH_FsQuerySize(void* fs, void* pathEntry, const char* fileName);
extern "C" void __fastcall BatchH_FsIterCleanup(BatchH_FsIter* it);
extern "C" Guid16 g_BatchH_GuidDispAttr;
extern "C" void* g_pBatchH_IfaceA;
extern "C" void* g_pBatchH_IfaceB;
extern "C" uint8 g_BatchH_IfaceC;
extern "C" void* __fastcall BatchH_CreateIfaceFallback(const char* name, int32 zero);
extern "C" uint16 g_wBatchH_ZipHead;
extern "C" uint16 g_wBatchH_ZipFree;
extern "C" BatchH_ZipListNode16* g_pBatchH_ZipNodes;
extern "C" void __fastcall BatchH_ZipUnlink(void* nodes, uint16 idx);
extern "C" void __fastcall BatchH_FsLogSearchPath(void* self, int32 level, const char* fmt, const char* path);
extern "C" void __fastcall BatchH_Strlwr(char* s);
extern "C" int32 __cdecl BatchH_Snprintf(char* dst, int64 maxLen, const char* fmt, ...);
extern "C" IBatchH_InputStackHost* g_pBatchH_InputHost;
extern "C" uint8 g_bBatchH_HasCursor;
extern "C" int32 g_nBatchH_SavedCursor;
extern "C" int32 g_nBatchH_MatSysMode;
extern "C" void* g_pBatchH_MatSysCb1;
extern "C" void* g_pBatchH_MatSysCb2;
extern "C" bool __fastcall BatchH_MatSysInitA(void* self, void* fn);
extern "C" int32 __fastcall BatchH_MatSysInitB(void* self);
extern "C" void __fastcall BatchH_MatSysFactory();
extern "C" void __fastcall BatchH_MatSysCb();
extern "C" void __fastcall BatchH_CCDestroy(void* item);

// @decomp va=0x140387580 symbol=CBaseFileSystem_SizeByName status=cleaned name=CBaseFileSystem::SizeByName subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int64 CBaseFileSystem_SizeByName(uint8* self, const char* fileName, const char* pathID)
{
    if (!fileName || fileName[0] == '\0')
        return 0;

    uint8* fs = self - 8;
    int64 result = 0;
    BatchH_FsIter it;
    BatchH_FsIterInit(&it, fs, &fileName, pathID, 0);
    void* entry;
    if (it.m_nDirect != 0)
    {
        it.m_nPos = 0;
        it.m_nIdx = -1;
        it.m_bFlag190 = 0;
        entry = BatchH_FsIterNext(&it);
    }
    else
    {
        entry = it.m_DirectPath;
    }
    if (entry)
    {
        const char* name = fileName;
        do
        {
            result = BatchH_FsQuerySize(fs, entry, name);
            if (result >= 0)
                break;
            entry = BatchH_FsIterNext(&it);
        } while (entry);
    }
    BatchH_FsIterCleanup(&it);
    return result;
}



// ============================================================================
// Batch J — Zero/Low-Saved-Reg FileSystem, Material & IME Ops (subsys=files_and_rpak)
// ============================================================================

class IBatchJ_FsOps
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0;
    virtual void Seek378(void* f, int64 pos, int32 whence) = 0;                  // +0x378
    virtual void v112() = 0; virtual void v113() = 0;
    virtual int64 Read390(void* dst, int64 maxBytes, int64 nBytes, void* f) = 0; // +0x390
    virtual void v115() = 0; virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0;
    virtual void v119() = 0; virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0;
    virtual void v123() = 0; virtual void v124() = 0; virtual void v125() = 0;
    virtual int32 Tell3F0(void* f) = 0;                                          // +0x3F0
};

class IBatchJ_PackStream28
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0;
    virtual int64 Read28(int32 id, void* dst, int64 maxBytes, int64 nBytes, int64 off) = 0; // +0x28
};

class IBatchJ_MatMgr58
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual void Unbind58(void* p) = 0; // +0x58
};

class IBatchJ_ComIme
{
public:
    virtual int32 QueryInterface00(const Guid16* iid, void** ppv) = 0; // +0x00
    virtual uint32 AddRef08() = 0;                                     // +0x08
    virtual uint32 Release10() = 0;                                    // +0x10
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual int32 GetObj30(uint32 cookie, IBatchJ_ComIme** outObj) = 0; // +0x30
};

extern "C" int64 __fastcall BatchJ_VpkRead(void* vpk, void* entry, void* dst, int64 count);
extern "C" bool __fastcall BatchJ_MatInit(void* mat, int32 a, int32 b, int32 c);
extern "C" void __fastcall BatchJ_MatLock();
extern "C" void* g_pBatchJ_MatSymTbl;
extern "C" const char* __fastcall BatchJ_SymString(void* tbl, uint16* pSym);
extern "C" void __fastcall BatchJ_MatLoadVars(void* mat, const char* name, int32 flags);
extern "C" bool __fastcall BatchJ_MatHasShader(void* mat);
extern "C" void __fastcall BatchJ_MatCreateShader(void* mat);
extern "C" void __fastcall BatchJ_MatBindTex(void* mat);
extern "C" void __fastcall BatchJ_MatFinalize(void* mat);
extern "C" void __fastcall BatchJ_MatUnlockCheck();
extern "C" uint8 g_BatchJ_MatMgr58Raw[16];
extern "C" void __fastcall BatchJ_MatFreeSub(void* sub, bool bFlag);
extern "C" void __fastcall BatchJ_MatClearA(void* mat);
extern "C" void __fastcall BatchJ_MatClearB(void* mat);
extern "C" Guid16 g_BatchJ_ImeIID_A;
extern "C" Guid16 g_BatchJ_ImeIID_B;
extern "C" void __fastcall BatchJ_ImeUpdate3(void* base, void* obj);
extern "C" void __fastcall BatchJ_ImeUpdate4(void* base, void* obj);
extern "C" void* __fastcall BatchJ_VpkLookupName(void* vpk, const char* fullPath);

struct BatchJ_MatPrecacheObj
{
    uint8  m_pad00[0x10];
    void*  m_pKeyValues;   // +0x10
    uint8  m_pad18[4];
    uint16 m_nNameSym;     // +0x1C
    uint16 m_pad1E;
    int32  m_nLoadFlags;   // +0x20
    uint16 m_pad24;
    uint16 m_nFlags;       // +0x26
    uint8  m_pad28[0xFC];
    int32  m_nRefGen;      // +0x124
};



// ============================================================================
// Batch K — Final Clean FileSystem, Material & Input Helpers (subsys=files_and_rpak)
// ============================================================================

extern "C" __declspec(dllimport) void* __stdcall SetCapture(void* hwnd);

class IBatchK_MatSubParent
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0;
    virtual void GetVec3_378(int16 idx, uint32* out) = 0; // +0x378
    virtual void GetVec4_380(int16 idx, uint32* out) = 0; // +0x380
};

class IBatchK_FsSync368
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0;
    virtual void Sync368(void* f, int32 a) = 0; // +0x368
};

// @decomp va=0x140387df0 symbol=CBaseFileSystem_SyncHandle status=cleaned name=CBaseFileSystem::SyncHandle subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_SyncHandle(void* self, uint8* fh, int32 a)
{
    (void)self;
    if (!fh)
        return;
    void* osFile = *reinterpret_cast<void**>(fh + 0x78);
    if (osFile)
    {
        (*reinterpret_cast<IBatchK_FsSync368**>(fh + 0x80))->Sync368(osFile, a);
        return;
    }
    uint8* pack = *reinterpret_cast<uint8**>(fh + 0x10);
    if (pack)
    {
        uint8* inner = *reinterpret_cast<uint8**>(pack + 0x10);
        void* innerFile = *reinterpret_cast<void**>(inner + 0x78);
        if (innerFile)
            (*reinterpret_cast<IBatchK_FsSync368**>(inner + 0xD8))->Sync368(innerFile, a);
    }
}
