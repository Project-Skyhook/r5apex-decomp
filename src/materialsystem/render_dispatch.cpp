// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

struct DrawCallMeshInfo;

struct RenderDispatchObject
{
    using Method = void (*)(RenderDispatchObject*);
    Method* methods;
    u8 reserved[0x68];
    u32 depth;
};

struct RenderMemberAccessor
{
    void* vtable;
    u8* object;
    u8 reserved[16];
    void (*method)(u8*);
    int adjustment;
};

struct RenderAlternateAccessor
{
    void* vtable;
    void* reserved;
    u8* object;
    void (*method)(u8*);
    int adjustment;
};

extern "C" void RenderImpl_1403DE820();
extern "C" void RenderImpl_1403DEC20(void* data);
extern "C" RenderDispatchObject* GetRenderInterface_1403E5CD0();
extern "C" void RenderImpl_1403E6090(void* data);
extern "C" void RenderImpl_1403E68D0();
extern "C" void RenderImpl_1403EA390(void* data, void* param);
extern "C" void RenderImpl_140402DB0(void* self);
extern "C" bool RenderImpl_140405E40(bool enabled);
extern "C" void RenderImpl_1404081F0(void* data);
extern "C" void RenderImpl_140408430(void* data);
extern "C" void RenderImpl_140408E20(u32 index);
extern "C" void RenderImpl_140408EA0(u32 index, void* param);
extern "C" u32 RenderImpl_140409230(u64 format);
extern "C" void RenderImpl_140409690(void* data);
extern "C" void RenderImpl_140409770();
extern "C" void RenderImpl_140409DE0();
extern "C" void RenderImpl_140409E50(u32 index);
extern "C" void RenderImpl_140409F10(u32 index);
extern "C" void RenderImpl_140409FC0(u32 index, void* param);
extern "C" void RenderImpl_14040A080(u32 index, void* param);
extern "C" void RenderImpl_14040B460(void* data);
extern "C" void RenderMesh_DrawIndexedMode1(DrawCallMeshInfo*, void*, void*, void*);
extern "C" void RenderImpl_140410BB0();
extern "C" void RenderImpl_14041B290(void* data);

// @decomp va=0x1403c00c0 symbol=RenderDispatch_1403C00C0 status=cleaned name=CMaterialSystem::vfunc_131 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403C00C0(void*, void* data)
{
    RenderImpl_1403E6090(data);
}

// @decomp va=0x1403c2d50 symbol=RenderDispatch_1403C2D50 status=cleaned name=CMaterialSystem::vfunc_93 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403C2D50(void*)
{
    RenderImpl_1403E68D0();
}

// @decomp va=0x1403c66b0 symbol=RenderDispatch_1403C66B0 status=cleaned name=CMaterialSystem::vfunc_174 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403C66B0(void*, void* data)
{
    RenderImpl_1404081F0(data);
}

// @decomp va=0x1403c66c0 symbol=RenderDispatch_1403C66C0 status=cleaned name=CMaterialSystem::vfunc_175 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403C66C0(void*, void* data)
{
    RenderImpl_140408430(data);
}

// @decomp va=0x1403c95c0 symbol=RenderDispatch_1403C95C0 status=cleaned name=CMaterialSystem::vfunc_55 subsys=rendering
extern "C" DECOMP_NOINLINE bool RenderDispatch_1403C95C0(void*, bool enabled)
{
    return RenderImpl_140405E40(enabled);
}

// @decomp va=0x1403cabb0 symbol=RenderDispatch_1403CABB0 status=cleaned name=CConCommandMemberAccessor::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403CABB0(RenderMemberAccessor* self)
{
    self->method(self->object + self->adjustment);
}

// @decomp va=0x1403cabc0 symbol=RenderDispatch_1403CABC0 status=cleaned name=CConCommandMemberAccessor::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403CABC0(RenderAlternateAccessor* self)
{
    self->method(self->object + self->adjustment);
}

// @decomp va=0x1403cef20 symbol=RenderDispatch_1403CEF20 status=cleaned name=CMatQueuedRenderContext::vfunc_153 subsys=rendering
extern "C" DECOMP_NOINLINE u32 RenderDispatch_1403CEF20(void*, u64 format)
{
    return RenderImpl_140409230(format);
}

// @decomp va=0x1403d0700 symbol=RenderDispatch_1403D0700 status=cleaned name=CMatRenderContext::vfunc_85 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D0700(void*, u32 index)
{
    RenderImpl_140408E20(index);
}

// @decomp va=0x1403d0710 symbol=RenderDispatch_1403D0710 status=cleaned name=CMatRenderContext::vfunc_86 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D0710(void*, u32 index, void* param)
{
    RenderImpl_140408EA0(index, param);
}

// @decomp va=0x1403d0c50 symbol=RenderDispatch_1403D0C50 status=cleaned name=CMatRenderContext::vfunc_103 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D0C50(void*, DrawCallMeshInfo* mesh, void* data, void* pass)
{
    RenderMesh_DrawIndexedMode1(mesh, data, data /* unused */, pass);
}

// @decomp va=0x1403d0cb0 symbol=RenderDispatch_1403D0CB0 status=cleaned name=CMatRenderContext::vfunc_52 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D0CB0(void*, u32 index)
{
    RenderImpl_140409E50(index);
}

// @decomp va=0x1403d0cc0 symbol=RenderDispatch_1403D0CC0 status=cleaned name=CMatRenderContext::vfunc_53 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D0CC0(void*, u32 index)
{
    RenderImpl_140409F10(index);
}

// @decomp va=0x1403d0cd0 symbol=RenderDispatch_1403D0CD0 status=cleaned name=CMatRenderContext::vfunc_55 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D0CD0(void*, u32 index, void* param)
{
    RenderImpl_140409FC0(index, param);
}

// @decomp va=0x1403d0ce0 symbol=RenderDispatch_1403D0CE0 status=cleaned name=CMatRenderContext::vfunc_54 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D0CE0(void*, u32 index, void* param)
{
    RenderImpl_14040A080(index, param);
}

// @decomp va=0x1403d0f00 symbol=RenderDispatch_1403D0F00 status=cleaned name=CMatRenderContext::vfunc_28 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D0F00(void*, void* data)
{
    RenderImpl_140409690(data);
}

// @decomp va=0x1403d0f10 symbol=RenderDispatch_1403D0F10 status=cleaned name=CMatRenderContext::vfunc_29 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D0F10(void*)
{
    RenderImpl_140409770();
}

// @decomp va=0x1403d1690 symbol=RenderDispatch_1403D1690 status=cleaned name=CMatRenderContext::vfunc_41 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D1690(void*)
{
    RenderImpl_140409DE0();
}

// @decomp va=0x1403d1a30 symbol=RenderDispatch_1403D1A30 status=cleaned name=CMatRenderContext::vfunc_66 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D1A30(void*, void* data)
{
    RenderImpl_14040B460(data);
}

// @decomp va=0x1403d1e10 symbol=RenderDispatch_1403D1E10 status=cleaned name=CMatRenderContext::vfunc_149 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D1E10(void*, void* data)
{
    RenderImpl_14041B290(data);
}

// @decomp va=0x1403d3830 symbol=RenderDispatch_1403D3830 status=cleaned name=CMatRenderContext::vfunc_13 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D3830(void*)
{
    RenderImpl_140410BB0();
}

// @decomp va=0x1403d4ac0 symbol=RenderDispatch_1403D4AC0 status=cleaned name=CMatRenderContext::vfunc_189 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D4AC0(void*, void* data)
{
    RenderImpl_1403DEC20(data);
}

// @decomp va=0x1403de960 symbol=RenderDispatch_1403DE960 status=cleaned name=sub_1403de960 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403DE960(void*)
{
    RenderImpl_1403DE820();
}

// @decomp va=0x1403ea680 symbol=RenderDispatch_1403EA680 status=cleaned name=sub_1403ea680 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403EA680(void*, void* data, void* param)
{
    RenderImpl_1403EA390(data, param);
}

// @decomp va=0x1403ee1f0 symbol=RenderDispatch_1403EE1F0 status=cleaned name=sub_1403ee1f0 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403EE1F0()
{
    auto* self = GetRenderInterface_1403E5CD0();
    self->methods[3](self);
}

// @decomp va=0x1403ee210 symbol=RenderDispatch_1403EE210 status=cleaned name=sub_1403ee210 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403EE210()
{
    auto* self = GetRenderInterface_1403E5CD0();
    self->methods[4](self);
}

// @decomp va=0x140402e10 symbol=RenderDispatch_140402E10 status=cleaned name=sub_140402e10 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_140402E10(void* self)
{
    RenderImpl_140402DB0(self);
}
