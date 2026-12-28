#include "tier0/platform.h"

struct IKeyValuesSystem_MF
{
    void** m_vtable;
    void* AllocKeyValuesMemory(int size)
    {
        typedef void* (*Fn)(IKeyValuesSystem_MF*, int);
        return reinterpret_cast<Fn>(m_vtable[1])(this, size);
    }
    int GetSymbolForString(int* pOutCaseInsensitive, const char* name, bool bCreate)
    {
        typedef int (*Fn)(IKeyValuesSystem_MF*, int*, const char*, bool);
        return reinterpret_cast<Fn>(m_vtable[10])(this, pOutCaseInsensitive, name, bCreate);
    }
};

struct KeyValues_MF
{
    u32   m_nKeyName : 24;
    u32   m_nKeyNameCaseSensitive1 : 8;
    void* m_pValue;
    void* m_pPeer;
    void* m_pSub;
    void* m_pChain;
    union
    {
        u32 m_nFlags;
        struct
        {
            u16 m_pad28;
            u16 m_nKeyNameCaseSensitive2;
        };
    };
    void* m_pUnk30;
    void* m_pUnk38;
    void* m_pUnk40;
    void* m_pUnk48;
};

extern "C" IKeyValuesSystem_MF g_pKeyValuesSystem_141F105C0;

static FORCEINLINE void VGui_PostKeyValueImpl(void* self, const char* name, void (*post)(void*, void*))
{
    KeyValues_MF* kv = static_cast<KeyValues_MF*>(g_pKeyValuesSystem_141F105C0.AllocKeyValuesMemory(0x50));
    if (kv)
    {
        kv->m_nKeyName = 0;
        kv->m_nKeyNameCaseSensitive1 = 0;
        kv->m_nFlags = 0;
        kv->m_pUnk38 = nullptr;
        kv->m_pUnk30 = nullptr;
        kv->m_pUnk40 = nullptr;
        kv->m_pValue = nullptr;
        kv->m_pPeer = nullptr;
        kv->m_pSub = nullptr;
        int cs = -1;
        int sym = g_pKeyValuesSystem_141F105C0.GetSymbolForString(&cs, name, true);
        kv->m_nKeyName = cs & 0xFFFFFF;
        kv->m_nKeyNameCaseSensitive1 = static_cast<u8>(sym);
        kv->m_nKeyNameCaseSensitive2 = static_cast<u16>(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }
    post(self, kv);
}

struct RBNode16_MF
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
};

struct CUtlRBTree16_MF
{
    void*        m_pLessFunc;
    RBNode16_MF* m_pElements;
    u8           m_pad10[0x10];
    u16          m_Root;
};

template <RBNode16_MF* (*LinksFn)(CUtlRBTree16_MF*, u16)>
static FORCEINLINE u16 NextInorderShortImpl(CUtlRBTree16_MF* tree, u16 index)
{
    if (LinksFn(tree, index)->m_Right != 0xFFFF)
    {
        u16 cur = LinksFn(tree, index)->m_Right;
        while (LinksFn(tree, cur)->m_Left != 0xFFFF)
            cur = LinksFn(tree, cur)->m_Left;
        return cur;
    }
    u16 parent = LinksFn(tree, index)->m_Parent;
    while (LinksFn(tree, LinksFn(tree, index)->m_Parent)->m_Right == index)
    {
        index = parent;
        if (parent == 0xFFFF)
            break;
        parent = LinksFn(tree, parent)->m_Parent;
    }
    return parent;
}

struct FreeNode_MF
{
    FreeNode_MF* m_pNext;
};

struct IMemAlloc_MF
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0;
    virtual void Free(void* p) = 0; // +0x28
};

struct QueuedBuf_MF
{
    void* m_pVtbl;
    u8*   m_pData;
    u32   m_nOffset;
};

extern "C" IMemAlloc_MF* g_pMemAlloc_MF;
extern "C" IMemAlloc_MF* CreateGlobalMemAlloc_MF();
extern "C" u8 g_MatQueue_1403CBAF0;
extern "C" QueuedBuf_MF* MatQueue_Alloc_1403DE660(void* q, int size, int id);
extern "C" void MatQueue_Submit_1403DF1B0(u32 bytes);

static FORCEINLINE void FreeList_ClearImpl(FreeNode_MF*& head, FreeNode_MF*& tail)
{
    FreeNode_MF* cur = head;
    if (cur)
    {
        do
        {
            IMemAlloc_MF* alloc = g_pMemAlloc_MF;
            FreeNode_MF* prev = cur;
            cur = cur->m_pNext;
            if (!alloc)
            {
                alloc = CreateGlobalMemAlloc_MF();
                g_pMemAlloc_MF = alloc;
            }
            alloc->Free(prev);
        } while (cur);
        head = nullptr;
        tail = nullptr;
    }
}

static FORCEINLINE void MatSys_QueueVec3CmdImpl(void* vtbl, float x, float y, float z)
{
    QueuedBuf_MF* buf = MatQueue_Alloc_1403DE660(&g_MatQueue_1403CBAF0, 0x18, 7);
    u8* p = buf->m_pData + buf->m_nOffset;
    *reinterpret_cast<u64*>(p + 8) = 0;
    *reinterpret_cast<u64*>(p + 16) = 0;
    *reinterpret_cast<void**>(p) = vtbl;
    *reinterpret_cast<float*>(p + 8) = x;
    *reinterpret_cast<float*>(p + 12) = y;
    *reinterpret_cast<float*>(p + 16) = z;
    MatQueue_Submit_1403DF1B0(0x18);
}

extern "C" void VGui_PostAction_1404C4FB0(void*, void*);
extern "C" RBNode16_MF* TreeLinks16_140481D30(CUtlRBTree16_MF*, u16);
extern "C" RBNode16_MF* TreeLinks16_140D289A0(CUtlRBTree16_MF*, u16);
extern "C" RBNode16_MF* TreeLinks16_140D280E0(CUtlRBTree16_MF*, u16);
extern "C" FreeNode_MF* g_ListHead_16069FC30;
extern "C" FreeNode_MF* g_ListTail_16069FC38;
extern "C" FreeNode_MF* g_ListHead_1635A70B0;
extern "C" FreeNode_MF* g_ListTail_1635A70B8;
extern "C" FreeNode_MF* g_ListHead_165C559C0;
extern "C" FreeNode_MF* g_ListTail_165C559C8;
extern "C" FreeNode_MF* g_ListHead_165DB16A0;
extern "C" FreeNode_MF* g_ListTail_165DB16A8;
extern "C" void* g_QueuedCmdVtbl_14041FA80;
extern "C" void* g_QueuedCmdVtbl_14041E3D0;
extern "C" void* g_QueuedCmdVtbl_14041E440;
extern "C" u8 g_TaskQueue_1402A0370;
extern "C" void* g_TaskVtbl_1402ADAA0;
extern "C" QueuedBuf_MF* (*g_TaskAlloc_14C1DF318)(void*, int, int);
extern "C" void (*g_TaskSubmit_14C1DF348)(u32 bytes);
extern "C" void* g_TaskVtbl_1402AF690;
extern "C" void (*g_TaskSubmit_14C1DF328)(u32 bytes);
extern "C" void* g_TaskVtbl_1402AF6E0;

// @decomp va=0x14049b2b0 symbol=VGui_PostKeyValue_14049B2B0 status=cleaned name=sub_14049b2b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGui_PostKeyValue_14049B2B0(void* self)
{
    VGui_PostKeyValueImpl(self, "CursorExited", VGui_PostAction_1404C4FB0);
}

// @decomp va=0x1404c78e0 symbol=VGui_PostKeyValue_1404C78E0 status=cleaned name=sub_1404c78e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGui_PostKeyValue_1404C78E0(void* self)
{
    VGui_PostKeyValueImpl(self, "KeyFocusTicked", VGui_PostAction_1404C4FB0);
}

// @decomp va=0x1404c7990 symbol=VGui_PostKeyValue_1404C7990 status=cleaned name=sub_1404c7990 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGui_PostKeyValue_1404C7990(void* self)
{
    VGui_PostKeyValueImpl(self, "OnMouseFocusTicked", VGui_PostAction_1404C4FB0);
}

// @decomp va=0x1404e35b0 symbol=VGui_PostKeyValue_1404E35B0 status=cleaned name=sub_1404e35b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGui_PostKeyValue_1404E35B0(void* self)
{
    VGui_PostKeyValueImpl(self, "MouseFocusTicked", VGui_PostAction_1404C4FB0);
}

// @decomp va=0x1404811d0 symbol=Tree_NextInorderShort_1404811D0 status=cleaned name=sub_1404811d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 Tree_NextInorderShort_1404811D0(CUtlRBTree16_MF* tree, u16 index)
{
    return NextInorderShortImpl<TreeLinks16_140481D30>(tree, index);
}

// @decomp va=0x140d11fa0 symbol=Tree_NextInorderShort_140D11FA0 status=cleaned name=sub_140d11fa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 Tree_NextInorderShort_140D11FA0(CUtlRBTree16_MF* tree, u16 index)
{
    return NextInorderShortImpl<TreeLinks16_140D289A0>(tree, index);
}

// @decomp va=0x140e5cd80 symbol=Tree_NextInorderShort_140E5CD80 status=cleaned name=sub_140e5cd80 subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 Tree_NextInorderShort_140E5CD80(CUtlRBTree16_MF* tree, u16 index)
{
    return NextInorderShortImpl<TreeLinks16_140D280E0>(tree, index);
}

// @decomp va=0x14029f620 symbol=FreeList_Clear_14029F620 status=cleaned name=sub_14029f620 subsys=engine_core
extern "C" DECOMP_NOINLINE void FreeList_Clear_14029F620()
{
    FreeList_ClearImpl(g_ListHead_16069FC30, g_ListTail_16069FC38);
}

// @decomp va=0x1403dde40 symbol=FreeList_Clear_1403DDE40 status=cleaned name=sub_1403dde40 subsys=rendering
extern "C" DECOMP_NOINLINE void FreeList_Clear_1403DDE40()
{
    FreeList_ClearImpl(g_ListHead_1635A70B0, g_ListTail_1635A70B8);
}

// @decomp va=0x140d87510 symbol=FreeList_Clear_140D87510 status=cleaned name=sub_140d87510 subsys=server_and_world
extern "C" DECOMP_NOINLINE void FreeList_Clear_140D87510()
{
    FreeList_ClearImpl(g_ListHead_165C559C0, g_ListTail_165C559C8);
}

// @decomp va=0x140f40680 symbol=FreeList_Clear_140F40680 status=cleaned name=sub_140f40680 subsys=particles
extern "C" DECOMP_NOINLINE void FreeList_Clear_140F40680()
{
    FreeList_ClearImpl(g_ListHead_165DB16A0, g_ListTail_165DB16A8);
}

// @decomp va=0x1403c61c0 symbol=MatSys_QueueVec3Cmd_1403C61C0 status=cleaned name=sub_1403c61c0 subsys=rendering
extern "C" DECOMP_NOINLINE void MatSys_QueueVec3Cmd_1403C61C0(void*, float x, float y, float z)
{
    MatSys_QueueVec3CmdImpl(&g_QueuedCmdVtbl_14041FA80, x, y, z);
}

// @decomp va=0x1403c62e0 symbol=MatSys_QueueVec3Cmd_1403C62E0 status=cleaned name=sub_1403c62e0 subsys=rendering
extern "C" DECOMP_NOINLINE void MatSys_QueueVec3Cmd_1403C62E0(void*, float x, float y, float z)
{
    MatSys_QueueVec3CmdImpl(&g_QueuedCmdVtbl_14041E3D0, x, y, z);
}

// @decomp va=0x1403c6360 symbol=MatSys_QueueVec3Cmd_1403C6360 status=cleaned name=sub_1403c6360 subsys=rendering
extern "C" DECOMP_NOINLINE void MatSys_QueueVec3Cmd_1403C6360(void*, float x, float y, float z)
{
    MatSys_QueueVec3CmdImpl(&g_QueuedCmdVtbl_14041E440, x, y, z);
}

// @decomp va=0x1402adc10 symbol=TaskQueue_Enqueue_1402ADC10 status=cleaned name=sub_1402adc10 subsys=engine_core
extern "C" DECOMP_NOINLINE void TaskQueue_Enqueue_1402ADC10(void* self)
{
    QueuedBuf_MF* buf = g_TaskAlloc_14C1DF318(&g_TaskQueue_1402A0370, 0x10, 7);
    void** slot = reinterpret_cast<void**>(buf->m_pData + buf->m_nOffset);
    slot[0] = &g_TaskVtbl_1402ADAA0;
    slot[1] = self;
    g_TaskSubmit_14C1DF348(0x10);
}

// @decomp va=0x1402af640 symbol=TaskQueue_Enqueue_1402AF640 status=cleaned name=sub_1402af640 subsys=engine_core
extern "C" DECOMP_NOINLINE void TaskQueue_Enqueue_1402AF640(void* self)
{
    QueuedBuf_MF* buf = g_TaskAlloc_14C1DF318(&g_TaskQueue_1402A0370, 0x10, 7);
    void** slot = reinterpret_cast<void**>(buf->m_pData + buf->m_nOffset);
    slot[0] = &g_TaskVtbl_1402AF690;
    slot[1] = self;
    g_TaskSubmit_14C1DF328(0x10);
}

// @decomp va=0x1402af690 symbol=TaskQueue_Enqueue_1402AF690 status=cleaned name=sub_1402af690 subsys=engine_core
extern "C" DECOMP_NOINLINE void TaskQueue_Enqueue_1402AF690(void* self)
{
    QueuedBuf_MF* buf = g_TaskAlloc_14C1DF318(&g_TaskQueue_1402A0370, 0x10, 7);
    void** slot = reinterpret_cast<void**>(buf->m_pData + buf->m_nOffset);
    slot[0] = &g_TaskVtbl_1402AF6E0;
    slot[1] = self;
    g_TaskSubmit_14C1DF348(0x10);
}
