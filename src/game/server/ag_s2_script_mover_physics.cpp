// CScriptMover::InitPhysics: creates or disables physics object and attaches the mover physics wrapper.
#include "tier0/platform.h"

namespace ScriptMoverV173
{
struct GlobalVars
{
    byte pad00[0x10];
    float curtime; // +0x10
};

struct PhysObj
{
    void** vtbl;
};

struct ScriptMover
{
    void** vtbl;
    byte pad08[0x30];
    void* m_pfnThink;          // +0x38
    byte pad40[0x28];
    const char* m_pModelName;  // +0x68
    byte pad70[0x1340];
    byte m_physWrap[0x08];     // +0x13b0
    PhysObj* m_pPhysObj;       // +0x13b8
    byte pad13C0[0x20c];
    u8 m_bUsePhysics;          // +0x15cc
};

extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" u8 g_bNoPhysWarn_14D4EBF4D;
extern "C" bool BaseInitPhysics_140DF8D50(ScriptMover* self, bool enable);
extern "C" PhysObj* CreatePhysicsObj_140B5D850(ScriptMover* self, s32 solid, s32 flags, void* p1, void* p2, bool b);
extern "C" const char* GetEntityName_140B61E30(ScriptMover* self);
extern "C" void Warn_1408DDB70(const char* fmt, const char* name, const char* model);
extern "C" void SetNextThink_140B5CEC0(ScriptMover* self, float time, const char* ctx);
extern "C" PhysObj* InitPhysWrap_140F63990(void* wrap);
extern "C" void FallbackThink_140E0FF80();

using PrePhysFn = void (*)(ScriptMover*);
using AttachFn = void (*)(PhysObj*, PhysObj*, bool);
} // namespace ScriptMoverV173

// @decomp va=0x140c21cf0 symbol=CScriptMover_InitPhysics_140C21CF0 status=cleaned name=CScriptMover::vfunc_173 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CScriptMover_InitPhysics_140C21CF0(ScriptMoverV173::ScriptMover* self, bool enable)
{
    using namespace ScriptMoverV173;
    if (!enable)
        return BaseInitPhysics_140DF8D50(self, false);
    if (!self->m_bUsePhysics)
        return true;

    reinterpret_cast<PrePhysFn>(self->vtbl[0x570 / 8])(self);
    PhysObj* phys = CreatePhysicsObj_140B5D850(self, 2, 0x10, nullptr, nullptr, enable);
    if (!phys && !g_bNoPhysWarn_14D4EBF4D)
    {
        const char* model = self->m_pModelName;
        Warn_1408DDB70("Unable to initialize physics for %s with model %s.\n", GetEntityName_140B61E30(self), model);
        self->m_pfnThink = reinterpret_cast<void*>(&FallbackThink_140E0FF80);
        SetNextThink_140B5CEC0(self, g_pGlobals_14D4EC368->curtime, nullptr);
        return false;
    }
    PhysObj* wrap = InitPhysWrap_140F63990(self->m_physWrap);
    self->m_pPhysObj = wrap;
    reinterpret_cast<AttachFn>(wrap->vtbl[0x10 / 8])(wrap, phys, true);
    return true;
}
