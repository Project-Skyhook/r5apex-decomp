// STL map _Tree erase instantiations used by particle systems.
// @decomp-flags /fp:precise /Ob2

#include "tier0/platform.h"
#include <map>
#include <string.h>

// std::map _Tree erase instantiations (exact matches).


extern "C" void StrTidyW12B(void* pStr);
extern "C" int StrIcmpW12B(const char* a, const char* b);

struct alignas(8) SsoStrW12B
{
    union
    {
        char buf[16];
        char* ptr;
    };
    size_t size;
    size_t res;

    SsoStrW12B(const SsoStrW12B&);
    ~SsoStrW12B() { StrTidyW12B(this); }
    const char* c_str() const { return res < 16 ? buf : ptr; }
};

struct KeyIntStrW12B
{
    s32 id;
    SsoStrW12B name;
};

struct MapStrCmpW12B
{
    bool operator()(const SsoStrW12B& a, const SsoStrW12B& b) const
    {
        return strcmp(a.c_str(), b.c_str()) < 0;
    }
};

struct MapIntStrCmpW12B
{
    bool operator()(const KeyIntStrW12B& a, const KeyIntStrW12B& b) const
    {
        return a.id < b.id || (a.id == b.id && StrIcmpW12B(a.name.c_str(), b.name.c_str()) < 0);
    }
};

using Map96W12B  = std::map<SsoStrW12B, SsoStrW12B, MapStrCmpW12B>;
using Map104W12B = std::map<KeyIntStrW12B, SsoStrW12B, MapIntStrCmpW12B>;

// @decomp va=0x140b2a3c0 symbol=?_Erase@?$_Tree@V?$_Tmap_traits@USsoStrW12B@@U1@UMapStrCmpW12B@@V?$allocator@U?$pair@$$CBUSsoStrW12B@@U1@@std@@@std@@$0A@@std@@@std@@IEAAXPEAU?$_Tree_node@U?$pair@$$CBUSsoStrW12B@@U1@@std@@PEAX@2@@Z status=cleaned name=std::_Tree<Map96>::_Erase subsys=particles
// @decomp va=0x140b29bb0 symbol=?erase@?$_Tree@V?$_Tmap_traits@UKeyIntStrW12B@@USsoStrW12B@@UMapIntStrCmpW12B@@V?$allocator@U?$pair@$$CBUKeyIntStrW12B@@USsoStrW12B@@@std@@@std@@$0A@@std@@@std@@QEAA?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CBUKeyIntStrW12B@@USsoStrW12B@@@std@@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CBUKeyIntStrW12B@@USsoStrW12B@@@std@@@std@@@std@@@2@@Z status=cleaned name=std::_Tree<Map104>::erase subsys=particles

extern "C" void* KeepMapPtrsW12B()
{
    void (Map96W12B::*pClear96)() = &Map96W12B::clear;
    Map104W12B::iterator (Map104W12B::*pErase104)(Map104W12B::const_iterator) = &Map104W12B::erase;
    return reinterpret_cast<void*>(
        (uintptr_t)(*(void**)&pClear96) ^
        (uintptr_t)(*(void**)&pErase104));
}
