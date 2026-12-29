// Exact-matched client entity leaf helpers (wave 6J).
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace AgW6jGoldLeaf
{
struct Engine67B
{
    virtual void v();
    void* FnC50(void* p)
    {
        return reinterpret_cast<void* (*)(Engine67B*, void*)>((*reinterpret_cast<void***>(this))[0xC50 / 8])(this, p);
    }
};

extern "C" Engine67B* g_Engine_14D415040;
} // namespace AgW6jGoldLeaf

using namespace AgW6jGoldLeaf;

// @decomp va=0x14067b850 symbol=Engine_Query2220_67B850 status=cleaned name=sub_14067b850 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Engine_Query2220_67B850(u8* self)
{
    return g_Engine_14D415040->FnC50(*reinterpret_cast<void**>(self + 0x2220));
}

// @decomp va=0x140912230 symbol=FloatIsPos_912230 status=cleaned name=sub_140912230 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 FloatIsPos_912230(float v)
{
    return _mm_movemask_ps(_mm_cmpgt_ss(_mm_set_ss(v), _mm_setzero_ps()));
}
