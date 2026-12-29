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
extern "C" Object* Client_14D415040;

struct Entry
{
    bool valid;
    byte rest[0xd7];
};
struct Board
{
    byte pad[0x318];
    int height, width, gap;
    byte data[0x350 - 0x324];
    s64 hover;
    byte extra[8];
    bool active;
    byte reserved[11];
    char name[0x60];
    byte slot;
    byte more[0x25];
    bool local;
    byte unknown[13];
    u64 user;
    byte unused[8];
    byte mode;
    char profile[0x17];
    int offset;
    byte space[12];
    Entry down, up, right, left;
    int scroll, step;
    bool overflow;

    FORCEINLINE int RowSize() { return gap + height; }
};
extern "C" void BaseKey_1404C72B0(Board*, int);
extern "C" int Height_1404C8D40(Board*);
extern "C" void Focus_1409362A0(Board*, Entry*);
extern "C" void Notify_14078E990(byte, u64);

static DECOMP_NOINLINE int Normalize_1402298B0(int code)
{
    if (code >= 0x73 && code <= 0xF2)
        return ((code - 0x73) % 32) + 0x73;
    if (code >= 0xF3 && code <= 0x102)
        return ((code - 0xF3) % 4) + 0xF3;
    if (code >= 0x103 && code <= 0x132)
        return ((code - 0x103) % 12) + 0x103;
    return code;
}
}

// @decomp va=0x1409365b0 symbol=BoardKey_1409365B0 status=cleaned name=BoardKey subsys=client_entities
extern "C" DECOMP_NOINLINE void BoardKey_1409365B0(Board* self, int key)
{
    if (!self->active)
        return BaseKey_1404C72B0(self, key);
    switch (Normalize_1402298B0(key))
    {
    case 88: case 243: case 262: case 268:
        if (self->up.valid)
        {
            int row = self->offset / self->RowSize();
            Focus_1409362A0(self, &self->up);
            if (self->scroll && self->active && row <= 1)
            {
                self->offset += self->RowSize();
                self->scroll -= self->step;
                if (self->scroll < 0)
                    self->scroll = 0;
            }
        }
        else
            BaseKey_1404C72B0(self, key);
        self->hover = -1;
        return;
    case 90: case 245: case 261: case 267:
        if (self->down.valid)
        {
            int size = self->RowSize();
            int rows = Height_1404C8D40(self) / size;
            bool scroll = self->overflow && self->active && self->offset / size + 2 >= rows;
            Focus_1409362A0(self, &self->down);
            if (scroll)
            {
                if (self->active)
                    self->offset -= self->RowSize();
                self->scroll += self->step;
            }
        }
        else
            BaseKey_1404C72B0(self, key);
        self->hover = -1;
        return;
    case 89: case 246: case 260: case 266:
        if (self->left.valid)
            Focus_1409362A0(self, &self->left);
        else
            BaseKey_1404C72B0(self, key);
        self->hover = -1;
        return;
    case 91: case 244: case 259: case 265:
        if (self->right.valid)
            Focus_1409362A0(self, &self->right);
        else
            BaseKey_1404C72B0(self, key);
        self->hover = -1;
        return;
    case 115:
        Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Accept");
        Call<0x5e8, void>(Client_14D415040, self->user);
        Notify_14078E990(self->slot, self->user);
        break;
    case 117:
        Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Accept");
        if (self->local)
            Call<0xc00, void>(Client_14D415040);
        else
            Call<0xc20, void>(Client_14D415040, self->user);
        break;
    case 120:
        if (!self->local && self->profile[0])
        {
            Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Accept");
            Call<0xc08, void>(Client_14D415040, self->user, self->name, self->profile, nullptr, self->mode);
        }
        else
            Call<0x338, void>(Surface_14D40B3B0, "UI_Menu_Deny");
        break;
    default:
        return BaseKey_1404C72B0(self, key);
    }
    self->hover = -1;
}
