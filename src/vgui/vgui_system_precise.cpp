// @decomp-flags /fp:precise
// VGUI system clipboard/config helpers and control stick/unlink operations.

#include "tier0/platform.h"
#include <math.h>
#include <string.h>
#pragma intrinsic(strlen)

namespace VguiStickUnlinkImpl
{

struct ListPanelScrollA { u8 pad0[0x3C4]; float stickY; u8 pad1[0x08]; float deadzone; };
struct ListPanelScrollB { u8 pad0[0x388]; float stickY; u8 pad1[0x14]; float deadzone; };

struct Vec2 { float x, y; };
struct QuadVert { float x, y, u, v; u32 color; float padding; };
struct QuadVertex
{
    float x, y;     // 0x00
    float u, v;     // 0x08? wait: look at offsets:
};
// Check exact offsets from 0x14053ea80:
// v0: [0x00]=x0, [0x04]=y0, [0x08]=z, [0x0c]=col, [0x10]=u0, [0x14]=v0
// v1: [0x18]=x1, [0x1c]=y0, [0x20]=z, [0x24]=col, [0x28]=u1, [0x2c]=v0
// v2: [0x30]=x1, [0x34]=y1, [0x38]=z, [0x3c]=col, [0x40]=u1, [0x44]=v1
// v3: [0x48]=x0, [0x4c]=y1, [0x50]=z, [0x54]=col, [0x58]=u0, [0x5c]=v1
struct GuiVert
{
    float x, y, z;
    u32 color;
    float u, v;
};

struct Node16_24 { u8 data[0x10]; u16 prev; u16 next; u32 pad; };
struct Bucket16_10 { u16 head; u16 tail; u16 count; u16 a; u16 b; };
struct MultiList16_24
{
    Node16_24* nodes; // 0x00
    u64 pad0[2];      // 0x08
    Bucket16_10* buckets; // 0x18
    u64 pad1[6];      // 0x20
    u8 pad2[0x4];     // 0x50
    int numAllocated; // 0x54
};

struct Node16_80 { u8 data[0x48]; u16 prev; u16 next; u8 tail[0x4]; };
struct UtlLL16_80
{
    Node16_80* memory; // 0x00
    u16 allocCount;    // 0x08
    u16 growSize;      // 0x0A
    u8 pad0[0x0C];     // 0x0C
    u16 head;          // 0x18
    u16 tail;          // 0x1A
    u16 firstFree;     // 0x1C
    u16 elemCount;     // 0x1E
    u16 numAlloc;      // 0x20
    u16 maxElem;       // 0x22
};

struct Node32_5E0 { u8 data[0x5D8]; int prev; int next; };
struct UtlLL32_5E0
{
    Node32_5E0* memory; // 0x00
    int allocCount;     // 0x08
    int growSize;       // 0x0C
    u64 pad0;           // 0x10
    int head;           // 0x18
    int tail;           // 0x1C
    int firstFree;      // 0x20
    int elemCount;      // 0x24
    int numAlloc;       // 0x28
    int maxElem;        // 0x2C
};

struct IntrusiveOwner
{
    u8 pad0[0xB8];
    struct IntrusiveNode* head;
    u64 pad1;
    int count;
};

struct IntrusiveNode
{
    u8 pad0[0x28];
    IntrusiveOwner* owner; // 0x28
    u8 pad1[0x78];
    IntrusiveNode* prev;   // 0xA8
    IntrusiveNode* next;   // 0xB0
    u8 pad2[0x14];
    u8 linked;             // 0xCC
};

struct InputWin32
{
    u8 pad0[0x368];
    u8 defaultContext[0x5D8];
    int activeContext;
    u32 pad1;
    u8* contexts;
};

}
namespace VguiStickUnlinkImpl {

// @decomp va=0x1404b3f60 symbol=ListPanel_OnStick status=cleaned name=vgui::ListPanel::OnStick subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_OnStick(ListPanelScrollA* self, int axis, int rawVal)
{
    if (axis != 3)
        return;
    float v = (static_cast<float>(rawVal) - -32768.0f) * 2.0f / 65535.0f - 1.0f;
    self->stickY = v;
    if (static_cast<float>(fabs(v)) < self->deadzone)
        self->stickY = 0.0f;
}

// @decomp va=0x1404ebbe0 symbol=SectionedListPanel_OnStick status=cleaned name=vgui::SectionedListPanel::OnStick subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SectionedListPanel_OnStick(ListPanelScrollB* self, int axis, int rawVal)
{
    if (axis != 3)
        return;
    float v = (static_cast<float>(rawVal) - -32768.0f) * 2.0f / 65535.0f - 1.0f;
    self->stickY = v;
    if (static_cast<float>(fabs(v)) < self->deadzone)
        self->stickY = 0.0f;
}

// @decomp va=0x14052e370 symbol=UtlLL32_5E0_Unlink status=cleaned name=CUtlLinkedList::Unlink_5E0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlLL32_5E0_Unlink(UtlLL32_5E0* self, int elem)
{
    if ((u32)elem < (u32)self->allocCount && elem <= self->maxElem)
    {
        Node32_5E0& node = self->memory[elem];
        if (node.prev != elem)
        {
            if (node.prev != -1)
                self->memory[node.prev].next = node.next;
            else
                self->head = node.next;

            if (node.next != -1)
                self->memory[node.next].prev = node.prev;
            else
                self->tail = node.prev;

            node.next = elem;
            node.prev = elem;
            --self->elemCount;
        }
    }
}

namespace VguiHandlesUnlinkImpl
{
struct Node16_40 { u8 data[0x20]; u16 prev; u16 next; u8 tail[0x4]; };
struct UtlLL16_40
{
    Node16_40* memory; // 0x00
    u16 allocCount;    // 0x08
    u16 growSize;      // 0x0A
    u8 pad0[0x0C];     // 0x0C
    u16 head;          // 0x18
    u16 tail;          // 0x1A
    u16 firstFree;     // 0x1C
    u16 elemCount;     // 0x1E
    u16 numAlloc;      // 0x20
    u16 maxElem;       // 0x22
};

struct Node16_8 { u32 data; u16 prev; u16 next; };
struct UtlLL16_8
{
    Node16_8* memory;
    u16 allocCount;
    u16 growSize;
    u8 pad0[0x0C];
    u16 head;
    u16 tail;
    u16 firstFree;
    u16 elemCount;
    u16 numAlloc;
    u16 maxElem;
};

struct Node32_24 { u8 data[0x10]; int prev; int next; };
struct UtlLL32_24
{
    Node32_24* memory;
    int allocCount;
    int growSize;
    u64 pad0;
    int head;
    int tail;
    int firstFree;
    int elemCount;
    int numAlloc;
    int maxElem;
};

struct HandleEntry16 { u32 serial; u32 pad; void* ptr; };
struct CVGuiHandles
{
    u8 pad0[0x10];
    HandleEntry16* entries; // 0x10
    u64 pad1[2];            // 0x18
    u32 capacity;           // 0x28
};
}
namespace VguiHandlesUnlinkImpl {

// @decomp va=0x14052ece0 symbol=UtlLL16_8_Unlink status=cleaned name=CUtlLinkedList::Unlink_8 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlLL16_8_Unlink(UtlLL16_8* self, u16 elem)
{
    if (elem < self->allocCount && elem <= self->maxElem)
    {
        Node16_8& node = self->memory[elem];
        if (node.prev != elem)
        {
            if (node.prev != 0xFFFF)
                self->memory[node.prev].next = node.next;
            else
                self->head = node.next;

            if (node.next != 0xFFFF)
                self->memory[node.next].prev = node.prev;
            else
                self->tail = node.prev;

            node.next = elem;
            node.prev = elem;
            --self->elemCount;
        }
    }
}
} // namespace VguiHandlesUnlinkImpl
} // namespace VguiStickUnlinkImpl

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// VGUI system utilities: frame timing, clipboard, disk space, config, cmdline
// ---------------------------------------------------------------------------

namespace W8Sys
{

struct IFileSystem
{
    void** vtbl;
    void* Open(const char* pFileName, const char* pOptions, const char* pathID, int unk)
    {
        return reinterpret_cast<void*(*)(void*, const char*, const char*, const char*, int)>(vtbl[0x10 / 8])(this, pFileName, pOptions, pathID, unk);
    }
    void Close(void* file)
    {
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x18 / 8])(this, file);
    }
};

struct IInput
{
    void** vtbl;
    void GetCursorPos(int& x, int& y)
    {
        reinterpret_cast<void(*)(void*, int&, int&)>(vtbl[0x40 / 8])(this, x, y);
    }
};

struct KeyValues
{
    void SaveToFile(IFileSystem* pFS, void* hFile, int unk, int unk2);
};

struct CSystem
{
    void**      vtbl;              // +0x00
    u8          m_bInFrame;        // +0x08
    u8          pad_09[0x17];
    double      m_flLastActionTime;// +0x20
    int         m_nLastCursorX;    // +0x28
    int         m_nLastCursorY;    // +0x2c
    double      m_flFrameTime;     // +0x30
    KeyValues*  m_pUserConfigData; // +0x38
    char        m_szUserConfigFile[0x104]; // +0x40
    char        m_szUserConfigPath[0x104]; // +0x144

    double GetCurrentTime()
    {
        return reinterpret_cast<double(*)(void*)>(vtbl[0x28 / 8])(this);
    }
    int GetTimeMillis()
    {
        return reinterpret_cast<int(*)(void*)>(vtbl[0x30 / 8])(this);
    }
    const char* GetCommandLine()
    {
        return reinterpret_cast<const char*(*)(void*)>(vtbl[0xb8 / 8])(this);
    }
};

} // namespace W8Sys

namespace W8Sys {

extern "C"
{
    extern IInput g_Input_w8sys;
    extern u8* g_pFileSystem_w8sys;

    __declspec(dllimport) void* w8sys_GetDesktopWindow();
    __declspec(dllimport) int w8sys_OpenClipboard(void* hWnd);
    __declspec(dllimport) void* w8sys_GetClipboardData(unsigned int uFormat);
    __declspec(dllimport) s64 w8sys_GlobalSize(void* hMem);
    __declspec(dllimport) void* w8sys_GlobalLock(void* hMem);
    __declspec(dllimport) int w8sys_GlobalUnlock(void* hMem);
    __declspec(dllimport) int w8sys_CloseClipboard();
    __declspec(dllimport) int w8sys_GetDiskFreeSpaceExA(const char* dir, u64* freeBytesAvail, u64* totalBytes, u64* totalFree);
    char* w8sys_strstr(char* haystack, const char* needle);
    const char* w8sys_strstr_c(const char* haystack, const char* needle);
    void w8sys_memcpy(void* dst, const void* src, s64 size);
    void w8sys_strncpy(char* dst, const char* src, size_t n);
    void w8sys_parse_param(const char* src, char* dst, int maxLen);
    void w8sys_kv_save_to_file(KeyValues* kv, IFileSystem* pFS, void* hFile, int a, int b);
}

// @decomp va=0x1405128d0 symbol=W8_CSystem_SaveUserConfigFile status=cleaned name=CSystem::SaveUserConfigFile subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_CSystem_SaveUserConfigFile(CSystem* self)
{
    KeyValues* kv = self->m_pUserConfigData;
    if (!kv)
        return;
    IFileSystem* pFS = g_pFileSystem_w8sys ? reinterpret_cast<IFileSystem*>(g_pFileSystem_w8sys + 8) : nullptr;
    void* f = pFS->Open(self->m_szUserConfigFile, "wb", self->m_szUserConfigPath, 0);
    if (!f)
        return;
    w8sys_kv_save_to_file(kv, pFS, f, 0, 0);
    pFS->Close(f);
}

// @decomp va=0x140511fa0 symbol=W8_CSystem_GetClipboardTextW status=cleaned name=CSystem::GetClipboardText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s64 W8_CSystem_GetClipboardTextW(CSystem* self, s64 offset, wchar_t* buf, s64 bufLen)
{
    s64 count = 0;
    if (buf && bufLen > 0)
    {
        if (w8sys_OpenClipboard(w8sys_GetDesktopWindow()))
        {
            void* hMem = w8sys_GetClipboardData(13);
            if (hMem)
            {
                s64 avail = w8sys_GlobalSize(hMem) - offset;
                if (avail > 0)
                {
                    if (bufLen < avail)
                        avail = bufLen;
                    void* ptr = w8sys_GlobalLock(hMem);
                    if (ptr)
                    {
                        w8sys_memcpy(buf, static_cast<wchar_t*>(ptr) + offset, avail);
                        count = static_cast<u64>(avail) >> 1;
                        w8sys_GlobalUnlock(hMem);
                    }
                }
            }
        }
        w8sys_CloseClipboard();
    }
    return count;
}
} // namespace W8Sys