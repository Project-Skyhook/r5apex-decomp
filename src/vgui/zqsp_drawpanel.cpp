// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
struct Ref
{
    Object* self;
    FORCEINLINE Ref(Object* obj) : self(obj) {}
    FORCEINLINE void Release() { reinterpret_cast<void(*)(Object*)>(self->methods[1])(self); }
};
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Matrix
{
    float m[4][4];
};
struct Panel
{
    byte pad[0x40];
    Object* context;
};
struct Surface
{
    byte pad[0x18];
    int x, y;
    float scale;
    byte spare[4];
    int left, top, right, bottom;
    byte gap[0x124 - 0x38];
    int texture;
    byte rest[0x10140 - 0x128];
    byte flags;
};
extern "C" Object* Materials_14D40B320;
extern "C" bool Active_16721506F;
extern "C" bool Dirty_14D4108BE;
extern "C" void Prepare_140546650(Surface*, Panel*, int);
extern "C" void Multiply_1404329B0(const Matrix*, const Matrix*, Matrix*);
extern "C" void Flush_14053F1B0();
}

// @decomp va=0x14053e700 symbol=DrawPanel_14053E700 status=cleaned name=DrawPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawPanel_14053E700(Surface* self, Panel* panel, const Matrix* world,
                                                    int width, int height, float wide, float tall)
{
    Prepare_140546650(self, panel, 0);
    Ref render = Call<0x3f0, Object*>(Materials_14D40B320);
    Call<0x378, void>(render.self, true, false);
    self->flags |= 2;
    self->texture = -1;
    Active_16721506F = true;
    self->left = self->top = 0;
    self->right = width;
    self->bottom = height;

    {
        Matrix scale = {{
            {wide / width, 0, 0, 0},
            {0, -(tall / height), 0, 0},
            {0, 0, 1, 0},
            {0, 0, 0, 1}
        }};
        Matrix model;
        Multiply_1404329B0(world, &scale, &model);

        Ref context = Call<0x3f0, Object*>(Materials_14D40B320);
        Call<0x1b8, void>(context.self, 0, &model);
        Call<0x1a8, void>(context.self, 2);
        Call<0x1a8, void>(context.self, 1);
        self->x = self->y = 0;
        self->scale = 1.f;
        auto** methods = context.self->methods;
        Dirty_14D4108BE = true;
        reinterpret_cast<void(*)(Object*)>(methods[1])(context.self);
    }
    Call<0x28, void>(panel->context);
    Call<0x20, void>(panel->context, true, true, false);
    Flush_14053F1B0();
    Call<0x378, void>(render.self, false, true);
    self->flags &= ~2;
    render.Release();
}
