// Thread-safe RichText wrappers guarding RichTextCommon methods with a critical section.

#include <stdint.h>
#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

struct ISurfaceRT
{
    void** vtable;
    uint16_t GetCharIndex(const char* name)
    {
        typedef uint16_t (*Fn)(ISurfaceRT*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x500))(this, name);
    }
};

extern "C" ISurfaceRT* g_pSurfaceRT;

struct RichTextThreadSafe
{
    void** vtable;
    uint8_t pad008[0x278];
    void* m_pVertScrollBar;      // +0x280
    uint8_t pad288[0x70];
    uint8_t m_bRecalcLineBreaks; // +0x2f8
    uint8_t pad2f9[3];
    int32_t m_iFirstLineOffset;  // +0x2fc
    uint8_t pad300[0xc8];
    uint8_t m_cs[0x28];          // +0x3c8
};

struct PanelCriticalSectionLock
{
    RichTextThreadSafe* panel;
    void* cs;

    __forceinline explicit PanelCriticalSectionLock(RichTextThreadSafe* self)
    {
        constexpr size_t csOff = 0x3c8;
        uint64_t csAddr, ownerAddr;
        _addcarry_u64(0, reinterpret_cast<uint64_t>(self), csOff, &csAddr);
        _subborrow_u64(0, csAddr, csOff, &ownerAddr);
        panel = reinterpret_cast<RichTextThreadSafe*>(ownerAddr);
        cs = reinterpret_cast<void*>(csAddr);
        EnterCriticalSection(cs);
    }

    __forceinline ~PanelCriticalSectionLock()
    {
        LeaveCriticalSection(cs);
    }

    PanelCriticalSectionLock(const PanelCriticalSectionLock&) = delete;
    PanelCriticalSectionLock& operator=(const PanelCriticalSectionLock&) = delete;
};

extern "C" void* RichTextCommon_vfunc_283(RichTextThreadSafe* self, void* a, void* b, void* c);
extern "C" void RichTextCommon_vfunc_271(RichTextThreadSafe* self, bool a, bool b, float c);
extern "C" void RichTextCommon_vfunc_288(RichTextThreadSafe* self, int a, void* b, void* c);
extern "C" void RichTextCommon_vfunc_241(RichTextThreadSafe* self, int a, void* b, int c);
extern "C" void RichTextCommon_vfunc_242(RichTextThreadSafe* self, int a, void* b, int c);
extern "C" int RichTextCommon_vfunc_289(RichTextThreadSafe* self, int a, int b);
extern "C" bool RichTextCommon_vfunc_14(RichTextThreadSafe* self, void* a);
extern "C" int RichTextCommon_vfunc_295(RichTextThreadSafe* self, void* a);

// @decomp va=0x1404e0880 symbol=RichTextTS_vfunc_271 status=matched name=vgui::RichTextThreadSafe::vfunc_271 subsys=vgui_and_input
extern "C" void RichTextTS_vfunc_271(RichTextThreadSafe* self, bool a, bool b, float c)
{
    PanelCriticalSectionLock lock(self);
    RichTextCommon_vfunc_271(lock.panel, a, b, c);
}

// @decomp va=0x1404e1540 symbol=RichTextTS_vfunc_288 status=matched name=vgui::RichTextThreadSafe::vfunc_288 subsys=vgui_and_input
extern "C" void RichTextTS_vfunc_288(RichTextThreadSafe* self, int a, void* b, void* c)
{
    PanelCriticalSectionLock lock(self);
    RichTextCommon_vfunc_288(lock.panel, a, b, c);
}

// @decomp va=0x1404dff40 symbol=RichTextTS_vfunc_241 status=matched name=vgui::RichTextThreadSafe::vfunc_241 subsys=vgui_and_input
extern "C" void RichTextTS_vfunc_241(RichTextThreadSafe* self, int a, void* b, int c)
{
    PanelCriticalSectionLock lock(self);
    RichTextCommon_vfunc_241(lock.panel, a, b, c);
}

// @decomp va=0x1404dfed0 symbol=RichTextTS_vfunc_242 status=matched name=vgui::RichTextThreadSafe::vfunc_242 subsys=vgui_and_input
extern "C" void RichTextTS_vfunc_242(RichTextThreadSafe* self, int a, void* b, int c)
{
    PanelCriticalSectionLock lock(self);
    RichTextCommon_vfunc_242(lock.panel, a, b, c);
}
