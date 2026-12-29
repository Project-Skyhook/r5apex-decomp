// Origin SDK: implements OriginInsertHint, OriginInsertCallbackHint.
// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0
// @decomp-flags /EHsc /GS /sdl
#include "tier0/platform.h"
#include <map>

namespace OriginIndex
{
    extern void Free_1410E8670(void*);
    extern void* Allocate_1410E8660(size_t);
    template<class T> struct Alloc
    {
        using value_type = T;
        Alloc() = default;
        template<class U> Alloc(const Alloc<U>&) {}
        T* allocate(size_t n) { return static_cast<T*>(Allocate_1410E8660(n * sizeof(T))); }
        void deallocate(T* p, size_t) noexcept { Free_1410E8670(p); }
        size_t max_size() const { return 0xffffffffu; }
    };
    using Map = std::map<s64, void*, std::less<s64>, Alloc<std::pair<const s64, void*>>>;
    // @decomp va=0x1410a49a0 symbol=??$_Insert_hint@AEAU?$pair@$$CB_JPEAX@std@@PEAU?$_Tree_node@U?$pair@$$CB_JPEAX@std@@PEAX@2@@?$_Tree@V?$_Tmap_traits@_JPEAXU?$less@_J@std@@U?$Alloc@U?$pair@$$CB_JPEAX@std@@@OriginIndex@@$0A@@std@@@std@@IEAA?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_JPEAX@std@@@std@@@std@@@1@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_JPEAX@std@@@std@@@std@@@1@AEAU?$pair@$$CB_JPEAX@1@PEAU?$_Tree_node@U?$pair@$$CB_JPEAX@std@@PEAX@1@@Z status=cleaned name=OriginInsertHint subsys=squirrel_vm
    extern "C" void OriginInsertHint(Map* map, Map::const_iterator pos, s64 key, void* item)
    {
        map->emplace_hint(pos, key, item);
    }

    struct Callback;
    using CallbackMap = std::map<u64, Callback*, std::less<u64>, Alloc<std::pair<const u64, Callback*>>>;
    // @decomp va=0x1410a4bf0 symbol=??$_Insert_hint@AEAU?$pair@$$CB_KPEAUCallback@OriginIndex@@@std@@PEAU?$_Tree_node@U?$pair@$$CB_KPEAUCallback@OriginIndex@@@std@@PEAX@2@@?$_Tree@V?$_Tmap_traits@_KPEAUCallback@OriginIndex@@U?$less@_K@std@@U?$Alloc@U?$pair@$$CB_KPEAUCallback@OriginIndex@@@std@@@2@$0A@@std@@@std@@IEAA?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_KPEAUCallback@OriginIndex@@@std@@@std@@@std@@@1@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_KPEAUCallback@OriginIndex@@@std@@@std@@@std@@@1@AEAU?$pair@$$CB_KPEAUCallback@OriginIndex@@@1@PEAU?$_Tree_node@U?$pair@$$CB_KPEAUCallback@OriginIndex@@@std@@PEAX@1@@Z status=cleaned name=OriginInsertCallbackHint subsys=squirrel_vm
    extern "C" void OriginInsertCallbackHint(CallbackMap* map, CallbackMap::const_iterator pos, u64 key, Callback* item)
    {
        map->emplace_hint(pos, key, item);
    }
}
