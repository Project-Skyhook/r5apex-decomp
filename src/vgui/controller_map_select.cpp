// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct RBNode20
{
    u16 left, right, parent, tag;
    s32 key;
    u16 sym;
    u16 pad_0E;
    u32 val;
};
struct RBTree16_20
{
    bool (*lessFunc)(const void*, const void*);
    RBNode20* mem;
    u8  pad_10[0x10];
    u16 root;
};
struct ITextCtrl
{
    void** vtable;
    s64 SetText(const char* s)
    {
        typedef s64 (*Fn)(ITextCtrl*, const char*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x328))(this, s);
    }
    void SetKey(s32 k)
    {
        typedef void (*Fn)(ITextCtrl*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x408))(this, k);
    }
};
struct ControllerMapObj
{
    void**      vtable;
    u8          pad_08[0x278];
    RBTree16_20 tree;
    ITextCtrl* GetCtrl()
    {
        typedef ITextCtrl* (*Fn)(ControllerMapObj*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x170))(this);
    }
    s64 SetEnabled(bool b)
    {
        typedef s64 (*Fn)(ControllerMapObj*, bool);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x478))(this, b);
    }
};

extern "C" void* g_pSymTable_14d40e7d0;
extern "C" u16* Links20_14049d570(RBTree16_20* tree, u16 index);
extern "C" void SymInit_14047fdc0();
extern "C" const char* GetNetSymName_14033d690(void* table, u16* symbol);

static FORCEINLINE u16 FindCtrlKey(RBTree16_20* tree, s32 key)
{
    struct Key20
    {
        s32 key;
        s32 val;
        u16 sym;
    };
    Key20 search;
    search.val = -1;
    search.sym = 0xFFFF;
    search.key = key;
    u16 cur = tree->root;
    while (cur != 0xFFFF)
    {
        if (tree->lessFunc(&search, &tree->mem[cur].key))
            cur = Links20_14049d570(tree, cur)[0];
        else if (tree->lessFunc(&tree->mem[cur].key, &search))
            cur = Links20_14049d570(tree, cur)[1];
        else
            break;
    }
    return cur;
}

static FORCEINLINE const char* LookupSymName(u16 sym)
{
    SymInit_14047fdc0();
    return GetNetSymName_14033d690(g_pSymTable_14d40e7d0, &sym);
}

}

// @decomp va=0x14049cb50 symbol=CControllerMap_vfunc_129 status=cleaned name=CControllerMap::SelectByKey subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s64 CControllerMap_vfunc_129(ControllerMapObj* self, s32 key)
{
    u16 cur = FindCtrlKey(&self->tree, key);
    if (cur != 0xFFFF)
    {
        ITextCtrl* ctrl = self->GetCtrl();
        u64 nameBits;
        _addcarry_u64(0, reinterpret_cast<u64>(LookupSymName(self->tree.mem[cur].sym)), 0, &nameBits);
        const char* name = reinterpret_cast<const char*>(nameBits);
        return ctrl->SetText(name);
    }
    else
    {
        self->SetEnabled(false);
        self->GetCtrl()->SetKey(key);
        return self->SetEnabled(true);
    }
}
