// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zqsl_pushpanel.cpp ---
namespace src_m0 {
namespace
{
struct Panel;
struct PanelManager
{
    struct Methods
    {
        void* pad[12];
        void (*Size)(PanelManager*, Panel*, int*, int*);
        void* pad2[6];
        void (*Position)(PanelManager*, Panel*, int*, int*);
        void* pad3[2];
        void (*Clip)(PanelManager*, Panel*, int*, int*, int*, int*);
        void* pad4;
        void (*Inset)(PanelManager*, Panel*, int*, int*, int*, int*);
    }* methods;
};
struct Rect { int left, top, right, bottom; };
struct Entry
{
    Panel* panel;
    int x, y;
    int left, right, top, bottom;
};
extern "C" PanelManager* g_Panels_14D40B358;
extern "C" Rect g_Clip_167F50700;
template<class T>
struct List
{
    T* memory;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual void* Reallocate(void* memory, size_t size) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE Allocator* GetMemory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

template<class T>
static FORCEINLINE void Grow(List<T>& list, s64 amount)
{
    if (list.growSize < 0)
        return;

    s64 requested = amount + list.capacity;
    s64 capacity = list.capacity;

    if (list.growSize)
    {
        capacity = requested - 1;
        u64 result;
        _addcarry_u64(0, list.growSize - capacity % list.growSize, capacity, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        if (capacity < requested)
        {
            do { capacity *= 2; } while (capacity < requested);
            _ReadWriteBarrier();
        }
    }
    if (capacity < requested)
    {
        if (!capacity && requested < 0)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }
    list.capacity = capacity;

    T*& storage = list.memory;
    if (storage)
    {
        list.memory = (T*)GetMemory()->Reallocate(storage, list.capacity * sizeof(T));
    }
    else
    {
        size_t size = capacity * sizeof(T);
        list.memory = (T*)GetMemory()->Allocate(size);
    }
}

struct Surface
{
    byte header[0x18];
    int x, y;
    byte gap[8];
    int originX, originY;
    byte pad[0xc0];
    List<Entry> stack;
};
}

// @decomp va=0x14053f250 symbol=PushPanel_14053F250 status=cleaned name=PushPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PushPanel_14053F250(Surface* self, Panel* panel, bool useInsets)
{
    struct Bounds { Rect pos, clip, inset; } bounds;
    Rect& pos = bounds.pos;
    Rect& clip = bounds.clip;
    Rect& inset = bounds.inset;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&inset), _mm_setzero_si128());
    if (useInsets)
        g_Panels_14D40B358->methods->Inset(g_Panels_14D40B358, panel, &inset.left, &inset.top, &inset.right, &inset.bottom);

    int wide, tall;
    g_Panels_14D40B358->methods->Position(g_Panels_14D40B358, panel, &pos.left, &pos.top);
    g_Panels_14D40B358->methods->Size(g_Panels_14D40B358, panel, &wide, &tall);
    pos.right = wide + pos.left;
    pos.bottom = tall + pos.top;
    g_Panels_14D40B358->methods->Clip(g_Panels_14D40B358, panel, &clip.left, &clip.top, &clip.right, &clip.bottom);

    List<Entry>& list = self->stack;
    int index = list.count;
    s64 amount = index + 1 - list.capacity;
    if (amount > 0)
        Grow(list, amount);
    ++list.count;
    Entry& current = list.memory[index];
    current.panel = panel;
    current.x = _mm_cvtsi128_si32(_mm_cvtsi32_si128(pos.left - self->originX)) + inset.left;
    current.y = _mm_cvtsi128_si32(_mm_cvtsi32_si128(pos.top - self->originY)) + inset.top;
    current.left = clip.left - self->originX;
    current.top = clip.top - self->originY;
    current.right = clip.right - self->originX;
    current.bottom = clip.bottom - self->originY;

    self->x = current.x;
    self->y = current.y;
    g_Clip_167F50700.left = current.left;
    g_Clip_167F50700.top = current.top;
    g_Clip_167F50700.right = current.right;
    g_Clip_167F50700.bottom = current.bottom;
}
} // namespace src_m0

// --- Merged from zqsp_bitmapload.cpp ---
namespace src_m1 {
namespace
{
struct Bitmap
{
    void* handle;
    void* color;
    void* mask;
    bool masked;
    byte reserved[7];
    void* palette;
    int width, height;
    byte* pixels;
};
struct Context
{
    void* window;
    void* destination;
    void* reserved;
    void* source;
};
struct View
{
    struct Methods
    {
        void* pad[2];
        Context* (*Get)(View*);
    }* methods;
    FORCEINLINE Context* Get() { return methods->Get(this); }
};
struct Surface
{
    byte pad[0x58];
    View* view;
    byte rest[0x170 - 0x60];
    Bitmap* bitmap;
};
struct BITMAPINFOHEADER_40
{
    u32 biSize;
    s32 biWidth;
    s32 biHeight;
    u16 biPlanes;
    u16 biBitCount;
    u32 biCompression;
    u32 biSizeImage;
    s32 biXPelsPerMeter;
    s32 biYPelsPerMeter;
    u32 biClrUsed;
    u32 biClrImportant;
};

extern "C"
{
    extern void* (*CreateDIBSection_141296208)(void* hDC, const void* pbmi, u32 usage, void** ppvBits, void* hSection, u32 offset);
    void Warning_140464C60(const char* fmt, ...);
}

static DECOMP_NOINLINE void* CreateDIB_140516380(s32 wide, s32 tall, void* hDC, void* unusedR9, void** outBits)
{
    BITMAPINFOHEADER_40 bmi = {};
    bmi.biSize = sizeof(BITMAPINFOHEADER_40);
    bmi.biWidth = wide;
    bmi.biHeight = -tall;
    bmi.biPlanes = 1;
    bmi.biBitCount = 32;
    bmi.biCompression = 0;

    void* hBmp = CreateDIBSection_141296208(hDC, &bmi, 0, outBits, nullptr, 0);
    if (!hBmp)
        Warning_140464C60("staticCreateBitmapHandle: can't create DIB");
    return hBmp;
}

struct FileSystem
{
    struct Methods
    {
        int (*Read)(FileSystem*, void*, int, void*);
        void* slot;
        void* (*Open)(FileSystem*, const char*, const char*, const char*, unsigned);
        void (*Close)(FileSystem*, void*);
        void* pad[3];
        u64 (*Size)(FileSystem*, void*);
    }* methods;
};
struct Files
{
    void* primary;
    FileSystem api;
};
struct DIB
{
    unsigned size;
    int width, height;
    byte rest[28];
    byte palette[256][4];

};
extern "C" Files* Files_14D40B390;
extern "C" int Format_1401B5A10(char*, size_t, const char*, ...);
extern "C" void* (*GlobalAlloc_141296350)(unsigned, size_t);
extern "C" void* (*GlobalLock_141296338)(void*);
extern "C" int (*GlobalUnlock_141296328)(void*);
extern "C" void* (*GlobalFree_141296348)(void*);
}

// @decomp va=0x140516400 symbol=LoadBitmap_140516400 status=cleaned name=Win32Surface::LoadBitmap subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool LoadBitmap_140516400(Surface* self, Bitmap* image, const char* name)
{
    char path[1024];
    Format_1401B5A10(path, sizeof(path), "%s.bmp", name);
    auto* fs = &Files_14D40B390->api;
    auto* file = fs->methods->Open(fs, path, "rb", nullptr, 0);
    if (!file)
        return false;

    bool loaded = false;
    fs = &Files_14D40B390->api;
    auto size = fs->methods->Size(fs, file);
    u16 header[7];
    fs = &Files_14D40B390->api;
    fs->methods->Read(fs, header, sizeof(header), file);
    if (header[0] == 0x4d42)
    {
        unsigned length = unsigned(size) - sizeof(header);
        unsigned bytes;
        _addcarry_u32(0, length, 0, &bytes);
        auto* block = GlobalAlloc_141296350(0x42, length);
        auto* dib = static_cast<DIB*>(GlobalLock_141296338(block));
        fs = &Files_14D40B390->api;
        fs->methods->Read(fs, dib, bytes, file);
        image->width = dib->width;
        image->height = dib->height;
        image->palette = nullptr;
        image->masked = false;
        auto* output = &image->pixels;
        auto* dc = self->view->Get()->destination;
        image->color = CreateDIB_140516380(image->width, image->height, dc, nullptr, reinterpret_cast<void**>(output));
        for (int y = 0; y < image->height; ++y)
        {
            for (int x = 0; x < image->width; ++x)
            {
                int height = *static_cast<volatile int*>(&image->height);
                int width = image->width;
                // Stored rows run bottom to top. Keep the byte offsets separate.
                int source = (height - y - 1) * width + x;
                int offset = (y * width + x) * 4;
                auto* base = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(dib))));
                u64 pos;
                _addcarry_u64(0, static_cast<s64>(source), 0, &pos);
                s64 index = pos;
                unsigned dest;
                _addcarry_u32(0, offset, 0, &dest);
                offset = int(dest);
                auto* pixel = *output + offset;
                pixel[0] = dib->palette[base[sizeof(DIB) + index]][2];
                pixel[1] = dib->palette[base[sizeof(DIB) + index]][1];
                pixel[2] = dib->palette[base[sizeof(DIB) + index]][0];
                pixel[3] = 255;
            }
        }
        loaded = true;
        GlobalUnlock_141296328(block);
        GlobalFree_141296348(block);
    }
    fs = &Files_14D40B390->api;
    fs->methods->Close(fs, file);
    return loaded;
}
} // namespace src_m1

// --- Merged from zqsp_popup.cpp ---
namespace src_m2 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Window
{
    void* hwnd;
    void* dc;
    void* display;
    void* backup;
    void* reserved;
    void* region;
    void* bitmap;
    void* shadow;
    byte gap[16];
    bool active, disabled;
    byte gap52[14];
    Object* panel;
    void* gap68;
    void* icon;
    byte tail[16];
};
struct Surface
{
    void** methods;
    byte pad[0x40];
    Object* root;
    byte gap[24];
    Object** windows;
    byte data[16];
    int count;
};
extern "C"
{
extern Object* Allocator_14D40B538;
Object* CreateAllocator_140462930();
extern Object Panels_1641E5740;
extern Object Target_1417389D8;
extern bool Sound_1427D7D48;
void Append_14029F440(Object***);
extern void* (*GetModuleHandle_1412968C8)(const char*);
extern void* (*CreateWindowEx_141296BD8)(u32, const char*, const char*, u32, int, int, int, int, void*, void*, void*, void*);
extern void* (*CreateRectRgn_141296190)(int, int, int, int);
extern void* (*CreateCompatibleDC_141296238)(void*);
extern int (*SetBkMode_141296258)(void*, int);
extern s64 (*SetWindowLongPtr_141296C10)(void*, int, s64);
extern u32 (*SetTextAlign_1412961D8)(void*, u32);
extern int (*RegisterDragDrop_141297328)(void*, Object*);
extern int (*PlaySound_141296DE8)(const char*, void*, u32);
}
static FORCEINLINE Object* GetAllocator()
{
    if (!Allocator_14D40B538)
        Allocator_14D40B538 = CreateAllocator_140462930();
    return Allocator_14D40B538;
}
}

// @decomp va=0x140517410 symbol=CreatePopup_140517410 status=cleaned name=Surface::CreatePopup subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CreatePopup_140517410(Surface* self, Object* panel, bool minimized, bool taskbar,
    bool disabled, bool mouse, bool keyboard)
{
    if (Call<0x30, bool>(panel) && Call<0x10, Window*>(panel))
        return;
    if (!Call<0x168, Object*>(panel) && panel != self->root)
        Call<0x138, void>(panel, self->root);
    int x, y, width, height;
    Call<0x60, void>(panel, &x, &y);
    Call<0x90, void>(panel, &width, &height);
    Call<0x38, void>(panel, true);
    Call<0x1a8, void>(panel, keyboard);
    Call<0x1b0, void>(panel, mouse);

    void* parent = nullptr;
    Object* owner = panel;
    while (owner && !Call<0x10, Window*>(owner))
        owner = Call<0x168, Object*>(owner);
    Object* top = owner;
    if (top && owner != self->root)
        parent = Call<0x10, Window*>(top)->hwnd;

    Window* window = Call<8, Window*>(GetAllocator(), sizeof(Window));
    Call<0x18, void>(panel, window);
    u32 style, extended = 0;
    if (!taskbar)
    {
        style = 0x82000000;
        extended = 0x80;
        if (!parent)
            parent = Call<0x10, Window*>(self->root)->hwnd;
    }
    else
        style = 0x820a0000;
    if (panel != self->root && Call<0x130, bool>(panel))
        style |= 0x10000000;
    if (disabled)
        style |= 0x08000000;
    void* module = GetModuleHandle_1412968C8(nullptr);
    if (minimized)
        style |= 0x20000000;
    window->hwnd = CreateWindowEx_141296BD8(extended, "Surface", "", style, x, y, width, height, parent, nullptr, module, nullptr);
    window->region = CreateRectRgn_141296190(0, 0, 64, 64);
    window->dc = CreateCompatibleDC_141296238(nullptr);
    window->display = nullptr;
    window->bitmap = nullptr;
    static_cast<volatile Window*>(window)->shadow = nullptr;
    window->active = false;
    window->panel = panel;
    window->disabled = disabled;
    window->icon = nullptr;
    window->backup = nullptr;
    SetBkMode_141296258(static_cast<volatile Window*>(window)->dc, 1);
    SetWindowLongPtr_141296C10(window->hwnd, -21, Call<0x90, s64>(&Panels_1641E5740, panel));
    SetTextAlign_1412961D8(window->dc, 1);
    if (!Call<0x130, bool>(panel) || panel == self->root)
        Call<0x1d0, void>(self, panel, false);
    Call<0x358, void>(self, panel);
    RegisterDragDrop_141297328(window->hwnd, &Target_1417389D8);
    int index = self->count;
    Append_14029F440(&self->windows);
    self->windows[index] = panel;
    if (Sound_1427D7D48)
    {
        PlaySound_141296DE8("", nullptr, 0x22013);
        Sound_1427D7D48 = false;
    }
    Call<0x5e8, void>(self, self->root);
}
} // namespace src_m2

// --- Merged from zqui_animation_queue.cpp ---
namespace src_m3 {
namespace {
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Symbol {
    u16 index;
    FORCEINLINE const char* String() const;
};
struct Entry {
    u16 links[4];
    u16 pool, offset;
};
extern "C" Entry* entries_141F0A408;
extern "C" char** buffers_141F0A440;
FORCEINLINE const char* Symbol::String() const
{
    if (index == 0xffff)
        return "";
    const auto& entry = entries_141F0A408[index];
    return buffers_141F0A440[entry.pool] + 18 + entry.offset;
}
struct Panel {
    struct Methods {
        void* slots[24];
        const char* (*Name)(Panel*);
    }* methods;
};
struct Event {
    int type;
    Symbol name, variable, value;
    float delay;
};
struct Command {
    int type;
    u16 event;
    Symbol name, variable, value;
    float time;
    s64 target;
};
struct Controller {
    struct Methods {
        void* slots[46];
        Panel* (*Parent)(Controller*);
    }* methods;
    byte unused[0x274];
    float time;
    byte pad[0x40];
    Command* data;
    s64 capacity;
    s64 grow;
    int count;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Command*& storage = data;
        if (storage)
            data = static_cast<Command*>(Memory()->Reallocate(storage, capacity * sizeof(Command)));
        else
        {
            size_t bytes = nNew * sizeof(Command);
            data = static_cast<Command*>(Memory()->Allocate(bytes));
        }
    }
};
extern "C" Panel* FindChild_1404C4D30(Panel*, const char*, bool);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void Run_140488060(Controller*, Panel*, u16, Symbol*);
extern "C" void AssignHandle_1404CDEF0(s64*, Panel*);
}

// @decomp va=0x140487da0 symbol=Animation_Queue_140487DA0 status=cleaned name=vgui::AnimationController::QueueCommand subsys=vgui_and_input
extern "C" void Animation_Queue_140487DA0(Controller* self, u16 event, Event* command, Panel* owner)
{
    if (!command->type)
    {
        if (!owner)
            return;
        auto panel = FindChild_1404C4D30(owner, command->name.String(), true);
        if (!panel)
        {
            panel = self->methods->Parent(self);
            if (Compare_140466D30(panel->methods->Name(panel), command->name.String()))
                return;
        }
        Run_140488060(self, panel, event, &command->name);
        return;
    }
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    self->data[index].target = -1;
    auto& entry = self->data[index];
    entry.event = event;
    entry.type = command->type;
    entry.name = command->name;
    entry.variable = command->variable;
    entry.value = command->value;
    entry.time = self->time + command->delay;
    AssignHandle_1404CDEF0(&entry.target, owner);
}
} // namespace src_m3

// --- Merged from zqui_build_changed.cpp ---
namespace src_m4 {
namespace
{
static FORCEINLINE int CompareAscii(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
extern "C" int Compare_140466D30(const char*, const char*);
struct Panel {
    struct Methods {
        void* slots[11];
        const char* (*Name)(Panel*);
        void* slots12[50];
        void (*Enable)(Panel*, bool);
        void* slots63[179];
        void (*Text)(Panel*, char*, int);
        void (*Activate)(Panel*);
        void* slots244[36];
        void (*Select)(Panel*, int);
        int (*Selected)(Panel*);
    }* methods;
    byte reserved[0x768];
    Panel* menu;
};
struct Dialog {
    struct Methods {
        void* slots[307];
        void (*Reset)(Dialog*, bool);
        void* slots308[4];
        void (*Apply)(Dialog*);
    }* methods;
    byte pad[0x3c0];
    void* group;
    Panel* current;
    byte pad2[8];
    Panel* name;
    byte pad3[0x18];
    Panel* button;
    byte pad4[0x20];
    bool apply;
    byte pad5[7];
    Panel* type;
    byte pad6[0x120];
    Panel* first;
    Panel* second;
};
struct KeyValues {
    byte reserved[0x18];
    Panel* panel;
    byte pad[8];
    byte type;
};
extern "C" void Rename_14048EFD0(Panel*, const char*);
extern "C" void Create_1404957D0(Dialog*, const char*, int, int);
extern "C" KeyValues* GetItem_140510790(Panel*, int);
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);

static FORCEINLINE void Activate(Panel* entry)
{
    int id = entry->menu->methods->Selected(entry->menu);
    if (auto item = GetItem_140510790(entry->menu, id))
    {
        auto key = Find_1404744E0(item, "ptr", false);
        if (key && key->type == 4 && key->panel)
            key->panel->methods->Activate(key->panel);
    }
}
}

// @decomp va=0x140495550 symbol=Build_TextChanged_140495550 status=cleaned name=vgui::BuildModeDialog::OnTextChanged subsys=vgui_and_input
extern "C" void Build_TextChanged_140495550(Dialog* self, Panel* sender)
{
    if (sender == self->name)
    {
        char name[512];
        self->name->methods->Text(self->name, name, sizeof(name));
        if (Compare_140466D30(name, self->current->methods->Name(self->current)))
        {
            self->methods->Reset(self, false);
            Rename_14048EFD0(self->current, name);
        }
        return;
    }
    if (sender == self->type)
    {
        char type[40];
        self->type->methods->Text(self->type, type, sizeof(type));
        if (CompareAscii(type, "None"))
        {
            Create_1404957D0(self, type, 0, 0);
            auto menu = self->type->menu;
            menu->methods->Select(menu, 0);
        }
    }
    if (sender == self->second)
        Activate(self->second);
    if (sender == self->first)
        Activate(self->first);
    if (self->group)
        self->button->methods->Enable(self->button, true);
    if (self->apply)
        self->methods->Apply(self);
}
} // namespace src_m4

// --- Merged from zqui_build_command.cpp ---
namespace src_m5 {
namespace
{
static FORCEINLINE int CompareAscii(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
extern "C" {
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return CompareAscii(left, right);
}
}
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void (*Enable)(Panel*, bool);
        void* slots2[3];
        bool (*Save)(Panel*);
        void* slots6[9];
        void (*Exit)(Panel*);
        void* slot16;
        bool (*Active)(Panel*);
        void* slots18[36];
        void (*Target)(Panel*, Panel*);
        void* slots55[7];
        void (*Enabled)(Panel*, bool);
        void* slots63[244];
        void (*Modal)(Panel*, bool);
        void* slots308[4];
        void (*Apply)(Panel*);
        void* slot313;
        void (*DeletePanel)(Panel*);
    }* methods;
    byte pad[0x3c8];
    Panel* group;
    byte pad2[0x20];
    Panel* save;
};
struct Surface {
    struct Methods {
        void* slots[58];
        void (*Restrict)(Surface*, void*, bool);
    }* methods;
};
extern "C" Surface* surface_14D40B3B0;
extern "C" void Revert_14048EDC0(Panel*);
extern "C" Panel* Init_1404BDD30(void*, const char*, const char*, Panel*);
extern "C" void Base_1404A70D0(Panel*, const char*);
}

// @decomp va=0x1404949c0 symbol=Build_Command_1404949C0 status=cleaned name=vgui::BuildModeDialog::OnCommand subsys=vgui_and_input
extern "C" void Build_Command_1404949C0(Panel* self, const char* command)
{
    if (!Compare_140466D30(command, "Save"))
    {
        self->methods->Apply(self);
        if (self->group->methods->Save(self->group))
            self->save->methods->Enabled(self->save, false);
    }
    else if (!Compare_140466D30(command, "Exit"))
    {
        if (self->group->methods->Active(self->group))
            self->group->methods->Exit(self->group);
        self->group->methods->Enable(self->group, false);
    }
    else if (!Compare_140466D30(command, "Apply"))
        self->methods->Apply(self);
    else if (!Compare_140466D30(command, "DeletePanel"))
        self->methods->DeletePanel(self);
    else if (!Compare_140466D30(command, "RevertToSaved"))
    {
        auto surface = surface_14D40B3B0;
        surface->methods->Restrict(surface, self->methods->Handle(self), false);
        Revert_14048EDC0(self->group);
    }
    else if (!Compare_140466D30(command, "ShowHelp"))
    {
        char help[] = "In the Build Mode Dialog Window:\n"
            "Delete button - deletes the currently selected panel if it is deletable.\n"
            "Apply button - applies changes to the Context Panel.\n"
            "Save button - saves all settings to file. \n"
            "Revert to saved- reloads the last saved file.\n"
            "Auto Update - any changes apply instantly.\n"
            "Typing Enter in any text field applies changes.\n"
            "New Control menu - creates a new panel in the upper left corner.\n"
            "\n"
            "In the Context Panel:\n"
            "After selecting and moving a panel Ctrl-z will undo the move.\n"
            "Shift clicking panels allows multiple panels to be selected into a group.\n"
            "Ctrl-c copies the settings of the last selected panel.\n"
            "Ctrl-v creates a new panel with the copied settings at the location of the mouse pointer.\n"
            "Arrow keys slowly move panels, holding shift + arrow will slowly resize it.\n"
            "Holding right mouse button down opens a dropdown panel creation menu.\n"
            "  Panel will be created where the menu was opened.\n"
            "Delete key deletes the currently selected panel if it is deletable.\n"
            "  Does nothing to multiple selections.";
        auto mem = Memory()->Allocate(0x3f8);
        auto box = mem ? Init_1404BDD30(mem, "Build Mode Help", help, self) : nullptr;
        box->methods->Target(box, self);
        box->methods->Modal(box, false);
    }
    else
        Base_1404A70D0(self, command);
}
} // namespace src_m5

// --- Merged from zqui_build_move.cpp ---
namespace src_m6 {
namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    byte type;
    byte pad[3];
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        *reinterpret_cast<u32*>(&type) = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};


struct Group;
struct Panel
{
    struct Table
    {
        void* (*Handle)(Panel*);
        void* pad[4];
        void (*Repaint)(Panel*);
        void* gap[40];
        Panel* (*Parent)(Panel*);
        void* gap2[197];
        Group* (*BuildGroup)(Panel*);
    }* methods;
};
struct Input
{
    struct Table
    {
        void* pad[8];
        void (*Cursor)(Input*, int&, int&);
        void* gap[9];
        bool (*Down)(Input*, int);
    }* methods;
};
struct Panels
{
    struct Table
    {
        void* pad[2];
        void (*SetPos)(Panels*, void*, int, int);
        void* gap[75];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
struct VGui
{
    struct Table
    {
        void* pad[19];
        void* (*Handle)(VGui*, s64);
        void* gap[3];
        void (*Post)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
extern "C" VGui* vgui_14D40B3C0;
extern "C" Input* input_14D40B3B8;
extern "C" Panels* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" byte panelType_1428825B0[], editableType_1428825D8[];
extern "C" Panel* Cast_14119FA5C(Panel*, int, void*, void*, int);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetSize_1404C3890(Panel*, int, int);
extern "C" void Update_14048E610(Group*, Panel*);
extern "C" void Post_1404C4FB0(Panel*, KeyValues*);
static FORCEINLINE Panel* Resolve(s64 id)
{
    if (id != -1)
    {
        auto handle = vgui_14D40B3C0->methods->Handle(vgui_14D40B3C0, id);
        if (handle)
            return panels_14D40B358->methods->Resolve(panels_14D40B358, handle, module_167F4FAF0);
    }
    return nullptr;
}
static FORCEINLINE bool Down(int key)
{
    return input_14D40B3B8->methods->Down(input_14D40B3B8, key);
}
static FORCEINLINE void Move(Panel* panel, int x, int y)
{
    auto panels = panels_14D40B358;
    panels->methods->SetPos(panels, panel->methods->Handle(panel), x, y);
}
struct Group
{
    struct Table
    {
        void* pad[3];
        Panel* (*Current)(Group*);
        void* gap[15];
        bool (*Moved)(Group*, int, int, Panel*);
    }* methods;
    byte pad[0x24];
    bool dragging;
    int key, x, y, startX, startY, width, height;
    byte gap[0x3c];
    s64 dialog;
    byte gap2[0x10];
    s64* selection;
    size_t capacity, growth;
    int count;
    int* xs;
    byte gap3[0x18];
    int* ys;
    FORCEINLINE void Notify(KeyValues* message)
    {
        auto target = Resolve(dialog);
        auto vgui = vgui_14D40B3C0;
        vgui->methods->Post(vgui, target->methods->Handle(target), message, nullptr, 0.0f);
    }
};
}

// @decomp va=0x14048C870 symbol=Build_Move_14048C870 status=cleaned name=vgui::BuildGroup::CursorMoved subsys=vgui_and_input
extern "C" bool Build_Move_14048C870(Group* self, int x, int y, Panel* panel)
{
    if (Resolve(self->dialog))
    {
        if (self->dragging)
        {
            input_14D40B3B8->methods->Cursor(input_14D40B3B8, x, y);
            if (self->key == 109)
            {
                int w = self->width - self->startX + x;
                if (w < 1)
                    w = 1;
                int h = self->height - self->startY + y;
                auto input = input_14D40B3B8;
                auto table = input->methods;
                if (h < 1)
                    h = 1;
                bool shift = table->Down(input, 79) || Down(80);
                bool control = Down(83) || Down(84);
                if (shift)
                    w = self->width;
                if (control)
                    h = self->height;
                SetSize_1404C3890(panel, w, h);
                Update_14048E610(self, panel);
            }
            else
            {
                for (int i = 0; i < self->count; ++i)
                {
                    auto selected = Resolve(self->selection[i]);
                    int py = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->ys[i] - self->startY + y)) + self->y;
                    u64 base;
                    _addcarry_u64(0, 0, (u64)self->xs, &base);
                    int px = _mm_cvtsi128_si32(_mm_cvtsi32_si128(*reinterpret_cast<int*>(base + (u64)i * sizeof(int)) - self->startX + x)) + self->x;
                    Move(selected, px, py);
                    Update_14048E610(self, selected);
                }
            }
            if (Resolve(self->dialog))
            {
                auto message = new KeyValues("UpdateControlData");
                auto current = self->methods->Current(self);
                if (auto key = FindKey_1404744E0(message, "panel", true))
                {
                    key->data = current;
                    key->type = 4;
                }
                self->Notify(message);
                self->Notify(new KeyValues("EnableSaveButton"));
            }
            panel->methods->Repaint(panel);
            Post_1404C4FB0(panel, new KeyValues("Repaint"));
        }
        return true;
    }
    if (panel->methods->Parent(panel))
    {
        auto parent = Cast_14119FA5C(panel->methods->Parent(panel), 0, panelType_1428825B0, editableType_1428825D8, 0);
        if (parent)
        {
            auto group = parent->methods->BuildGroup(parent);
            if (group && group != self)
                group->methods->Moved(group, x, y, panel);
        }
    }
    return false;
}
} // namespace src_m6

// --- Merged from zqui_font_add.cpp ---
namespace src_m7 {
namespace {
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Font {
    struct Methods {
        void* slots[7];
        int (*Height)(Font*);
        void* slots8[2];
        int (*Width)(Font*);
    }* methods;
};
struct Range {
    int low, high;
    Font* font;
};
struct FontList {
    Range* data;
    s64 capacity;
    s64 grow;
    int count;
    int reserved;
    int width, height;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Range*& storage = data;
        if (storage)
            data = static_cast<Range*>(Memory()->Reallocate(storage, capacity * sizeof(Range)));
        else
        {
            size_t bytes = nNew * sizeof(Range);
            data = static_cast<Range*>(Memory()->Allocate(bytes));
        }
    }
};
}

// @decomp va=0x140531600 symbol=FontList_Add_140531600 status=cleaned name=vgui::FontAmalgam::AddFont subsys=vgui_and_input
extern "C" void FontList_Add_140531600(FontList* self, Font* font, int, int high)
{
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    u64 slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(index)));
    _ReadWriteBarrier();
    self->data[slot].font = font;
    self->data[slot].low = 0;
    self->data[slot].high = high;
    self->height = font->methods->Height(font) > self->height ? font->methods->Height(font) : self->height;
    self->width = font->methods->Width(font) > self->width ? font->methods->Width(font) : self->width;
}
} // namespace src_m7
