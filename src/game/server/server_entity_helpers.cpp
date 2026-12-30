// Server-side entity property helpers, functor destructors, player queries, and spawn zone ratings.

#include "tier0/platform.h"

struct SQObject_SEH
{
    u32 m_nType;                // +0x00
    u32 pad_04;
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        void* m_pPtr;
    };                          // +0x08
};

struct SQSharedState_SEH
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SEH
{
    u8 pad_00[0x58];
    SQObject_SEH* m_pStackBase;  // +0x58
    SQSharedState_SEH* m_pShared; // +0x60
};

struct CEntityTable_SEH
{
    u8 pad_00[0x3c040];
    void* m_pEnts[1];           // +0x3c040
};

struct CGlobalVars_SEH
{
    u8 pad_00[0x78];
    CEntityTable_SEH* m_pTable; // +0x78
};

struct CPlayerCheck_SEH
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v2a() = 0; virtual void v2b() = 0;
    virtual void v2c() = 0; virtual void v2d() = 0; virtual void v2e() = 0; virtual void v2f() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v3a() = 0; virtual void v3b() = 0;
    virtual void v3c() = 0; virtual void v3d() = 0; virtual void v3e() = 0; virtual void v3f() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v4a() = 0; virtual void v4b() = 0;
    virtual void v4c() = 0; virtual void v4d() = 0; virtual void v4e() = 0; virtual void v4f() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0;
    virtual void v58() = 0; virtual void v59() = 0; virtual void v5a() = 0; virtual void v5b() = 0;
    virtual void v5c() = 0;
    virtual u8 IsPlayer() = 0; // +0x2e8
};

struct CTeamRatingBucket_SEH
{
    f32 m_Values[12];           // 0x30 bytes
};

extern "C" void* g_FunctorVTable_14151D620[];
extern "C" void* g_FunctorVTable_14151AA28[];
extern "C" void* g_FunctorVTable_141510598[];
extern "C" void* g_FunctorVTable_14155AB00[];
extern "C" void* g_FunctorVTable_141541490[];
extern "C" void* g_FunctorVTable_141548E90[];
extern "C" void* g_FunctorVTable_141329A98[];
extern "C" CGlobalVars_SEH* g_pGlobals_SEH;
extern "C" u32 g_nMaxTeams_SEH;
extern "C" u8 sq_getentity_SEH(SQVM_SEH* vm, void** outEnt);
extern "C" void SQScript_ReportError_SEH(void* handler, SQVM_SEH* vm);
extern "C" void sq_pushbool_SEH(SQVM_SEH* vm, u32 val);
extern "C" void sq_pushstring_SEH(SQVM_SEH* vm, const char* s, s32 len);
extern "C" void sq_pushentity_SEH(SQVM_SEH* vm, void* ent);
extern "C" void ServerObj_DeleteSized_SEH(void* p, u64 sz);
extern "C" void ServerEnt_ScriptError_SEH(const char* fmt, ...);
extern "C" void ClearCollisionBits_140D07950(void* ent, s32 val);
extern "C" void AddCollisionBits_140D07730(void* ent, s32 val);
extern "C" void* GetWeaponBySlot_140B53310(void* ent, s32 slot);
extern "C" void* EntInv_FindBestWeapon_140B536C0(void* ent, s32 slot);
extern "C" s32 SpawnZone_LookupBucket_SEH(const char* name);
extern "C" void SpawnZone_UpdateRatings_SEH(void* self);

static FORCEINLINE s32 SQCheckError_SEH(SQVM_SEH* vm, s32 retCount)
{
    SQSharedState_SEH* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQScript_ReportError_SEH(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQGetInt_SEH(SQObject_SEH* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQGetFloat_SEH(SQObject_SEH* arg)
{
    return (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}


// @decomp va=0x140d2a330 symbol=CFunctor_ScalarDtor_0x140d2a330 status=cleaned name=CFunctor::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140d2a330(void** self, u32 flags)
{
    *self = g_FunctorVTable_14151D620;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x10);
    return self;
}

// @decomp va=0x140d36c80 symbol=CFunctor_ScalarDtor_0x140d36c80 status=cleaned name=shared_vfunc_d36c80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140d36c80(void** self, u32 flags)
{
    *self = g_FunctorVTable_14151AA28;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x10);
    return self;
}

// @decomp va=0x140d637e0 symbol=CFunctor_ScalarDtor_0x140d637e0 status=cleaned name=CTEGibEvent::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140d637e0(void** self, u32 flags)
{
    *self = g_FunctorVTable_141510598;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x28);
    return self;
}

// @decomp va=0x140d88b70 symbol=CFunctor_ScalarDtor_0x140d88b70 status=cleaned name=IServerNetworkable::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140d88b70(void** self, u32 flags)
{
    *self = g_FunctorVTable_14155AB00;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x20);
    return self;
}

// @decomp va=0x140d88d80 symbol=CFunctor_ScalarDtor_0x140d88d80 status=cleaned name=CPlayerState::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140d88d80(void** self, u32 flags)
{
    *self = g_FunctorVTable_141541490;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x90);
    return self;
}

// @decomp va=0x140d89570 symbol=CFunctor_ScalarDtor_0x140d89570 status=cleaned name=IPredictionSystem::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140d89570(void** self, u32 flags)
{
    *self = g_FunctorVTable_141548E90;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x28);
    return self;
}

// @decomp va=0x140d8f4c0 symbol=CFunctor_ScalarDtor_0x140d8f4c0 status=cleaned name=PushPhysicsEntityEnumerator::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140d8f4c0(void** self, u32 flags)
{
    *self = g_FunctorVTable_141329A98;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x20);
    return self;
}

// @decomp va=0x140dd9090 symbol=CFunctor_ScalarDtor_0x140dd9090 status=cleaned name=CPusherFinderEnum::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140dd9090(void** self, u32 flags)
{
    *self = g_FunctorVTable_141329A98;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x10);
    return self;
}

// @decomp va=0x140e1c000 symbol=CFunctor_ScalarDtor_0x140e1c000 status=cleaned name=CTEBaseBeam::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140e1c000(void** self, u32 flags)
{
    *self = g_FunctorVTable_141510598;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x58);
    return self;
}

// @decomp va=0x140e1c9c0 symbol=CFunctor_ScalarDtor_0x140e1c9c0 status=cleaned name=CTEBeamEntPoint::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140e1c9c0(void** self, u32 flags)
{
    *self = g_FunctorVTable_141510598;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x78);
    return self;
}

// @decomp va=0x140e1d180 symbol=CFunctor_ScalarDtor_0x140e1d180 status=cleaned name=shared_vfunc_e1d180 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140e1d180(void** self, u32 flags)
{
    *self = g_FunctorVTable_141510598;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x60);
    return self;
}

// @decomp va=0x140e1d4b0 symbol=CFunctor_ScalarDtor_0x140e1d4b0 status=cleaned name=CTEBeamRingPoint::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140e1d4b0(void** self, u32 flags)
{
    *self = g_FunctorVTable_141510598;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x70);
    return self;
}

// @decomp va=0x140e1e2c0 symbol=CFunctor_ScalarDtor_0x140e1e2c0 status=cleaned name=CTEBeamSpline::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140e1e2c0(void** self, u32 flags)
{
    *self = g_FunctorVTable_141510598;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0xe0);
    return self;
}

// @decomp va=0x140e1ee70 symbol=CFunctor_ScalarDtor_0x140e1ee70 status=cleaned name=CTEEffectDispatch::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140e1ee70(void** self, u32 flags)
{
    *self = g_FunctorVTable_141510598;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0xa0);
    return self;
}

// @decomp va=0x140e21130 symbol=CFunctor_ScalarDtor_0x140e21130 status=cleaned name=CTEPhysicsProp::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140e21130(void** self, u32 flags)
{
    *self = g_FunctorVTable_141510598;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x50);
    return self;
}

// @decomp va=0x140e216a0 symbol=CFunctor_ScalarDtor_0x140e216a0 status=cleaned name=CTESoundDispatch::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CFunctor_ScalarDtor_0x140e216a0(void** self, u32 flags)
{
    *self = g_FunctorVTable_141510598;
    if (flags & 1)
        ServerObj_DeleteSized_SEH(self, 0x38);
    return self;
}

// @decomp va=0x140c1f9a0 symbol=CServerEnt_GetGuardedFloat_0x140c1f9a0 status=cleaned name=CServerEnt_GetGuardedFloat_0x140c1f9a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerEnt_GetGuardedFloat_0x140c1f9a0(u8* self)
{
    if (!*(u8*)(self + 0x15cc))
        ServerEnt_ScriptError_SEH("This function is only valid with physics-movement scriptmovers.\n");
    return *(f32*)(self + 0x13d4);
}

// @decomp va=0x140c1fad0 symbol=CServerEnt_GetGuardedFloat_0x140c1fad0 status=cleaned name=CServerEnt_GetGuardedFloat_0x140c1fad0 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerEnt_GetGuardedFloat_0x140c1fad0(u8* self)
{
    if (!*(u8*)(self + 0x15cc))
        ServerEnt_ScriptError_SEH("This function is only valid with physics-movement scriptmovers.\n");
    return *(f32*)(self + 0x13d0);
}

// @decomp va=0x140c1fc10 symbol=CServerEnt_GetGuardedFloat_0x140c1fc10 status=cleaned name=CServerEnt_GetGuardedFloat_0x140c1fc10 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerEnt_GetGuardedFloat_0x140c1fc10(u8* self)
{
    if (!*(u8*)(self + 0x15cc))
        ServerEnt_ScriptError_SEH("This function is only valid with physics-movement scriptmovers.\n");
    return *(f32*)(self + 0x13f0);
}

// @decomp va=0x140c1fc70 symbol=CServerEnt_GetGuardedFloat_0x140c1fc70 status=cleaned name=CServerEnt_GetGuardedFloat_0x140c1fc70 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerEnt_GetGuardedFloat_0x140c1fc70(u8* self)
{
    if (!*(u8*)(self + 0x15cc))
        ServerEnt_ScriptError_SEH("This function is only valid with physics-movement scriptmovers.\n");
    return *(f32*)(self + 0x13f4);
}

// @decomp va=0x140c1fdb0 symbol=CServerEnt_GetGuardedFloat_0x140c1fdb0 status=cleaned name=CServerEnt_GetGuardedFloat_0x140c1fdb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerEnt_GetGuardedFloat_0x140c1fdb0(u8* self)
{
    if (!*(u8*)(self + 0x15cc))
        ServerEnt_ScriptError_SEH("This function is only valid with physics-movement scriptmovers.\n");
    return *(f32*)(self + 0x13e4);
}

// @decomp va=0x140c1fdf0 symbol=CServerEnt_GetGuardedFloat_0x140c1fdf0 status=cleaned name=CServerEnt_GetGuardedFloat_0x140c1fdf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerEnt_GetGuardedFloat_0x140c1fdf0(u8* self)
{
    if (!*(u8*)(self + 0x15cc))
        ServerEnt_ScriptError_SEH("This function is only valid with physics-movement scriptmovers.\n");
    return *(f32*)(self + 0x13e8);
}

// @decomp va=0x140c1fe50 symbol=CServerEnt_GetGuardedFloat_0x140c1fe50 status=cleaned name=CServerEnt_GetGuardedFloat_0x140c1fe50 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerEnt_GetGuardedFloat_0x140c1fe50(u8* self)
{
    if (!*(u8*)(self + 0x15cc))
        ServerEnt_ScriptError_SEH("This function is only valid with physics-movement scriptmovers.\n");
    return *(f32*)(self + 0x13ec);
}

// @decomp va=0x140c1ffb0 symbol=CServerEnt_GetGuardedFloat_0x140c1ffb0 status=cleaned name=CServerEnt_GetGuardedFloat_0x140c1ffb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerEnt_GetGuardedFloat_0x140c1ffb0(u8* self)
{
    if (!*(u8*)(self + 0x15cc))
        ServerEnt_ScriptError_SEH("This function is only valid with physics-movement scriptmovers.\n");
    return *(f32*)(self + 0x1408);
}

// @decomp va=0x140c20010 symbol=CServerEnt_GetGuardedFloat_0x140c20010 status=cleaned name=CServerEnt_GetGuardedFloat_0x140c20010 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerEnt_GetGuardedFloat_0x140c20010(u8* self)
{
    if (!*(u8*)(self + 0x15cc))
        ServerEnt_ScriptError_SEH("This function is only valid with physics-movement scriptmovers.\n");
    return *(f32*)(self + 0x140c);
}

// @decomp va=0x140c8d070 symbol=SQ_ServerEnt_SetFloatField_0x140c8d070 status=cleaned name=SQ_ServerEnt_SetFloatField_0x140c8d070 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_SetFloatField_0x140c8d070(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    *(f32*)(ent + 0x1258) = SQGetFloat_SEH(&vm->m_pStackBase[1]);
    return SQCheckError_SEH(vm, 0);
}

// @decomp va=0x140d1f6d0 symbol=SQ_ServerEnt_SetFloatField_0x140d1f6d0 status=cleaned name=SQ_ServerEnt_SetFloatField_0x140d1f6d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_SetFloatField_0x140d1f6d0(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    *(f32*)(ent + 0x171c) = SQGetFloat_SEH(&vm->m_pStackBase[1]);
    return SQCheckError_SEH(vm, 0);
}

// @decomp va=0x140d21bb0 symbol=SQ_ServerEnt_SetFloatField_0x140d21bb0 status=cleaned name=SQ_ServerEnt_SetFloatField_0x140d21bb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_SetFloatField_0x140d21bb0(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    *(f32*)(ent + 0xde0) = SQGetFloat_SEH(&vm->m_pStackBase[1]);
    return SQCheckError_SEH(vm, 0);
}

// @decomp va=0x140e75bd0 symbol=SQ_ServerEnt_SetInt2Fields_0x140e75bd0 status=cleaned name=SQ_ServerEnt_SetInt2Fields_0x140e75bd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_SetInt2Fields_0x140e75bd0(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    SQObject_SEH* base = vm->m_pStackBase;
    s32 b = SQGetInt_SEH(&base[2]);
    s32 a = SQGetInt_SEH(&base[1]);
    u8* p = ent;
    *(s32*)(p + 0x6db4) = a;
    *(s32*)(p + 0x6db8) = b;
    return SQCheckError_SEH(vm, 0);
}

// @decomp va=0x140e75c60 symbol=SQ_ServerEnt_SetInt2Fields_0x140e75c60 status=cleaned name=SQ_ServerEnt_SetInt2Fields_0x140e75c60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_SetInt2Fields_0x140e75c60(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    SQObject_SEH* base = vm->m_pStackBase;
    s32 b = SQGetInt_SEH(&base[2]);
    s32 a = SQGetInt_SEH(&base[1]);
    u8* p = ent;
    *(s32*)(p + 0x6dbc) = a;
    *(s32*)(p + 0x6dc0) = b;
    return SQCheckError_SEH(vm, 0);
}

// @decomp va=0x140e75e40 symbol=SQ_ServerEnt_SetInt2Fields_0x140e75e40 status=cleaned name=SQ_ServerEnt_SetInt2Fields_0x140e75e40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_SetInt2Fields_0x140e75e40(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    SQObject_SEH* base = vm->m_pStackBase;
    s32 b = SQGetInt_SEH(&base[2]);
    s32 a = SQGetInt_SEH(&base[1]);
    u8* p = ent;
    *(s32*)(p + 0x6d94) = a;
    *(s32*)(p + 0x6d98) = b;
    return SQCheckError_SEH(vm, 0);
}

// @decomp va=0x140d19910 symbol=SQ_ServerEnt_GetStrPtr_0x140d19910 status=cleaned name=SQ_ServerEnt_GetStrPtr_0x140d19910 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_GetStrPtr_0x140d19910(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    const char* s = *(const char**)(ent + 0x618);
    sq_pushstring_SEH(vm, s ? s : "", -1);
    return SQCheckError_SEH(vm, 1);
}

// @decomp va=0x140d1c970 symbol=SQ_ServerEnt_GetStrPtr_0x140d1c970 status=cleaned name=SQ_ServerEnt_GetStrPtr_0x140d1c970 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_GetStrPtr_0x140d1c970(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    const char* s = *(const char**)(ent + 0x238);
    sq_pushstring_SEH(vm, s ? s : "", -1);
    return SQCheckError_SEH(vm, 1);
}

// @decomp va=0x140d1ca00 symbol=SQ_ServerEnt_GetStrPtr_0x140d1ca00 status=cleaned name=SQ_ServerEnt_GetStrPtr_0x140d1ca00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_GetStrPtr_0x140d1ca00(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    const char* s = *(const char**)(ent + 0x5c8);
    sq_pushstring_SEH(vm, s ? s : "", -1);
    return SQCheckError_SEH(vm, 1);
}

// @decomp va=0x140d1ca90 symbol=SQ_ServerEnt_GetStrPtr_0x140d1ca90 status=cleaned name=SQ_ServerEnt_GetStrPtr_0x140d1ca90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_GetStrPtr_0x140d1ca90(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    const char* s = *(const char**)(ent + 0x78);
    sq_pushstring_SEH(vm, s ? s : "", -1);
    return SQCheckError_SEH(vm, 1);
}

// @decomp va=0x140e6cb90 symbol=SQ_ServerEnt_TestFlagMask_0x140e6cb90 status=cleaned name=SQ_ServerEnt_TestFlagMask_0x140e6cb90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_TestFlagMask_0x140e6cb90(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    u32 mask = (u32)SQGetInt_SEH(&vm->m_pStackBase[1]);
    sq_pushbool_SEH(vm, (*(u32*)(ent + 0x60e4) & mask) != 0);
    return SQCheckError_SEH(vm, 1);
}

// @decomp va=0x140e6cc10 symbol=SQ_ServerEnt_TestFlagMask_0x140e6cc10 status=cleaned name=SQ_ServerEnt_TestFlagMask_0x140e6cc10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_TestFlagMask_0x140e6cc10(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    u32 mask = (u32)SQGetInt_SEH(&vm->m_pStackBase[1]);
    sq_pushbool_SEH(vm, (*(u32*)(ent + 0x60e0) & mask) != 0);
    return SQCheckError_SEH(vm, 1);
}

// @decomp va=0x140e6cc90 symbol=SQ_ServerEnt_TestFlagMask_0x140e6cc90 status=cleaned name=SQ_ServerEnt_TestFlagMask_0x140e6cc90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_TestFlagMask_0x140e6cc90(SQVM_SEH* vm)
{
    u8* ent;
    if (!sq_getentity_SEH(vm, (void**)&ent))
        return -1;
    u32 mask = (u32)SQGetInt_SEH(&vm->m_pStackBase[1]);
    sq_pushbool_SEH(vm, (*(u32*)(ent + 0x60dc) & mask) != 0);
    return SQCheckError_SEH(vm, 1);
}

// @decomp va=0x140d17d50 symbol=SQ_ServerEnt_SetIntChecked_0x140d17d50 status=cleaned name=SQ_ServerEnt_SetIntChecked_0x140d17d50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_SetIntChecked_0x140d17d50(SQVM_SEH* vm)
{
    void* ent;
    if (!sq_getentity_SEH(vm, &ent))
        return -1;
    u32 val = (u32)SQGetInt_SEH(&vm->m_pStackBase[1]);
    if (val <= 0x200000u)
        ClearCollisionBits_140D07950(ent, (s32)val);
    else
        ServerEnt_ScriptError_SEH("SetUsableValue argument %d invalid\n");
    return SQCheckError_SEH(vm, 0);
}

// @decomp va=0x140d17dd0 symbol=SQ_ServerEnt_SetIntChecked_0x140d17dd0 status=cleaned name=SQ_ServerEnt_SetIntChecked_0x140d17dd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_SetIntChecked_0x140d17dd0(SQVM_SEH* vm)
{
    void* ent;
    if (!sq_getentity_SEH(vm, &ent))
        return -1;
    u32 val = (u32)SQGetInt_SEH(&vm->m_pStackBase[1]);
    if (val <= 0x200000u)
        AddCollisionBits_140D07730(ent, (s32)val);
    else
        ServerEnt_ScriptError_SEH("SetUsableValue argument %d invalid\n");
    return SQCheckError_SEH(vm, 0);
}

// @decomp va=0x140d20dd0 symbol=SQ_ServerEnt_GetSlotEnt_0x140d20dd0 status=cleaned name=SQ_ServerEnt_GetSlotEnt_0x140d20dd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_GetSlotEnt_0x140d20dd0(SQVM_SEH* vm)
{
    void* ent;
    if (!sq_getentity_SEH(vm, &ent))
        return -1;
    u32 slot = (u32)SQGetInt_SEH(&vm->m_pStackBase[1]);
    void* res;
    if (slot >= 3u)
    {
        ServerEnt_ScriptError_SEH("GetSelectedWeapon: invalid active slot specified %d.", slot);
        res = NULL;
    }
    else
    {
        res = GetWeaponBySlot_140B53310(ent, (s32)slot);
    }
    sq_pushentity_SEH(vm, res);
    return SQCheckError_SEH(vm, 1);
}

// @decomp va=0x140d20ee0 symbol=SQ_ServerEnt_GetSlotEnt_0x140d20ee0 status=cleaned name=SQ_ServerEnt_GetSlotEnt_0x140d20ee0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEnt_GetSlotEnt_0x140d20ee0(SQVM_SEH* vm)
{
    void* ent;
    if (!sq_getentity_SEH(vm, &ent))
        return -1;
    u32 slot = (u32)SQGetInt_SEH(&vm->m_pStackBase[1]);
    void* res;
    if (slot >= 3u)
    {
        ServerEnt_ScriptError_SEH("Invalid active slot specified %d", slot);
        res = NULL;
    }
    else
    {
        res = EntInv_FindBestWeapon_140B536C0(ent, (s32)slot);
    }
    sq_pushentity_SEH(vm, res);
    return SQCheckError_SEH(vm, 1);
}

// @decomp va=0x140d56cb0 symbol=CServerGameDLL_GetPlayerField_0x140d56cb0 status=cleaned name=CServerGameDLL::vfunc_31 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameDLL_GetPlayerField_0x140d56cb0(void* self, s16 edictIdx)
{
    (void)self;
    if (edictIdx != -1)
    {
        CPlayerCheck_SEH* pEnt = (CPlayerCheck_SEH*)g_pGlobals_SEH->m_pTable->m_pEnts[edictIdx];
        if (pEnt)
        {
            if (!pEnt->IsPlayer())
                return -2;
            return *(s32*)((u8*)pEnt + 0x6350);
        }
    }
    return -1;
}

// @decomp va=0x140d56d70 symbol=CServerGameDLL_GetPlayerField_0x140d56d70 status=cleaned name=CServerGameDLL::vfunc_33 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameDLL_GetPlayerField_0x140d56d70(void* self, s16 edictIdx)
{
    (void)self;
    if (edictIdx != -1)
    {
        CPlayerCheck_SEH* pEnt = (CPlayerCheck_SEH*)g_pGlobals_SEH->m_pTable->m_pEnts[edictIdx];
        if (pEnt)
        {
            if (!pEnt->IsPlayer())
                return -2;
            return *(s32*)((u8*)pEnt + 0x634c);
        }
    }
    return -1;
}

// @decomp va=0x140d56ee0 symbol=CServerGameDLL_GetPlayerField_0x140d56ee0 status=cleaned name=CServerGameDLL::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameDLL_GetPlayerField_0x140d56ee0(void* self, s16 edictIdx)
{
    (void)self;
    if (edictIdx != -1)
    {
        CPlayerCheck_SEH* pEnt = (CPlayerCheck_SEH*)g_pGlobals_SEH->m_pTable->m_pEnts[edictIdx];
        if (pEnt)
        {
            if (!pEnt->IsPlayer())
                return -2;
            return *(s32*)((u8*)pEnt + 0x6324);
        }
    }
    return -1;
}

// @decomp va=0x140d56f40 symbol=CServerGameDLL_GetPlayerField_0x140d56f40 status=cleaned name=CServerGameDLL::vfunc_36 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameDLL_GetPlayerField_0x140d56f40(void* self, s16 edictIdx)
{
    (void)self;
    if (edictIdx != -1)
    {
        CPlayerCheck_SEH* pEnt = (CPlayerCheck_SEH*)g_pGlobals_SEH->m_pTable->m_pEnts[edictIdx];
        if (pEnt)
        {
            if (!pEnt->IsPlayer())
                return -2;
            return *(s32*)((u8*)pEnt + 0x630c);
        }
    }
    return -1;
}

// @decomp va=0x140d56fa0 symbol=CServerGameDLL_GetPlayerField_0x140d56fa0 status=cleaned name=CServerGameDLL::vfunc_37 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameDLL_GetPlayerField_0x140d56fa0(void* self, s16 edictIdx)
{
    (void)self;
    if (edictIdx != -1)
    {
        CPlayerCheck_SEH* pEnt = (CPlayerCheck_SEH*)g_pGlobals_SEH->m_pTable->m_pEnts[edictIdx];
        if (pEnt)
        {
            if (!pEnt->IsPlayer())
                return -2;
            return *(s32*)((u8*)pEnt + 0x6310);
        }
    }
    return -1;
}
