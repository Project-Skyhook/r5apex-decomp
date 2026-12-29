#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Surface_14D40B3B0;
extern "C" int Normalize_1402298B0(int);
extern "C" int Navigation_14D410874;
struct Panel
{
    void** methods;
    byte pad[0x16 - 8];
    bool forward;
    byte gap[0x108 - 0x17];
    byte flags;
};
extern "C" Object* Input_14D40B3B8;
extern "C" Object* System_14D40B350;
extern "C" Object Pool_141F105C0;
extern "C" void* Context_14D4108C0;
extern "C" bool Pending_14D410873;
extern "C" bool Released_14D410872;
extern "C" void* NewMessage_140472FB0(void*, const char*, const char*, int);
extern "C" void Forward_1404C4FB0(Panel*, void*);

template<int Method>
static FORCEINLINE bool MoveFocus(Panel* self, int key)
{
    if ((key < 115 || key > 308) && !Context_14D4108C0)
    {
        Context_14D4108C0 = Call<0x40, void*>(System_14D40B350);
        Call<0x58, void>(System_14D40B350, Context_14D4108C0, nullptr);
        Call<0x228, void>(Surface_14D40B3B0, true);
    }
    Pending_14D410873 = true;
    if (!Navigation_14D410874 && Call<Method, Panel*>(self))
    {
        Navigation_14D410874 = 1;
        Call<0x338, void>(Surface_14D40B3B0, "Menu.Focus");
        return true;
    }
    return false;
}

}

// @decomp va=0x1404c72b0 symbol=PanelKey_1404C72B0 status=cleaned name=Panel::OnKeyCodePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PanelKey_1404C72B0(Panel* self, int key)
{
    bool ctrl = Call<0x90, bool>(Input_14D40B3B8, 83) || Call<0x90, bool>(Input_14D40B3B8, 84);
    if ((self->flags & 8) && !ctrl)
    {
        switch (Normalize_1402298B0(key))
        {
        case 88: case 243:
            if (MoveFocus<0x5b8>(self, key))
                goto forward;
            break;
        case 90: case 245:
            if (MoveFocus<0x5c0>(self, key))
                goto forward;
            break;
        case 89: case 246:
            if (MoveFocus<0x5c8>(self, key))
                goto forward;
            break;
        case 91: case 244:
            if (MoveFocus<0x5d0>(self, key))
                goto forward;
            break;
        case 259: case 260: case 261: case 262:
            if (Pending_14D410873)
            {
                if (Call<0x230, bool>(self) && Call<0x610, bool>(self) && !Call<0x920, bool>(self))
                    Call<0x900, void>(self);
                Released_14D410872 = true;
                Pending_14D410873 = false;
            }
            break;
        }
        if (!self->forward)
            return;
    }
forward:
    void* memory = Call<8, void*>(&Pool_141F105C0, 80);
    auto* message = memory ? NewMessage_140472FB0(memory, "KeyCodePressed", "code", key) : nullptr;
    Forward_1404C4FB0(self, message);
}
