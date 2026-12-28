// Wave 9 - Side A particles: MSVC 14.13 std::map _Tree exact matches.
// @decomp-flags /fp:precise /Ob2

#include "tier0/platform.h"
#include <map>

extern "C" void UtlStrDtorW9(void* pStr);

struct alignas(8) UtlStrW9
{
    u8 data[0x20];
    UtlStrW9(const UtlStrW9&);
    ~UtlStrW9() { UtlStrDtorW9(this); }
    bool operator<(const UtlStrW9& o) const { return data[0] < o.data[0]; }
};

struct Val104W9
{
    UtlStrW9 a;
    UtlStrW9 b;
};

struct Val120W9
{
    UtlStrW9 a;
    u8 pad[0x30];
};

struct CmpU64W9 { bool operator()(u64 a, u64 b) const { return a < b; } };
struct CmpStrW9 { bool operator()(const UtlStrW9& a, const UtlStrW9& b) const { return a < b; } };

using Map48W9  = std::map<u64, u64, CmpU64W9>;
using Map96W9  = std::map<UtlStrW9, UtlStrW9, CmpStrW9>;
using Map104W9 = std::map<u64, Val104W9, CmpU64W9>;
using Map120W9 = std::map<u64, Val120W9, CmpU64W9>;

// @decomp va=0x140b29d20 symbol=?_Extract@?$_Tree@V?$_Tmap_traits@_K_KUCmpU64W9@@V?$allocator@U?$pair@$$CB_K_K@std@@@std@@$0A@@std@@@std@@QEAAPEAU?$_Tree_node@U?$pair@$$CB_K_K@std@@PEAX@2@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_K_K@std@@@std@@@std@@@2@@Z status=cleaned name=std::_Tree::_Extract subsys=particles
// @decomp va=0x140b29880 symbol=?erase@?$_Tree@V?$_Tmap_traits@_KUVal120W9@@UCmpU64W9@@V?$allocator@U?$pair@$$CB_KUVal120W9@@@std@@@std@@$0A@@std@@@std@@QEAA?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_KUVal120W9@@@std@@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_KUVal120W9@@@std@@@std@@@std@@@2@@Z status=cleaned name=std::_Tree<120>::erase subsys=particles
// @decomp va=0x140b29a10 symbol=?erase@?$_Tree@V?$_Tmap_traits@UUtlStrW9@@U1@UCmpStrW9@@V?$allocator@U?$pair@$$CBUUtlStrW9@@U1@@std@@@std@@$0A@@std@@@std@@QEAA?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CBUUtlStrW9@@U1@@std@@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CBUUtlStrW9@@U1@@std@@@std@@@std@@@2@@Z status=cleaned name=std::_Tree<96>::erase subsys=particles

// Use a member function pointer to emit standalone std::_Tree::erase(const_iterator) symbols.
extern "C" void* KeepErasePtrsW9()
{
    Map96W9::iterator (Map96W9::*p96)(Map96W9::const_iterator) = &Map96W9::erase;
    Map104W9::iterator (Map104W9::*p104)(Map104W9::const_iterator) = &Map104W9::erase;
    Map120W9::iterator (Map120W9::*p120)(Map120W9::const_iterator) = &Map120W9::erase;
    void (Map104W9::*pclear)() = &Map104W9::clear;
    Map48W9::iterator (Map48W9::*p48)(Map48W9::const_iterator) = &Map48W9::erase;
    return reinterpret_cast<void*>((uintptr_t)(*(void**)&p96) ^ (uintptr_t)(*(void**)&p104) ^ (uintptr_t)(*(void**)&p120) ^ (uintptr_t)(*(void**)&pclear) ^ (uintptr_t)(*(void**)&p48));
}
