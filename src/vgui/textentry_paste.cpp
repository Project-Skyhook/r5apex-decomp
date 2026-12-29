// @decomp-flags /Od /fp:precise
// vgui::TextEntry clipboard paste handler
#include "tier0/platform.h"


namespace
{
struct Message;
struct Panel;
struct Buffer { u8 storage[32]; };
struct Entry;
struct Methods
{
    Panel* (*panel)(Entry*);
    void* gap0[14];
    void (*slot15)(Entry*, int);
    void* gap1;
    void (*slot17)(Entry*, int);
    void* gap2[29];
    void* (*next)(Entry*);
    void* gap3[208];
    void (*insert)(Entry*, wchar_t, wchar_t);
    void* gap4[21];
    void (*saveUndo)(Entry*);
    void* gap5[7];
    bool (*editable)(Entry*);
};
struct Entry
{
    Methods* methods;
    u8 panel[0x420];
    Buffer text;
    u8 gap[0x4d];
    bool hidden;
    u8 gap2[30];
    int maxChars;
    u8 gap3[24];
    bool changed;
    u8 gap4[0x5d];
    bool chain;
};
template<int N> struct Slots : Slots<N - 1>
{
    virtual void reserved(Slots<N>*) = 0;
};
template<> struct Slots<0> {};
struct Clipboard : Slots<7>
{
    virtual size_t count() = 0;
    virtual void set(const wchar_t*, size_t) = 0;
    virtual void gap() = 0;
    virtual int get(int, wchar_t*, size_t) = 0;
};
template<> struct Slots<63> : Slots<62>
{
    virtual void post(Panel*, Message*, Panel*) = 0;
};
struct Panels : Slots<74>
{
    virtual Panel* resolve(void*) = 0;
};
}

extern "C" Clipboard* Clipboard_1401FD8F0();
extern "C" Panels* Panels_14027EC40();
extern "C" void Initialize_1403A6A70(Buffer*, int, int);
extern "C" void Destroy_1401E93D0(Buffer*);
extern "C" int Length_1401E9530(Buffer*);
extern "C" wchar_t& At_1403A6AE0(Buffer*, int);
extern "C" wchar_t* Data_1404E1990(Buffer*);
extern "C" void Resize_1403A6AF0(Buffer*, int);
extern "C" void* Allocate_140477E70(size_t);
extern "C" Message* Construct_140472D40(void*, const char*);
extern "C" const char DoPaste_14138E1E8[];
extern "C" bool InRange_140269B70(int, int, int);
extern "C" void Notify_1404FB710(Entry*);

// @decomp va=0x1404fa4e0 symbol=TextEntry_PasteClipboard status=cleaned name=shared_vfunc_4fa4e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_PasteClipboard(Entry* self)
{
    if (self->hidden)
        return;
    if (!self->methods->editable(self))
        return;
    Buffer text;
    Initialize_1403A6A70(&text, 0, 0);
    int length = Clipboard_1401FD8F0()->count();
    if (!self->chain)
        length = self->maxChars > 0 ? self->maxChars + 1 : Clipboard_1401FD8F0()->count();
    Resize_1403A6AF0(&text, length);
    int copied = Clipboard_1401FD8F0()->get(0, Data_1404E1990(&text), length * sizeof(wchar_t));
    if (copied < 1)
    {
        Destroy_1401E93D0(&text);
        return;
    }
    self->methods->saveUndo(self);
    bool forwarded = false;
    for (int i = 0; i < copied && At_1403A6AE0(&text, i); ++i)
    {
        if (self->chain && Length_1401E9530(&self->text) == self->maxChars)
        {
            self->methods->slot17(self, 0);
            const wchar_t* remainder = &At_1403A6AE0(&text, i);
            Clipboard_1401FD8F0()->set(remainder, copied - i - 1);
            if (self->methods->next(self) &&
                Panels_14027EC40()->resolve(self->methods->next(self)) != self->methods->panel(self))
            {
                forwarded = true;
                void* memory = Allocate_140477E70(0x50);
                Message* message;
                if (memory)
                    message = Construct_140472D40(memory, DoPaste_14138E1E8);
                else
                    message = nullptr;
                Panels_14027EC40()->post(Panels_14027EC40()->resolve(self->methods->next(self)),
                                         message, self->methods->panel(self));
            }
            break;
        }
        alignas(8) wchar_t ch = At_1403A6AE0(&text, i);
        int code = ch;
        if (InRange_140269B70(code, 0xd800, 0xdfff))
        {
            self->methods->insert(self, At_1403A6AE0(&text, i), At_1403A6AE0(&text, i + 1));
            ++i;
        }
        else
            self->methods->insert(self, At_1403A6AE0(&text, i), 0);
    }
    if (self->chain)
        Clipboard_1401FD8F0()->set(Data_1404E1990(&text), length);
    self->changed = true;
    Notify_1404FB710(self);
    if (!forwarded)
        self->methods->slot15(self, 0);
    Destroy_1401E93D0(&text);
}
