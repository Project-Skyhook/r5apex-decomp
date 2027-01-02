#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity forwarding methods: state reset, breakable surface, and particle helpers.
// ---------------------------------------------------------------------------

extern "C" bool Sub_1405F9600(void* self, void* data); // 0x1405f9600
extern "C" bool Sub_140617330(void* self, void* data, bool option); // 0x140617330
extern "C" bool Sub_1408AE4B0(void* self, void* entity, int mask); // 0x1408ae4b0
extern "C" bool Sub_1408EB610(void* data, void* table, const char* key); // 0x1408eb610
extern "C" bool Sub_1409C8040(void* self, void* other, int index, int count, int flags); // 0x1409c8040
extern "C" float Sub_1408EB730(void* data, void* table, const char* key); // 0x1408eb730
extern "C" int Sub_14061A420(void* self, int mode); // 0x14061a420
extern "C" int Sub_1408EB6A0(void* data, void* table, const char* key); // 0x1408eb6a0
extern "C" void Sub_1405D0510(void* self); // 0x1405d0510
extern "C" void Sub_1405F5FC0(void* self, int updateType, float, float); // 0x1405f5fc0
extern "C" void Sub_1406166B0(void* self, int bit); // 0x1406166b0
extern "C" void Sub_140616720(void* self, int bit); // 0x140616720
extern "C" void Sub_1406207F0(void* self); // 0x1406207f0
extern "C" void Sub_1406EFB20(); // 0x1406efb20
extern "C" void Sub_14072CAD0(void* self, float value); // 0x14072cad0
extern "C" void Sub_1407F1400(void* self, float* mins, float* maxs); // 0x1407f1400
extern "C" void Sub_1408A31B0(); // 0x1408a31b0
extern "C" void Sub_140912A40(); // 0x140912a40
extern "C" void Sub_14095B5C0(); // 0x14095b5c0
extern "C" void Sub_140A36140(); // 0x140a36140
extern "C" void* Sub_1408EB870(void* data, void* table, const char* key); // 0x1408eb870

// @decomp va=0x1405a9300 symbol=Method_Forward_1405A9300 status=cleaned name=Method_Forward_1405A9300 subsys=physics
extern "C" DECOMP_NOINLINE void Method_Forward_1405A9300(void* self)
{
    Sub_1406166B0(self, 0);
}

// @decomp va=0x1405a9310 symbol=Method_Forward_1405A9310 status=cleaned name=Method_Forward_1405A9310 subsys=physics
extern "C" DECOMP_NOINLINE void Method_Forward_1405A9310(void* self)
{
    Sub_140616720(self, 0);
}

// @decomp va=0x1405c18b0 symbol=CHLClient_Forward_1405C18B0 status=cleaned name=CHLClient::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Forward_1405C18B0(void*)
{
    Sub_1406EFB20();
}

// @decomp va=0x1405c2770 symbol=CHLClient_Forward_1405C2770 status=cleaned name=CHLClient::vfunc_121 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Forward_1405C2770(void*)
{
    Sub_140A36140();
}

// @decomp va=0x1405c27a0 symbol=CHLClient_Forward_1405C27A0 status=cleaned name=CHLClient::vfunc_123 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Forward_1405C27A0(void*)
{
    Sub_14095B5C0();
}

// @decomp va=0x1405cfdb0 symbol=CClientShadowMgr_Forward_1405CFDB0 status=cleaned name=CClientShadowMgr::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void CClientShadowMgr_Forward_1405CFDB0(void* self)
{
    Sub_1405D0510(self);
}

// @decomp va=0x1405f54b0 symbol=Method_Forward_1405F54B0 status=cleaned name=Method_Forward_1405F54B0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Method_Forward_1405F54B0(void* self, void* data, bool option)
{
    return Sub_140617330(self, data, option);
}

// @decomp va=0x1405f9360 symbol=Method_Forward_1405F9360 status=cleaned name=Method_Forward_1405F9360 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Method_Forward_1405F9360(void* self, void* data)
{
    return Sub_1405F9600(self, data);
}

// @decomp va=0x140622730 symbol=Method_ResetState_140622730 status=cleaned name=Method_ResetState subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_ResetState_140622730(byte* self)
{
    int& state = *reinterpret_cast<int*>(self + 0x3e0);
    if (state > 0)
        state = 0;
    Sub_1406207F0(self);
}

// @decomp va=0x140628530 symbol=C_BaseViewModel_Forward_140628530 status=cleaned name=C_BaseViewModel::vfunc_98 subsys=client_entities
extern "C" DECOMP_NOINLINE int C_BaseViewModel_Forward_140628530(void* self, int mode)
{
    return Sub_14061A420(self, mode);
}

// @decomp va=0x140639930 symbol=C_BreakableSurface_GetMode_140639930 status=cleaned name=C_BreakableSurface::vfunc_98 subsys=client_entities
extern "C" DECOMP_NOINLINE int C_BreakableSurface_GetMode_140639930(byte* self, int mode)
{
    if (self[0xa48])
        return 2;
    return Sub_14061A420(self, mode);
}

// @decomp va=0x140736b40 symbol=CLegacyParticleEffect_Forward_140736B40 status=cleaned name=CLegacyParticleEffect::vfunc_11 subsys=client_entities
extern "C" DECOMP_NOINLINE void CLegacyParticleEffect_Forward_140736B40(byte* self, float value)
{
    Sub_14072CAD0(self + 0x10, value);
}

// @decomp va=0x1407f13c0 symbol=C_CollisionProperty_Forward_1407F13C0 status=cleaned name=C_CollisionProperty::vfunc_25 subsys=animation
extern "C" DECOMP_NOINLINE void C_CollisionProperty_Forward_1407F13C0(void* self, float* mins, float* maxs)
{
    Sub_1407F1400(self, mins, maxs);
}

// @decomp va=0x140867e00 symbol=Method_ReadBool_140867E00 status=cleaned name=Method_ReadBool subsys=client_entities
extern "C" DECOMP_NOINLINE bool Method_ReadBool_140867E00(byte* self, const char* key)
{
    void** table = *reinterpret_cast<void***>(self + 0x2248);
    void* data = *reinterpret_cast<void**>(self + 0x2240);
    return Sub_1408EB610(data, *table, key);
}

// @decomp va=0x140867e20 symbol=Method_ReadInteger_140867E20 status=cleaned name=Method_ReadInteger subsys=client_entities
extern "C" DECOMP_NOINLINE int Method_ReadInteger_140867E20(byte* self, const char* key)
{
    void** table = *reinterpret_cast<void***>(self + 0x2248);
    void* data = *reinterpret_cast<void**>(self + 0x2240);
    return Sub_1408EB6A0(data, *table, key);
}

// @decomp va=0x140867e40 symbol=Method_ReadFloat_140867E40 status=cleaned name=Method_ReadFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float Method_ReadFloat_140867E40(byte* self, const char* key)
{
    void** table = *reinterpret_cast<void***>(self + 0x2248);
    void* data = *reinterpret_cast<void**>(self + 0x2240);
    return Sub_1408EB730(data, *table, key);
}

// @decomp va=0x140867e90 symbol=Method_ReadPointer_140867E90 status=cleaned name=Method_ReadPointer subsys=client_entities
extern "C" DECOMP_NOINLINE void* Method_ReadPointer_140867E90(byte* self, const char* key)
{
    void** table = *reinterpret_cast<void***>(self + 0x2248);
    void* data = *reinterpret_cast<void**>(self + 0x2240);
    return Sub_1408EB870(data, *table, key);
}

// @decomp va=0x140892550 symbol=C_ScriptMover_Forward_140892550 status=cleaned name=C_ScriptMover::vfunc_9 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ScriptMover_Forward_140892550(void* self, int updateType, float oldTime, float newTime)
{
    Sub_1405F5FC0(self, updateType, oldTime, newTime);
}

// @decomp va=0x1408a35d0 symbol=Method_Forward_1408A35D0 status=cleaned name=Method_Forward_1408A35D0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Forward_1408A35D0()
{
    Sub_1408A31B0();
}

// @decomp va=0x1408aea80 symbol=CTraceFilterEntityIgnoreOther_Client_ShouldHitEntity_1408AEA80 status=cleaned name=CTraceFilterEntityIgnoreOther_Client::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CTraceFilterEntityIgnoreOther_Client_ShouldHitEntity_1408AEA80(byte* self, void* entity, int mask)
{
    if (entity == *reinterpret_cast<void**>(self + 0xe8))
        return false;
    return Sub_1408AE4B0(self, entity, mask);
}

// @decomp va=0x1408cedb0 symbol=Method_Forward_1408CEDB0 status=cleaned name=Method_Forward_1408CEDB0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Method_Forward_1408CEDB0(void* self, void* other, int index, int count, int flags)
{
    return Sub_1409C8040(self, other, index, count, flags);
}

// @decomp va=0x1409122f0 symbol=Method_Forward_1409122F0 status=cleaned name=Method_Forward_1409122F0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Forward_1409122F0()
{
    Sub_140912A40();
}
