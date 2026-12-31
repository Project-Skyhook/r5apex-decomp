// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
#include <cstring>

// --- Merged from zqnt_ctrlmap.cpp ---
namespace src_m0 {
namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" bool Less_140206820(const int&, const int&);
struct ControllerMap : Panel
{
    struct Tree
    {
        bool (*compare)(const int&, const int&);
        void* volatile nodes;
        volatile size_t capacity, growSize;
        volatile unsigned rootAndCount, freeAndLast;
        void* volatile elements;
    } tree;
};
extern "C" Panel::Methods g_CControllerMapMethods_141373E68;
extern "C" void* CreateCControllerMap_14049CB40();
static bool g_MessagesRegistered_1696CC72A;
static bool g_AnimationsRegistered_1696CC728;
static bool g_VariablesRegistered_1696CC729;
}

// @decomp va=0x14049d1f0 symbol=CControllerMap_Create_14049D1F0 status=cleaned name=CControllerMap_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* CControllerMap_Create_14049D1F0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2b0));
    if (self)
    {
        Panel_Init_1404C1920(self, nullptr, nullptr);
        self->methods = &g_CControllerMapMethods_141373E68;

        if (!g_MessagesRegistered_1696CC72A)
        {
            g_MessagesRegistered_1696CC72A = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CControllerMap");
            entry->factory = CreateCControllerMap_14049CB40;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
        }

        if (!g_AnimationsRegistered_1696CC728)
        {
            g_AnimationsRegistered_1696CC728 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CControllerMap");
            entry->factory = CreateCControllerMap_14049CB40;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
        }

        if (!g_VariablesRegistered_1696CC729)
        {
            g_VariablesRegistered_1696CC729 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CControllerMap");
            entry->factory = CreateCControllerMap_14049CB40;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
        }

        auto& tree = static_cast<ControllerMap*>(self)->tree;
        tree.compare = nullptr;
        tree.nodes = nullptr;
        tree.capacity = 0;
        tree.growSize = 0;
        tree.rootAndCount = 0xffff;
        tree.freeAndLast = 0xffffffff;
        tree.elements = nullptr;
        if (!tree.compare)
        {
            _ReadWriteBarrier();
            tree.compare = Less_140206820;
        }
        return self;
    }
    return nullptr;
}
} // namespace src_m0

// --- Merged from zqnt_richsettings.cpp ---
namespace src_m1 {
// Source Engine vgui: vgui::RichTextCommon::ApplySettings implementation.

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}



struct FileSystem
{
    void* reserved;
    struct Methods
    {
        size_t (*Read)(Methods**, void*, size_t, void*);
        void* write;
        void* (*Open)(Methods**, const char*, const char*, const char*, int);
        void (*Close)(Methods**, void*);
        void* unused[3];
        size_t (*Size)(Methods**, void*);
    }* methods;
};
struct RichText
{
    struct Methods
    {
        void* slots[240];
        void (*SetText)(RichText*, const char*);
        void* pad[3];
        void (*SetFont)(RichText*, const char*);
        void* pad2[2];
        void (*SetFontHeight)(RichText*, int);
        void* pad3;
        void (*SetDrawTextRui)(RichText*, const char*);
        void* pad4[16];
        void (*SetScrollbar)(RichText*, bool);
        void (*SetMaxChars)(RichText*, int);
    }* methods;
    byte reserved[0x100];
    byte flags;
    byte reserved2[0x28f];
    char* text;
};
extern "C" FileSystem* g_Files_14D40B390;
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);
extern "C" void ApplyPanel_1404CA510(RichText*, KeyValues*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
}



// @decomp va=0x1404df1e0 symbol=RichText_ApplySettings_1404DF1E0 status=cleaned name=vgui::RichTextCommon::vfunc_95 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_ApplySettings_1404DF1E0(RichText* self, KeyValues* settings)
{
    ApplyPanel_1404CA510(self, settings);
    auto value = FindKey_1404744E0(settings, "maxchars", false);
    self->methods->SetMaxChars(self, value ? ReadInt(value) : -1);
    value = FindKey_1404744E0(settings, "scrollbar", false);
    self->methods->SetScrollbar(self, (value ? ReadInt(value) : 1) != 0);
    if (*GetString_140474AE0(settings, "consoleStyle", ""))
        self->flags |= 8;
    const char* text = GetString_140474AE0(settings, "text", "");
    if (*text)
    {
        char* old = self->text;
        Memory()->Free(old);
        int chars = static_cast<int>(strlen(text));
        if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
        long long size = chars + 1LL;
        char* buffer = self->text = static_cast<char*>(g_pMemAlloc_14D40B538->Alloc(size));
        Strncpy_1411BD6D0(buffer, text, size);
        if (size > 0)
            buffer[_mm_cvtsi128_si64(_mm_cvtsi64_si128(size)) - 1] = 0;
        self->methods->SetText(self, text);
    }
    else if (auto path = GetString_140474AE0(settings, "textfile", nullptr))
    {
        void* file = g_Files_14D40B390->methods->Open(&g_Files_14D40B390->methods, path, "rt", nullptr, 0);
        if (!file)
            return;
        // Text files must be nonempty. The last byte is overwritten with a terminator.
        size_t length = g_Files_14D40B390->methods->Size(&g_Files_14D40B390->methods, file);
        char* old = self->text;
        Memory()->Free(old);
        self->text = static_cast<char*>(Memory()->Alloc(length + 1));
        g_Files_14D40B390->methods->Read(&g_Files_14D40B390->methods, self->text, length, file);
        reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self->text))))[length - 1] = 0;
        self->methods->SetText(self, self->text);
        g_Files_14D40B390->methods->Close(&g_Files_14D40B390->methods, file);
    }
    const char* font = GetString_140474AE0(settings, "font", "");
    self->methods->SetFont(self, font);
    value = FindKey_1404744E0(settings, "fontHeight", false);
    self->methods->SetFontHeight(self, value ? ReadInt(value) : 16);
    const char* drawText = GetString_140474AE0(settings, "drawTextRui", "drawtext_vgui_outlined");
    self->methods->SetDrawTextRui(self, drawText);
}
} // namespace src_m1

// --- Merged from zqnt_treefactory.cpp ---
namespace src_m2 {
namespace
{
struct Panel
{
    void** methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
    void* volatile root;
    struct Items
    {
        void* volatile data;
        volatile u64 capacity;
        volatile s64 growth;
        volatile int count;
    } rows;
    volatile int topRow;
    volatile int rowHeight;
    Items selection;
    volatile int currentRow;
};
static_assert(sizeof(Panel) == 0x2d8, "Tree view list size");

extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* g_CTreeViewListControlMethods_1413931D0[];
extern "C" void* CreateCTreeViewListControl_14050A760();
static bool g_MessagesRegistered_1696CCC2D;
static bool g_AnimationsRegistered_1696CCC38;
static bool g_VariablesRegistered_1696CCC2C;
}

// @decomp va=0x14050a770 symbol=CTreeViewListControl_Create_14050A770 status=cleaned name=CTreeViewListControl_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* CTreeViewListControl_Create_14050A770()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2d8));
    if (self)
    {
        Panel_Init_1404C1920(self, nullptr, nullptr);
        self->methods = g_CTreeViewListControlMethods_1413931D0;

        if (!g_MessagesRegistered_1696CCC2D)
        {
            g_MessagesRegistered_1696CCC2D = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CTreeViewListControl");
            entry->factory = CreateCTreeViewListControl_14050A760;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
        }

        if (!g_AnimationsRegistered_1696CCC38)
        {
            g_AnimationsRegistered_1696CCC38 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CTreeViewListControl");
            entry->factory = CreateCTreeViewListControl_14050A760;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
        }

        if (!g_VariablesRegistered_1696CCC2C)
        {
            g_VariablesRegistered_1696CCC2C = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CTreeViewListControl");
            entry->factory = CreateCTreeViewListControl_14050A760;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
        }

        self->rows.data = nullptr;
        self->rows.capacity = 0;
        self->rows.growth = 0;
        self->rows.count = 0;
        self->selection.data = nullptr;
        self->selection.capacity = 0;
        self->selection.growth = 0;
        self->selection.count = 0;
        self->root = nullptr;
        self->currentRow = -1;
        self->topRow = 0;
        self->rowHeight = 20;
        self = reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
        self->flags |= 0x20;
        return self;
    }
    return nullptr;
}
} // namespace src_m2

// --- Merged from zqsl_filehandle.cpp ---
namespace src_m3 {
namespace
{
struct Entry
{
    const char* name;
    int next;
    int reserved;
};
struct Table
{
    byte pad[8];
    int* buckets;
    byte unused[16];
    unsigned count;
    Entry* entries;
    byte tail[32];
};
struct Paths
{
    Table directories, files;
    volatile long lock;
};
union Handle
{
    unsigned value;
    struct { u16 directory, file; };
};

extern "C" bool V_RemoveDotSlashes_14047D2E0(char*, char);
extern "C" void WaitForRead_1404631F0(volatile long*);
extern "C" unsigned HashAligned_14046CB70(const char*);
extern "C" unsigned HashUnaligned_14046CC50(const char*);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}

static FORCEINLINE int Find(Table& table, const char* name)
{
    auto hash = ((u64)name & 3) ? HashUnaligned_14046CC50 : HashAligned_14046CB70;
    int index = table.buckets[(int)(hash(name) % table.count)];
    while (index && CompareType((const byte*)table.entries[index].name, (const byte*)name))
        index = table.entries[index].next & 0xffffff;
    return index;
}
}

// @decomp va=0x140480740 symbol=FindFileNameHandle_140480740 status=cleaned name=FindFileNameHandle subsys=vgui_and_input
extern "C" DECOMP_NOINLINE unsigned FindFileNameHandle_140480740(Paths* paths, const char* name)
{
    if (!name)
        return 0;
    char path[260], directory[260], file[260];
    strncpy(path, name, sizeof(path));
    path[259] = 0;
    V_RemoveDotSlashes_14047D2E0(path, 92);
    _strlwr(path);

    size_t size = strlen(path);
    const char* p = path + (size ? size - 1 : 0);
    while (p != path && p[-1] != 92 && p[-1] != '/')
        --p;
    s64 length = p - path;
    length = length < 259 ? length : 259;
    memcpy(directory, path, length);
    directory[length] = 0;
    strncpy(file, path + strlen(directory), sizeof(file));
    file[259] = 0;

    Handle result;
    result.value = 0;
    long count;
    if ((paths->lock & 0x10000) ||
        (count = (u16)paths->lock, _InterlockedCompareExchange(&paths->lock, count + 1, count) != count))
        WaitForRead_1404631F0(&paths->lock);

    int dirIndex = Find(paths->directories, directory);
    int fileIndex = Find(paths->files, file);
    _InterlockedDecrement(&paths->lock);
    result.directory = dirIndex;
    result.file = fileIndex;
    if (result.directory && result.file)
        return result.value;
    return 0;
}
} // namespace src_m3

// --- Merged from zqsl_fontface.cpp ---
namespace src_m4 {
namespace
{
struct Font { const char* name; const char* file; };
struct File
{
    byte header[0x108];
    const byte* data;
    int length;
    byte reserved[0x4c];
};
struct Face
{
    byte pad[0x68];
    u16 units;
    byte gap[0x1e];
    void* charmap;
};
struct OS2 { byte pad[0x4c]; u16 ascent, descent; };
struct Request { int type, width, height, hres, vres; };
extern "C" Font* g_Fonts_14D4109D0;
extern "C" File g_Files_1641E6360[];
extern "C" void* g_Library_167F506D8;
extern "C" void DoneFace_140001B90(Face*);
extern "C" void InitFonts_1405339B0();
extern "C" int FindFont_140533F20(const char*);
extern "C" int NewMemoryFace_140003430(void*, const byte*, int, int, Face**);
extern "C" OS2* GetTable_140002290(Face*, int);
extern "C" int MulDiv_1400031A0(int, int, int);
extern "C" int RequestSize_140004650(Face*, Request*);
extern "C" int SelectCharmap_140004710(Face*, int);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareName(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}

static FORCEINLINE void CopyName(const char* name, s64 delta)
{
    const char* p = name;

    char c;
    do {
        c = *p;
        *(char*)((s64)p + _mm_cvtsi128_si64(_mm_cvtsi64_si128(delta))) = c;
        ++p;
    } while (c);
}
}

// @decomp va=0x140534080 symbol=LoadFontFace_140534080 status=cleaned name=LoadFontFace subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool LoadFontFace_140534080(const char* name, short size, int flags, Face** out)
{
    if (*out)
    {
        DoneFace_140001B90(*out);
        *out = nullptr;
    }
    Font* fonts = g_Fonts_14D4109D0;
    if (!fonts)
    {
        InitFonts_1405339B0();
        fonts = g_Fonts_14D4109D0;
    }
    char fullName[260];
    const s64 delta = (s64)fullName - (s64)name;
    CopyName(name, delta);
    if (flags & 8)
    {
        strncat(fullName, " bold", 259 - strlen(fullName));
        fonts = g_Fonts_14D4109D0;
    }
    int index = 0;
    if (fonts[index].name)
    {
        _ReadBarrier();
        do
        {
            if (!CompareName((const byte*)fonts[index].name, (const byte*)fullName))
                break;
            ++index;
        } while (fonts[index].name);
    }
    if (!fonts[index].name)
    {
        CopyName(name, delta);
        index = 0;
        if (fonts[index].name)
        {
            _ReadBarrier();
            do
            {
                if (!CompareName((const byte*)fonts[index].name, (const byte*)fullName))
                    break;
                ++index;
            } while (fonts[index].name);
        }
        if (!fonts[index].name)
            return false;
    }
    int id = FindFont_140533F20(fonts[index].file);
    if (id < 0)
        return false;
    File& file = g_Files_1641E6360[id];
    if (NewMemoryFace_140003430(g_Library_167F506D8, file.data, file.length, 0, out))
        return false;
    OS2* table = GetTable_140002290(*out, 2);
    int height;
    Request request;
    int total;
    if (table && (total = (table->ascent & 0x7fff) + (table->descent & 0x7fff)) != 0 &&
        (height = MulDiv_1400031A0((*out)->units, size, total)) != 0)
        request.type = 0;
    else
    {
        request.type = 2;
        height = size;
    }
    request.height = height << 6;
    request.width = 0;
    request.hres = request.vres = 0;
    RequestSize_140004650(*out, &request);
    if (!(*out)->charmap)
        SelectCharmap_140004710(*out, 0x61726d6e);
    return true;
}
} // namespace src_m4

// --- Merged from zqsl_fontheight.cpp ---
namespace src_m5 {
namespace
{
extern "C" const char* EbisuSDK_GetLanguage();
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" char* CopyName_1411BD6D0(char*, const char*, size_t);
extern "C" void (*Acquire_1412969C0)(void*);
extern "C" void (*Release_1412969B0)(void*);
extern "C" void* g_LanguageLock_1641E4900;

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareLanguage(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs += 2;
        rhs += 2;
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x1405270e0 symbol=GetMinimumFontHeight_1405270E0 status=cleaned name=GetMinimumFontHeight subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int GetMinimumFontHeight_1405270E0(void*, const char* language)
{
    char name[64];
    if (language)
    {
        CopyName_1411BD6D0(name, language, sizeof(name));
        _ReadWriteBarrier();
    }
    else
    {
        Acquire_1412969C0(&g_LanguageLock_1641E4900);
        const char* current = EbisuSDK_GetLanguage();
        Release_1412969B0(&g_LanguageLock_1641E4900);
        CopyName_1411BD6D0(name, current, sizeof(name));
    }
    name[63] = 0;
    if (!CompareLanguage((const byte*)"korean", (const byte*)name) ||
        !CompareLanguage((const byte*)"koreana", (const byte*)name) ||
        !Compare_140466D30(name, "tchinese") ||
        !Compare_140466D30(name, "schinese") ||
        !Compare_140466D30(name, "japanese"))
        return 13;
    if (!Compare_140466D30(name, "thai"))
    {
        _ReadWriteBarrier();
        return 18;
    }
    return 0;
}
} // namespace src_m5

// --- Merged from zqsl_imemodes.cpp ---
namespace src_m6 {
namespace
{
struct Input { byte reserved[0x980]; void* window; };
struct Layout { u16 locale; int language; byte reserved[24]; };
struct Conversion { u32 clear, set; };
extern "C"
{
    __declspec(dllimport) void* ImmGetContext(void*);
    __declspec(dllimport) int ImmGetConversionStatus(void*, u32*, u32*);
    __declspec(dllimport) int ImmReleaseContext(void*, void*);
    __declspec(dllimport) void* GetKeyboardLayout(u32);
    wchar_t* Copy_1411BC214(wchar_t*, const wchar_t*, size_t);
    extern Layout g_Layouts_14171DC30[168];
    extern Conversion g_Chinese_141F0ABD0;
    extern Conversion g_Korean_141F0A980, g_KoreanEnglish_141F0AF68;
    extern Conversion g_Hiragana_141F0A970, g_FullKatakana_141F0ACA0, g_FullAlpha_141F0AAC8;
    extern Conversion g_HalfKatakana_141F0AAB8, g_HalfAlpha_141F0AF58, g_JapaneseEnglish_141F0A990;
    extern Conversion g_Traditional_141F0AAA8, g_TraditionalEnglish_141F0AC80;
}
static FORCEINLINE bool Active(Conversion& settings, u32 flags)
{
    if (flags & settings.clear)
        return false;
    return (flags & settings.set) == settings.set;
}
struct Mode
{
    wchar_t name[128];
    Conversion* conversion;
    bool active;

    FORCEINLINE void Init(const wchar_t* label, Conversion& settings, const u32& flags)
    {
        Copy_1411BC214(name, label, 128);
        conversion = &settings;
        active = Active(settings, flags);
    }
};

static FORCEINLINE const Layout* FindLayout()
{
    u16 locale = u16(reinterpret_cast<u64>(GetKeyboardLayout(0)));
    for (unsigned i = 0; i < 168; ++i)
        if (g_Layouts_14171DC30[i].locale == locale)
            return &g_Layouts_14171DC30[i];
    return nullptr;
}
}

// @decomp va=0x140520640 symbol=GetIMEConversionModes_140520640 status=cleaned name=CInputWin32__GetIMEConversionModes subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int GetIMEConversionModes_140520640(Input* self, Mode* modes, int capacity)
{
    if (modes)
        memset(modes, 0, capacity * sizeof(Mode));
    u32 flags = 0, sentence = 0;
    if (void* context = ImmGetContext(self->window))
    {
        ImmGetConversionStatus(context, &flags, &sentence);
        ImmReleaseContext(self->window, context);
    }
    // The current keyboard layout must be present in the supported layouts table.
    switch (FindLayout()->language)
    {
    case 1:
        if (modes)
        {
            modes[0].Init(L"#IME_Chinese", g_Traditional_141F0AAA8, flags);
            modes[1].Init(L"#IME_English", g_TraditionalEnglish_141F0AC80, flags);
        }
        return 2;
    case 2:
        if (modes)
        {
            modes[0].Init(L"#IME_Hiragana", g_Hiragana_141F0A970, flags);
            modes[1].Init(L"#IME_FullWidthKatakana", g_FullKatakana_141F0ACA0, flags);
            modes[2].Init(L"#IME_FullWidthAlphanumeric", g_FullAlpha_141F0AAC8, flags);
            modes[3].Init(L"#IME_HalfWidthKatakana", g_HalfKatakana_141F0AAB8, flags);
            modes[4].Init(L"#IME_HalfWidthAlphanumeric", g_HalfAlpha_141F0AF58, flags);
            modes[5].Init(L"#IME_English", g_JapaneseEnglish_141F0A990, flags);
        }
        return 6;
    case 3:
        if (modes)
        {
            modes[0].Init(L"#IME_Korean", g_Korean_141F0A980, flags);
            modes[1].Init(L"#IME_English", g_KoreanEnglish_141F0AF68, flags);
        }
        return 2;
    case 4:
        if (modes)
        {
            modes[0].Init(L"#IME_Chinese", g_Chinese_141F0ABD0, flags);
            modes[1].Init(L"#IME_English", g_Chinese_141F0ABD0, flags);
        }
        return 2;
    default:
        return 0;
    }
}
} // namespace src_m6

// --- Merged from zqsl_inputneeds.cpp ---
namespace src_m7 {
namespace
{
template<unsigned offset, typename Result = void, typename... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}
extern "C" void* g_Input_14D40B3B8;

extern "C"
{
    extern void* g_Surface_14D40B3B0;
    extern void* g_Panels_14D40B358;
    extern void* g_Window_14D40B350;
    extern void* g_System_14D40B380;
    extern bool g_Visible_14171BC8F, g_Locked_14D4109D9;
    extern void* g_Cursor_14D4109E0;
    extern void* g_Default_167F50730;
}

struct Surface
{
    byte reserved[0x114];
    int cursor;
    void* window;
    byte reserved2[0x10140-0x120];
    byte reserved3 : 4;
    byte keyboard : 1;
    byte mouse : 1;

    FORCEINLINE bool Inspect(void* popup)
    {
        bool visible = Call<0x130, bool>(popup);
        void* parent = Call<0x168, void*>(popup);
        while (parent && visible)
        {
            if (!Call<0x130, bool>(parent))
                return false;
            parent = Call<0x168, void*>(parent);
        }
        if (!visible)
            return false;
        mouse = mouse || Call<0x1C0, bool>(popup);
        keyboard = keyboard || Call<0x1B8, bool>(popup);
        return mouse && keyboard;
    }

    FORCEINLINE void Update(void* target)
    {
        if (g_Visible_14171BC8F)
            Call<0x60>(g_Window_14D40B350, target, g_Cursor_14D4109E0);
        else
            Call<0x60>(g_Window_14D40B350, target, nullptr);
    }
    FORCEINLINE void SetCursor(int id)
    {
        if (!g_Locked_14D4109D9 && cursor != id)
        {
            void* target = window;
            void* system = g_Window_14D40B350;
            void* shape = id == 2 ? g_Default_167F50730 : nullptr;
            cursor = id;
            void** table = id != 1 ? *reinterpret_cast<void***>(system) : nullptr;
            g_Visible_14171BC8F = id != 1;
            if (id == 2)
                g_Cursor_14D4109E0 = shape;
            if (g_Visible_14171BC8F)
                reinterpret_cast<void (*)(void*, void*, void*)>(table[12])(system, target, g_Cursor_14D4109E0);
            else
                Call<0x60>(system, target, nullptr);
            Call<0x138>(g_System_14D40B380, g_Visible_14171BC8F);
        }
    }
};
}

// @decomp va=0x140548a40 symbol=CalculateInputNeeds_140548A40 status=cleaned name=CMatSystemSurface__CalculateInputNeeds subsys=physics
extern "C" DECOMP_NOINLINE void CalculateInputNeeds_140548A40(Surface* self)
{
    self->mouse = self->keyboard = false;
    if (Call<0x218, void*>(g_Input_14D40B3B8))
        return;
    int count = Call<0x340, int>(g_Surface_14D40B3B0);
    if (Call<0x200, void*>(g_Input_14D40B3B8))
    {
        self->mouse = Call<0x230, bool>(g_Input_14D40B3B8);
        for (int i = 0; i < count; ++i)
        {
            void* popup = Call<0x348, void*>(g_Surface_14D40B3B0, i);
            if (popup)
            {
                void* modal = Call<0x200, void*>(g_Input_14D40B3B8);
                if (modal)
                {
                    bool include = Call<0x210, bool>(g_Input_14D40B3B8);
                    if (!Call<0x150, bool>(g_Panels_14D40B358, popup, modal))
                        include = !include;
                    if (!include)
                        continue;
                }
            }
            if (self->Inspect(popup))
                break;
        }
    }
    else
    {
        for (int i = 0; i < count; ++i)
        {
            void* popup = Call<0x348, void*>(g_Surface_14D40B3B0, i);
            if (self->Inspect(popup))
                break;
        }
    }
    if (self->mouse)
    {
        Call<0x50>(g_Window_14D40B350, self->window, true);
        void* target = self->window;
        g_Locked_14D4109D9 = false;
        self->Update(target);
        if (self->cursor == 1)
            self->SetCursor(2);
    }
    else
    {
        Call<0x50>(g_Window_14D40B350, self->window, false);
        self->SetCursor(1);
        void* target = self->window;
        g_Locked_14D4109D9 = true;
        self->Update(target);
    }
}
} // namespace src_m7

// --- Merged from zqsl_inspectmessage.cpp ---
namespace src_m8 {
namespace
{
struct Client
{
    struct Methods
    {
        void* slots[24];
        const char* (*GetName)(Client*);
        const char* (*GetClassName)(Client*);
    }* methods;
};
struct Panel
{
    byte reserved[64];
    Client* client;
    FORCEINLINE void Inspect()
    {
        client->methods->GetName(client);
        client->methods->GetClassName(client);
    }
};
struct KeyValuesSystem
{
    struct Methods
    {
        void* slots[4];
        const char* (*GetName)(KeyValuesSystem*, int);
    }* methods;
};
extern "C" KeyValuesSystem g_Keys_141F105C0;
extern "C" int Compare_1411C3A50(const char*, const char*);
struct Message
{
    byte reserved[3];
    byte low;
    byte reserved2[38];
    u16 high;
};
static FORCEINLINE const char* Name(const Message* message)
{
    if (message)
        return g_Keys_141F105C0.methods->GetName(&g_Keys_141F105C0, message->low | (message->high << 8));
    return "";
}
}

// @decomp va=0x140522180 symbol=InspectMessage_140522180 status=cleaned name=vgui__CMessageListener__InspectMessage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void InspectMessage_140522180(void*, Panel* target, Panel* sender, const Message* message)
{
    if (target)
        target->Inspect();
    if (sender)
        sender->Inspect();
    if (!Compare_1411C3A50(Name(message), "KeyFocusTicked") ||
        !Compare_1411C3A50(Name(message), "MouseFocusTicked") ||
        !Compare_1411C3A50(Name(message), "CursorMoved") ||
        !Compare_1411C3A50(Name(message), "CursorEntered") ||
        !Compare_1411C3A50(Name(message), "CursorExited") ||
        !Compare_1411C3A50(Name(message), "MouseCaptureLost") ||
        !Compare_1411C3A50(Name(message), "MousePressed") ||
        !Compare_1411C3A50(Name(message), "MouseReleased"))
        return;
    Name(message);
}
} // namespace src_m8

// --- Merged from zqsl_measurechar.cpp ---
namespace src_m9 {
namespace
{
template<unsigned offset, typename Result = void, typename... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}

struct Range { int first, last; void* font; };
struct Font
{
    Range* ranges;
    s64 capacity, grow;
    int count;
    int reserved;
    int width;
    int height;
    int handle;

    FORCEINLINE void* Find(int c)
    {
        for (int i = 0; i < count; ++i)
            if (c >= ranges[i].first && c <= ranges[i].last)
                return ranges[i].font;
        return nullptr;
    }
};
static_assert(sizeof(Font) == 48, "");
extern "C" Font* g_Fonts_1641E62C0;
extern "C" __declspec(noalias) float MathFunction_1412009E0(float);

struct ConVar { byte reserved[0x58]; const char* value; };
extern "C"
{
    extern int g_Count_1641E62D8;
    extern byte g_CommandLine_141F07600[];
    extern bool g_Ready_167208B0D;
    extern int g_Flags_141F0C338;
    extern ConVar* g_Language_141F0C348;
    extern u16 (*g_Lookup_14D410AB8)(const char*, const char*);
    void Measure_140543A70(void*, int, int, int, int*, int*, const char*);
}

static FORCEINLINE int Encode(u32 c, char* text)
{
    if (c <= 0x7f)
    {
        text[0] = char(c);
        return 1;
    }
    if (c <= 0x7ff)
    {
        text[0] = char(0xc0 | (c >> 6));
        text[1] = char(0x80 | (c & 63));
        return 2;
    }
    if (c <= 0xffff)
    {
        text[0] = char(0xe0 | (c >> 12));
        text[1] = char(0x80 | ((c >> 6) & 63));
        text[2] = char(0x80 | (c & 63));
        return 3;
    }
    text[0] = char(0xf0 | (c >> 18));
    text[1] = char(0x80 | ((c >> 12) & 63));
    text[2] = char(0x80 | ((c >> 6) & 63));
    text[3] = char(0x80 | (c & 63));
    return 4;
}
}

static FORCEINLINE void MeasureCharacter(void* self, int index, int c, int* a, int* b, int* right)
{
    void* command = g_CommandLine_141F07600;
    if (!g_Ready_167208B0D)
        command = nullptr;
    if (Call<0x58, int>(command, "-tools"))
    {
        if (void* face = g_Fonts_1641E62C0[index].Find(c))
            Call<0x28>(face, c, a, b, right);
        else
        {
            *right = 0;
            *a = 0;
            *b = g_Fonts_1641E62C0[index].width;
        }
    }
    else
    {
        int handle = index >= g_Count_1641E62D8 ? 0 : g_Fonts_1641E62C0[index].handle;
        char text[8];
        text[Encode(c, text)] = 0;
        const char* language;
        if (g_Flags_141F0C338 & 0x1000)
            language = "FCVAR_NEVER_AS_STRING";
        else
            language = g_Language_141F0C348->value ? g_Language_141F0C348->value : "";
        u16 id = g_Lookup_14D410AB8(language, language);
        int width, height;
        Measure_140543A70(self, id, handle, 0, &width, &height, text);
        *a = 0;
        *b = int(MathFunction_1412009E0(float(width)));
        *right = 0;
    }
}

// @decomp va=0x1405433b0 symbol=MeasureCharacter_1405433B0 status=cleaned name=CMatSystemSurface__GetCharABCwide subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MeasureCharacter_1405433B0(void* self, int index, int c, int* a, int* b, int* right)
{
    MeasureCharacter(self, index, c, a, b, right);
}

// @decomp va=0x140547be0 symbol=SearchForWordBreak_140547BE0 status=cleaned name=CMatSystemSurface::SearchForWordBreak subsys=physics
extern "C" DECOMP_NOINLINE void SearchForWordBreak_140547BE0(void* surface, int font, const char* text,
                                                             int& __restrict chars, int& __restrict pixels)
{
    chars = 0;
    pixels = 0;
    for (;;)
    {
        char ch = text[chars];
        int a, b, c;
        MeasureCharacter(surface, font, ch, &a, &b, &c);
        if (ch < 33)
        {
            if (ch == 32 && chars == 0)
            {
                ++chars;
                pixels += b + c;
            }
            break;
        }
        if (chars)
            pixels += a;
        pixels += b + c;
        ++chars;
    }
}
} // namespace src_m9

// --- Merged from zqsl_measuretext.cpp ---
namespace src_m10 {
namespace
{
template<unsigned offset, typename Result = void, typename... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}

struct Range { int first, last; void* font; };
struct Font
{
    Range* ranges;
    s64 capacity, grow;
    int count;
    int reserved;
    int width;
    int height;
    int handle;

    FORCEINLINE void* Find(int c)
    {
        for (int i = 0; i < count; ++i)
            if (c >= ranges[i].first && c <= ranges[i].last)
                return ranges[i].font;
        return nullptr;
    }
};
static_assert(sizeof(Font) == 48, "");
extern "C" Font* g_Fonts_1641E62C0;
extern "C" __declspec(noalias) float MathFunction_1412009E0(float);
}

// @decomp va=0x140543b60 symbol=MeasureDefaultText_140543B60 status=cleaned name=CMatSystemSurface__MeasureDefaultText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int MeasureDefaultText_140543B60(void*, const wchar_t* text)
{
    int maximum = 0;
    if (text)
    {
        Font* fonts = reinterpret_cast<Font*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)g_Fonts_1641E62C0)));
        if (fonts[1].count)
            Call<0x38>(fonts[1].ranges[0].font);
        float width = 0;
        wchar_t previous = 0;
        while (*text)
        {
            wchar_t c = *text;
            wchar_t next = text[1];

            if (c == 10)
            {
                if (g_Fonts_1641E62C0[1].count)
                    Call<0x38>(g_Fonts_1641E62C0[1].ranges[0].font);
                width = 0;
            }
            else if (c != L'&')
            {
                float advance = 0, left = 0, right;
                Font& font = g_Fonts_1641E62C0[1];
                void* face = font.Find(c);
                if (face)
                {
                    if (font.Find(previous) != face)
                        previous = 0;
                    if (font.Find(next) != face)
                        next = 0;
                    Call<0x30>(face, c, previous, next, &advance, &left, &right);
                }
                else
                {
                    left = 0;
                    advance = float(font.width);
                }
                width += advance;
                if (width > maximum)
                    maximum = int(MathFunction_1412009E0(width));
            }
            previous = c;
            text = reinterpret_cast<const wchar_t*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)(text + 1))));
        }
    }
    return maximum;
}
} // namespace src_m10

// --- Merged from zqsl_position.cpp ---
namespace src_m11 {
namespace
{
struct Position
{
    byte reserved[0x24];
    bool relative;
    u16 symbol;
    int anchor;
};
struct Anchor { int value; const char* name; };
struct Panel;
struct PanelMethods
{
    void* pad[26];
    int (*scheme)(Panel*);
    bool (*proportional)(Panel*);
};
struct Panel { PanelMethods* methods; };
struct Schemes;
struct SchemeMethods
{
    void* pad[15];
    int (*scale)(Schemes*, int, int);
};
struct Schemes { SchemeMethods* methods; };

extern "C" Schemes* g_Schemes_14D40B3A8;
extern "C" Anchor g_Anchors_14171C310[];
extern "C" byte g_Symbols_141F0A400[];
extern "C" u16* Intern_140480280(void*, u16*, const char*);
extern "C" int ToInt_1411ADD80(const char*);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x1404850d0 symbol=ParsePanelPosition_1404850D0 status=cleaned name=ParsePanelPosition subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ParsePanelPosition_1404850D0(Panel* panel, Position* pos, float* out, const char* text, int extent)
{
    bool reverse = false, center = false;
    if (*text == '(')
    {
        ++text;
        if (strstr(text, ")"))
        {
            char buffer[256];
            strncpy(buffer, text, sizeof(buffer));
            buffer[255] = 0;
            char* sep = strstr(buffer, ":");
            if (sep)
            {
                *sep = 0;
                int anchor = 0;
                for (int i = 0; i < 18; ++i)
                {
                    if (!CompareType((const byte*)g_Anchors_14171C310[i].name, (const byte*)buffer))
                    {
                        anchor = g_Anchors_14171C310[i].value;
                        break;
                    }
                }
                char* end = strstr(sep + 1, ")");
                if (end)
                {
                    *end = 0;
                    if ((s64)strlen(sep + 1) > 0)
                    {
                        pos->relative = true;
                        u16 symbol;
                        pos->symbol = *Intern_140480280(g_Symbols_141F0A400, &symbol, sep + 1);
                        pos->anchor = anchor;
                    }
                }
            }
            text = strstr(text, ")") + 1;
        }
    }
    else if (*text == 'r' || *text == 'R')
    {
        reverse = true;
        ++text;
    }
    else if (*text == 'c' || *text == 'C')
    {
        center = true;
        ++text;
    }

    int value = ToInt_1411ADD80(text);
    if (panel->methods->proportional(panel))
    {
        Schemes* schemes = g_Schemes_14D40B3A8;
        value = schemes->methods->scale(schemes, panel->methods->scheme(panel), value);
    }
    if (reverse)
        value = extent - value;
    if (center)
        value += extent / 2;
    *out = (float)value;
}
} // namespace src_m11

// --- Merged from zqsl_richkey.cpp ---
namespace src_m12 {
namespace
{
template<unsigned offset, typename Result = void, typename... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}
extern "C" void* g_Input_14D40B3B8;
static FORCEINLINE bool Down(int key)
{
    return Call<0x90, bool>(g_Input_14D40B3B8, key);
}
struct RichText
{
    byte reserved[0x2fc];
    int cursor;
    byte reserved2[8];
    int previous;
};
extern "C" void KeyTyped_1404C76A0(RichText*, int);
}

// @decomp va=0x1404ddf10 symbol=RichTextKeyTyped_1404DDF10 status=cleaned name=vgui__RichTextCommon__OnKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextKeyTyped_1404DDF10(RichText* self, int key)
{
    bool shift = Down(79) || Down(80);
    bool ctrl = Down(83) || Down(84);
    bool alt = Down(81) || Down(82);
    bool win = Down(85) || Down(86);
    bool pass = false;
    if (ctrl)
    {
        switch (key)
        {
        case 13: case 34: case 72:
            Call<0x808>(self);
            break;
        case 74: case 76:
            Call<0x828>(self);
            break;
        case 75: case 77:
            Call<0x830>(self);
            break;
        default:
            pass = true;
            break;
        }
    }
    else if (alt)
        pass = true;
    else
    {
        switch (key)
        {
        case 64: case 67: case 70: case 79: case 80:
            pass = true;
            break;
        case 73:
            if (shift)
                Call<0x808>(self);
            break;
        case 74:
            Call<0x828>(self);
            break;
        case 75:
            Call<0x830>(self);
            break;
        case 76:
            Call<0x838>(self);
            break;
        case 77:
            Call<0x840>(self);
            break;
        default:
            return;
        }
    }
    self->previous = self->cursor;
    if (pass)
        KeyTyped_1404C76A0(self, key);
}
} // namespace src_m12

// --- Merged from zqsl_schemeimage.cpp ---
namespace src_m13 {
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}



static FORCEINLINE byte Lower(byte c)
{
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

static FORCEINLINE const char* FindNoCase(const char* text, const char* search)
{
    if (!text || !search)
        return nullptr;
    for (; *text; ++text)
    {
        if (Lower(*text) != Lower(*search))
            continue;
        const char* match = text + 1;
        const char* test = search + 1;
        while (*test)
        {
            if (!*match)
                return nullptr;
            if (Lower(*match) != Lower(*test))
                break;
            ++match;
            ++test;
        }
        if (!*test)
            return text;
    }
    return nullptr;
}

using Entry = struct Image*;

struct Node
{
    int left, right, parent, tag;
    Entry entry;
};
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    int root, count, freeHead, last;
};
extern "C" Node* RBTree_Links32_14052e620(Tree*, int);

extern "C" int NewNode_1401F88A0(Tree*);
extern "C" void UtlTree_InsertRebalance_14052FBE0(Tree*, int);
static FORCEINLINE int Insert(Tree* tree, const Entry* entry)
{
    int parent = -1;
    int index = tree->root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->less(entry, &tree->nodes[index].entry))
        {
            index = RBTree_Links32_14052e620(tree, index)->left;
            left = true;
        }
        else
        {
            index = RBTree_Links32_14052e620(tree, index)->right;
            left = false;
        }
    }
    index = NewNode_1401F88A0(tree);
    Node& node = tree->nodes[index];
    node.parent = parent;
    node.left = node.right = -1;
    node.tag = 0;
    if (parent != -1)
    {
        Node& branch = tree->nodes[parent];
        if (left)
            branch.left = index;
        else
            branch.right = index;
    }
    else
        tree->root = index;
    UtlTree_InsertRebalance_14052FBE0(tree, index);
    ++tree->count;
    tree->nodes[index].entry = *entry;
    return index;
}

struct Manager
{
    byte reserved[40];
    Tree images;
};
extern "C"
{
    __declspec(dllimport) void AcquireSRWLockExclusive(void*);
    __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
    extern void* g_Lock_1641E6280;
    extern size_t g_Prefix_1413233C8;
    extern const char* g_Search_14D410970;
    extern void* g_ImageVTable_141398948[];
    int Compare_1411BC620(const char*, const char*, size_t);
    int Format_14047CBE0(char*, size_t, const char*, ...);
    char* Find_14119E548(char*, const char*);
    int FindIndexNode_14052D2C0(Tree*, const Entry*);
    void Load_14052A150(Image*);
}
struct Image
{
    void** vtable;
    int texture;
    bool loaded, valid;
    char* name;
    int width, height;
    u32 color;
    bool filtered;
    int x, y;
    bool isPic;
    int scaleX, scaleY;

    static FORCEINLINE void* operator new(size_t size)
    {
        return Memory()->Allocate(size);
    }

    FORCEINLINE Image(const char* path, bool filter)
    {
        vtable = g_ImageVTable_141398948;
        static_cast<volatile Image*>(this)->color = 0;
        static_cast<volatile Image*>(this)->filtered = filter;
        size_t length = strlen(path);
        name = static_cast<char*>(Memory()->Allocate(length + 1));
        Format_14047CBE0(name, length + 1, "%s", path);
        isPic = false;
        if (FindNoCase(path, ".pic"))
            isPic = true;
        texture = -1;
        loaded = false;
        valid = true;
        volatile u32 white = 0xffffffffu;
        color = white;
        width = height = 0;
        x = y = 0;
        scaleX = scaleY = 0;
        Load_14052A150(this);
    }
};
static_assert(sizeof(Image) == 64, "");
}

// @decomp va=0x140523a00 symbol=GetImage_140523A00 status=cleaned name=CSchemeManager__GetImage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Image* GetImage_140523A00(Manager* self, const char* name, bool filter)
{
    if (!name || !strlen(name))
        return nullptr;
    Image* key = nullptr;
    AcquireSRWLockExclusive(&g_Lock_1641E6280);
    if (!Compare_1411BC620("material/", name, g_Prefix_1413233C8) ||
        !Compare_1411BC620("material\\", name, g_Prefix_1413233C8))
        name += g_Prefix_1413233C8;
    char path[256];
    Format_14047CBE0(path, sizeof(path), "%s", name);
    if (auto* extension = Find_14119E548(path, "_gen.rpak"))
        *extension = 0;
    g_Search_14D410970 = path;
    Tree* tree = &self->images;
    int index = FindIndexNode_14052D2C0(tree, &key);
    Image* result;
    if (u32(index) < u32(tree->capacity) && index <= tree->last && RBTree_Links32_14052e620(tree, index)->left != index)
        result = self->images.nodes[index].entry;
    else
    {
        Image* image = new Image(path, filter);
        Insert(tree, &image);
        result = image;
    }
    ReleaseSRWLockExclusive(&g_Lock_1641E6280);
    return result;
}
} // namespace src_m13

// --- Merged from zqsl_selectrow.cpp ---
namespace src_m14 {
namespace
{
template<unsigned offset, typename Result = void, typename... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}
extern "C" void* g_Input_14D40B3B8;
static FORCEINLINE bool Down(int key)
{
    return Call<0x90, bool>(g_Input_14D40B3B8, key);
}

struct Items
{
    int* data;
    s64 capacity, grow;
    int count;
    FORCEINLINE int Find(int item)
    {
        for (int i = 0; i < count; ++i)
            if (data[i] == item)
                return i;
        return -1;
    }
};
struct ListPanel
{
    byte reserved[0x330];
    Items rows;
    byte pad[0x30];
    int column;
    byte flags;
    byte pad2[11];
    Items selected;
    int anchor;
};
static_assert(sizeof(Items) == 32, "");
extern "C" void Toggle_1404B3780(ListPanel*, int);
}

// @decomp va=0x1404b3940 symbol=SelectRow_1404B3940 status=cleaned name=vgui__ListPanel__SelectRow subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SelectRow_1404B3940(ListPanel* self, int button, int, int, int row, int column)
{
    if (row < 0 || row >= self->rows.count)
    {
        Call<0x8F0>(self);
        return;
    }
    int item = self->rows.data[row];
    if (button == 109 && self->selected.Find(item) >= 0)
        return;
    if (self->flags & 8)
    {
        if (Down(83) || Down(84))
        {
            if (self->anchor == item && self->column == column && self->selected.count == 1)
                Call<0x8F0>(self);
            else
                Call<0x928>(self, item, column);
            return;
        }
        Call<0x928>(self, item, column);
        return;
    }
    if (!(self->flags & 16))
    {
        Call<0x910>(self, item);
        return;
    }
    else
    {
        if (Down(79) || Down(80))
        {
            int previous;
            if (self->anchor != -1)
                previous = self->rows.Find(self->anchor);
            else
                previous = row;
            _ReadWriteBarrier();
            int first, last;
            if (row < previous)
            {
                first = row;
                last = previous;
            }
            else
            {
                first = previous;
                last = row;
            }
            if (!Down(83) && !Down(84))
                Call<0x8F0>(self);
            for (int i = first; i <= last; ++i)
            {
                int id = self->rows.data[i];
                if (self->selected.Find(id) < 0)
                    Call<0x908>(self, id);
            }
            return;
        }
        if (Down(83) || Down(84))
        {
            Toggle_1404B3780(self, item);
            return;
        }
        Call<0x910>(self, item);
    }
}
} // namespace src_m14

// --- Merged from zqsl_traverse.cpp ---
namespace src_m15 {
namespace
{
template<unsigned offset, typename Result = void, typename... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}
extern "C" void* g_Surface_14D40B3B0;
extern "C" void* g_Panels_14D40B358;
extern "C" void* g_System_14D40B3B8;
extern "C" byte g_Transform_14D4108A8[];

struct Panel
{
    byte reserved[0x90];
    void* border;
    unsigned flags;
    byte reserved2[0x101 - 0x9c];
    byte mode;
    byte reserved3[6];
    byte transform;
    byte reserved4[0x204 - 0x109];
    float alpha;

    FORCEINLINE bool Test(unsigned bit) const
    {
        return (_mm_cvtsi128_si32(_mm_cvtsi32_si128(flags >> bit)) & 1) != 0;
    }

    template<unsigned slot>
    FORCEINLINE void Paint(void* handle, bool insets)
    {
        Call<0x58>(g_Surface_14D40B3B0, handle, insets);
        Call<slot>(this);
        Call<0x60>(g_Surface_14D40B3B0, handle);
    }
};
}

// @decomp va=0x1404c4130 symbol=PaintTraverse_1404C4130 status=cleaned name=vgui__Panel__PaintTraverse subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintTraverse_1404C4130(Panel* self, bool repaint, bool popup, bool allowForce)
{
    void* panel = Call<0, void*>(self);
    if (!popup && Call<0x170, bool>(g_Panels_14D40B358, panel))
    {
        Call<0x390>(g_Surface_14D40B3B0, panel);
        return;
    }
    switch (self->mode)
    {
    case 1:
        if (Call<0x240, bool>(g_System_14D40B3B8))
            return;
        break;
    case 2:
        if (!Call<0x240, bool>(g_System_14D40B3B8))
            return;
        break;
    }
    byte transform = self->transform & 16;
    if (transform)
    {
        Call<0x188>(g_Surface_14D40B3B0);
        int x, y;
        auto* panels = g_Panels_14D40B358;
        auto* getPosition = *reinterpret_cast<void***>(panels) + 12;
        reinterpret_cast<void (*)(void*, void*, int*, int*)>(*getPosition)(panels, Call<0, void*>(self), &x, &y);
        Call<0x180>(g_Surface_14D40B3B0, g_Transform_14D4108A8, x, y);
    }
    float alpha = Call<0x448, float>(g_Surface_14D40B3B0);
    Call<0x440>(g_Surface_14D40B3B0, alpha * self->alpha * (1.0f / 255.0f));
    if (!repaint && allowForce && self->Test(1))
    {
        self->flags &= ~2u;
        repaint = true;
    }
    int clip[4];
    Call<0xB0>(g_Panels_14D40B358, panel, clip, clip + 1, clip + 2, clip + 3);
    if (clip[2] <= clip[0] || clip[3] <= clip[1])
        repaint = false;
    bool first = self->border ? Call<0x50, bool>(self->border) : false;
    if (repaint)
    {
        if (first && self->Test(2))
            self->Paint<0x440>(panel, false);
        if (self->Test(3))
            self->Paint<0x430>(panel, false);
        if (self->Test(4))
            self->Paint<0x438>(panel, true);
    }
    for (void* child = Call<0x120, void*>(g_Panels_14D40B358, panel); child;
         child = Call<0x130, void*>(g_Panels_14D40B358, child))
    {
        if (Call<0x350, bool>(g_Surface_14D40B3B0, child))
            Call<0x200>(g_Panels_14D40B358, child, repaint, popup, allowForce);
    }
    if (repaint)
    {
        if (self->border && !first && self->Test(2))
            self->Paint<0x440>(panel, false);
        if (self->Test(5))
            self->Paint<0x450>(panel, false);
    }
    Call<0x440>(g_Surface_14D40B3B0, alpha);
    if (transform)
        Call<0x190>(g_Surface_14D40B3B0);
    Call<0x208>(g_Surface_14D40B3B0, panel);
}
} // namespace src_m15

// --- Merged from zqsl_uievent.cpp ---
namespace src_m16 {
namespace
{
struct KeyState
{
    byte pad[16];
    int owner;
    byte reserved[15];
    bool disabled;
    byte tail[4];
};
struct InputEvent { int type, tick, key, value, extra; };
template<unsigned offset, class Result, class... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}
extern "C" KeyState g_keys_160676EE0[];
extern "C" void* g_Client_14B37C3C0;
extern "C" void* g_Input_14D40B360;
extern "C" void* g_GameUi_141741310[];
extern "C" void* g_State_141741BA0[];
extern "C" int g_Mode_16073AE08;
extern "C" int g_Condition_14184500C;
extern "C" int g_Size_141741E78[2];
extern "C" void Execute_14020D370(int, const char*, int);
extern "C" void KeyEvent_140242970(InputEvent*, int);
extern "C" void Activate_140298070(bool);
extern "C" bool DispatchInput_1402426D0(InputEvent*, int, bool (*)(InputEvent*));
extern "C" bool Filter_140242540(InputEvent*);
extern "C" bool Filter_1402423D0(InputEvent*);
extern "C" bool Filter_1402424F0(InputEvent*);

static FORCEINLINE bool Release(InputEvent* event)
{
    int key = event->key;
    if (key == -1)
        return false;
    if ((event->type == 1 || event->type == 202 || event->type == 203) && key < 309)
        if (g_keys_160676EE0[key].owner != 6 && g_keys_160676EE0[key].owner)
            return false;
    if (event->type == 1 && g_keys_160676EE0[key].owner == 6)
    {
        g_keys_160676EE0[key].owner = 0;
        return true;
    }
    return false;
}
}

// @decomp va=0x140298120 symbol=UiEvent_140298120 status=cleaned name=UIEventDispatcher subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool UiEvent_140298120(InputEvent* event)
{
    switch (event->type)
    {
    case 0:
    case 1:
    case 2:
        KeyEvent_140242970(event, 0);
        break;
    case 202:
    case 203:
    {
        if (event->key < 107 && g_keys_160676EE0[event->key].disabled)
            break;
        alignas(16) InputEvent copy = *event;
        if (!Release(&copy) &&
            !DispatchInput_1402426D0(&copy, 5, Filter_140242540) &&
            !DispatchInput_1402426D0(&copy, 2, Filter_1402423D0))
            DispatchInput_1402426D0(&copy, 4, Filter_1402424F0);
        break;
    }
    case 3:
        if (g_Client_14B37C3C0 && Call<0x310, bool>(g_Client_14B37C3C0, event))
            break;
        if (g_Input_14D40B360)
            Call<0x670, bool>(g_Input_14D40B360, event);
        break;
    case 215:
        if (event->key == 1 && !Call<0x18, bool>(g_GameUi_141741310) &&
            g_Mode_16073AE08 >= 2 && g_Condition_14184500C == 3)
            Execute_14020D370(0, "gameui_activate", 0);
        break;
    default:
        if (g_Input_14D40B360 && Call<0x670, bool>(g_Input_14D40B360, event))
            break;
        switch (event->type)
        {
        case 100:
        case 103:
            if (Call<0x20, int>(g_State_141741BA0) == 1)
                Call<0x48, void>(g_State_141741BA0, 1);
            break;
        case 2000:
        {
            int x = event->key;
            int y = event->value;
            g_Size_141741E78[0] = x;
            g_Size_141741E78[1] = y;
            break;
        }
        case 2010:
            Activate_140298070(event->key != 0);
            break;
        }
    }
    return false;
}
} // namespace src_m16

// --- Merged from zqsp_bitmapdraw.cpp ---
namespace src_m17 {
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
extern "C" void* (*SelectObject_141296230)(void*, void*);
extern "C" int (*StretchBlt_1412961E8)(void*, int, int, int, int, void*, int, int, int, int, unsigned);

static FORCEINLINE void Blit(View* view, int x, int y, int width, int height, int srcWidth, int srcHeight, unsigned operation)
{
    u64 saved;
    _addcarry_u64(0, reinterpret_cast<u64>(view), 0, &saved);
    auto* src = view->Get();
    auto* dst = reinterpret_cast<View*>(saved)->Get();
    StretchBlt_1412961E8(dst->destination, x, y, width, height, src->source, 0, 0, srcWidth, srcHeight, operation);
}
}

// @decomp va=0x140516120 symbol=DrawBitmap_140516120 status=cleaned name=Win32Surface::DrawTexturedRect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawBitmap_140516120(Surface* self, int x, int y, int right, int bottom)
{
    if (!self->bitmap || !self->view->Get()->source)
        return;
    int width = right - x;
    int height = bottom - y;
    auto* bitmap = self->bitmap;
    auto* image = bitmap->color;
    int srcWidth = bitmap->width;
    int srcHeight = bitmap->height;
    void* old;
    if (bitmap->masked)
    {
        auto* mask = bitmap->mask;
        old = SelectObject_141296230(self->view->Get()->source, mask);
        Blit(self->view, x, y, width, height, srcWidth, srcHeight, 0x8800c6);
        SelectObject_141296230(self->view->Get()->source, image);
        Blit(self->view, x, y, width, height, srcWidth, srcHeight, 0xee0086);
    }
    else
    {
        old = SelectObject_141296230(self->view->Get()->source, image);
        Blit(self->view, x, y, width, height, srcWidth, srcHeight, 0xcc0020);
    }
    SelectObject_141296230(self->view->Get()->source, old);
}
} // namespace src_m17

// --- Merged from zqsp_checkpaint.cpp ---
namespace src_m18 {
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
struct Button
{
    void** methods;
    byte pad[0x484 - 8];
    int disabled, background;
};
struct Check
{
    void** methods;
    byte pad[0x3c0 - 8];
    int light, dark, foreground, background;
    int style;
    Button* button;
};

static FORCEINLINE void Color(int& color)
{
    Call<0x68, void>(Surface_14D40B3B0, color);
    Call<0xc0, void>(Surface_14D40B3B0, color);
}
static FORCEINLINE void Rect(int left, int top, int right, int bottom)
{
    Call<0x80, void>(Surface_14D40B3B0, left, top, right, bottom);
}
}

// @decomp va=0x14049a340 symbol=CheckPaint_14049A340 status=cleaned name=CheckImage::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CheckPaint_14049A340(Check* self)
{
    auto** methods = self->methods;
    using SetFont = void (*)(Check*, int);
    reinterpret_cast<SetFont>(methods[0xb8 / 8])(self, Call<0x138, int>(self));
    if (!self->style)
    {
        if (Call<0x1f8, bool>(self->button) && Call<0xa18, bool>(self->button))
            Call<0xd0, void>(self, self->background);
        else
            Call<0xd0, void>(self, self->button->background);
        Call<0xf0, void>(self, 0, 1, 0x67);
        Call<0xd0, void>(self, self->light);
        Call<0xf0, void>(self, 0, 1, 0x65);
        Call<0xd0, void>(self, self->dark);
        Call<0xf0, void>(self, 0, 1, 0x66);
    }
    else
    {
        int x, y, w, h;
        Call<0x60, void>(self, &x, &y);
        Call<0x10, void>(self, &w, &h);
        ++x;
        w -= 2;
        ++y;
        h -= 2;
        if (Call<0x1f8, bool>(self->button) && Call<0xa18, bool>(self->button))
            Color(self->background);
        else
        {
            Call<0x68, void>(Surface_14D40B3B0, self->button->background);
            Call<0xc0, void>(Surface_14D40B3B0, self->button->background);
        }
        Rect(x + 1, y + 1, x + w - 1, y + h - 1);
        Color(self->light);
        Rect(x + 1, y, x + w - 1, y + 1);
        Rect(x, y + 1, x + 1, y + h - 1);
        Color(self->dark);
        Rect(x + 1, y + h - 1, x + w - 1, y + h);
        Rect(x + w - 1, y + 1, x + w, y + h - 1);
    }
    if (Call<0x8f8, bool>(self->button))
    {
        if (!Call<0x1f8, bool>(self->button))
            Call<0xd0, void>(self, self->button->disabled);
        else
        {
            using SetColor = void (*)(Check*, int);
            auto** table = static_cast<volatile Check*>(self)->methods;
            reinterpret_cast<SetColor>(table[0xd0 / 8])(self, self->foreground);
        }
        Call<0xf0, void>(self, 0, 2, 0x62);
    }
}
} // namespace src_m18

// --- Merged from zqsp_controller.cpp ---
namespace src_m19 {
namespace
{
struct List
{
    void* memory;
    u64 capacity;
    void* data;
    int count;
};
struct AnimationController
{
    struct Methods
    {
        void* (*Handle)(AnimationController*);
    }* methods;
    byte base[0x27b-8];
    bool active;
    int state;
    List lists[3];
    u16 names[8];
    List sequences;
    void* target;
    int start[2], end[2];
};
struct Manager
{
    struct Methods
    {
        void* pad[30];
        void (*SetVisible)(Manager*, void*, bool);
    }* methods;
};
static_assert(offsetof(AnimationController, names)==0x2e0, "property names");
extern "C" Manager* Manager_14D40B358;
extern "C" void PanelInit_1404C1920(AnimationController*, void*, const char*);
extern "C" void Enable_1404CDFD0(AnimationController*, bool);
extern "C" byte Symbols_141F0A400[];
extern "C" u16* Intern_140480280(void*, u16*, const char*);

static FORCEINLINE void Reset(List& list)
{
    list.memory = nullptr;
    list.capacity = 0;
    list.data = nullptr;
    list.count = 0;
}
extern "C" AnimationController::Methods Methods_14136D7F8;

using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

extern "C" const char* AnimationControllerName_140484790();
static bool g_MessagesRegistered_1696CC668;
static bool g_AnimationsRegistered_1696CC650;
static bool g_VariablesRegistered_1696CC678;
}

// @decomp va=0x140484830 symbol=ConstructAnimationController_140484830 status=cleaned name=AnimationController_Ctor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE AnimationController* ConstructAnimationController_140484830(AnimationController* self, void* parent)
{
    PanelInit_1404C1920(self, parent, nullptr);
    self->methods = &Methods_14136D7F8;

    if (!g_MessagesRegistered_1696CC668)
    {
        g_MessagesRegistered_1696CC668 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "AnimationController");
        entry->className = AnimationControllerName_140484790;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC650)
    {
        g_AnimationsRegistered_1696CC650 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "AnimationController");
        entry->className = AnimationControllerName_140484790;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    union { Variables* entry; Manager* manager; };
    if (!g_VariablesRegistered_1696CC678)
    {
        g_VariablesRegistered_1696CC678 = true;
        entry = FindVariables_1404D4540(GetVariables_1404D4800(), "AnimationController");
        entry->className = AnimationControllerName_140484790;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    manager = Manager_14D40B358;
    Reset(self->lists[0]);
    Reset(self->lists[1]);
    Reset(self->lists[2]);
    Reset(self->sequences);
    self->target = nullptr;
    self->start[0] = -1;
    self->start[1] = -1;
    self->end[0] = -1;
    self->end[1] = -1;
    self->active = false;
    manager->methods->SetVisible(manager, self->methods->Handle(self), false);
    Enable_1404CDFD0(self, true);

    u16 id;
    self->names[0] = *Intern_140480280(Symbols_141F0A400, &id, "position");
    self->names[1] = *Intern_140480280(Symbols_141F0A400, &id, "size");
    self->names[2] = *Intern_140480280(Symbols_141F0A400, &id, "fgcolor");
    self->names[3] = *Intern_140480280(Symbols_141F0A400, &id, "bgcolor");
    self->names[4] = *Intern_140480280(Symbols_141F0A400, &id, "xpos");
    self->names[5] = *Intern_140480280(Symbols_141F0A400, &id, "ypos");
    self->names[6] = *Intern_140480280(Symbols_141F0A400, &id, "wide");
    self->names[7] = *Intern_140480280(Symbols_141F0A400, &id, "tall");
    self->state = 0;
    return self;
}
} // namespace src_m19

// --- Merged from zqsp_dialog.cpp ---
namespace src_m20 {
namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void* skip[8];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad[0x138 - 8];
        bool (*IsVisible)(Panel*);
        byte gap1[0x788 - 0x140];
        void (*GetContentSize)(Panel*, int&, int&);
        byte gap[0x978 - 0x790];
        void (*GetClientArea)(Panel*, int&, int&, int&, int&);
    }* methods;
    byte pad[0x3b8 - 8];
    Panel* left;
    Panel* right;
    Panel* label;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetSize(int w, int h)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE int Width(int& w, int& h) { GetSize(w, h); return w; }
    FORCEINLINE int Height(int& w, int& h) { GetSize(w, h); return h; }
};
extern "C" void Layout_1404A5900(Panel*);
}

// @decomp va=0x1404be5d0 symbol=PerformLayout_1404BE5D0 status=cleaned name=PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PerformLayout_1404BE5D0(Panel* self)
{
    // Width and height queries also write the unused axis. Keep the
    // temporary pairs separate when two calls feed the same position.
    struct Measurements
    {
        int a, b, w, currentW, currentH, rightH, leftW, h;
        int c, d, leftH, y, e, f;
    } m;
    int x, width, height;
    self->methods->GetClientArea(self, x, m.y, width, height);
    width += x;
    height += m.y;
    self->GetSize(m.w, m.h);
    self->left->GetSize(m.currentW, m.currentH);
    self->left->methods->GetContentSize(self->left, m.leftW, m.leftH);
    m.leftW += 10;
    if (m.currentW > m.leftW) m.leftW = m.currentW;
    m.leftH += 10;
    if (m.currentH > m.leftH) m.leftH = m.currentH;
    self->left->SetSize(m.leftW, m.leftH);

    int rightW = 0;
    m.rightH = 0;
    if (self->right->methods->IsVisible(self->right))
    {
        self->right->GetSize(m.currentW, m.currentH);
        self->right->methods->GetContentSize(self->right, rightW, m.rightH);
        rightW += 10;
        if (m.currentW > rightW) rightW = m.currentW;
        m.rightH += 10;
        if (m.currentH > m.rightH) m.rightH = m.currentH;
        self->right->SetSize(rightW, m.rightH);
    }

    m.w = m.w > self->label->Width(m.b, m.c) + 100 ? m.w : self->label->Width(m.a, m.d) + 100;
    int minimum = 2 * (m.leftW + rightW) + 30;
    if (m.w <= minimum) m.w = minimum;
    self->SetSize(m.w, m.h);
    self->GetSize(m.w, m.h);
    self->label->SetPos(
        x + (width / 2 - self->label->Width(m.a, m.d) / 2), m.y + 5);

    if (!self->right->methods->IsVisible(self->right))
    {
        self->left->SetPos(
            x + (width / 2 - self->left->Width(m.b, m.c) / 2),
            height - self->left->Height(m.d, m.a) - 15);
    }
    else
    {
        self->left->SetPos(
            x + (width / 4 - self->left->Width(m.b, m.e) / 2),
            height - self->left->Height(m.d, m.a) - 15);
        self->right->SetPos(
            x + (3 * width / 4 - self->left->Width(m.a, m.e) / 2),
            height - self->left->Height(m.f, m.c) - 15);
    }

    Layout_1404A5900(self);
    self->GetSize(m.w, m.h);
}
} // namespace src_m20

// --- Merged from zqsp_dropwindow.cpp ---
namespace src_m21 {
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
    void* brush;
    void* bitmap;
    byte gap[0x70 - 0x38];
    void* icon;
    byte tail[16];
};
struct Surface
{
    void** methods;
    byte pad[0x40];
    Object* root;
    void* gap;
    Object* current;
    void* unused;
    Object** windows;
    byte data[16];
    int count;
};
extern "C"
{
void* Move_14119E100(void*, const void*, size_t);
void Delete_14117FCF0(Window*, size_t);
extern int (*RevokeDragDrop_141297330)(void*);
extern s64 (*SetWindowLongPtr_141296C10)(void*, int, s64);
extern int (*SetWindowPos_141296C70)(void*, void*, int, int, int, int, u32);
extern int (*DeleteDC_141296248)(void*);
extern int (*DeleteObject_141296260)(void*);
extern int (*ReleaseDC_141296AB8)(void*, void*);
extern int (*DestroyWindow_141296C80)(void*);
}
}

// @decomp va=0x140517780 symbol=DropWindow_140517780 status=cleaned name=Surface::ReleasePanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DropWindow_140517780(Surface* self, Object* panel)
{
    int index = -1;
    for (int i = 0; i < self->count; ++i)
    {
        if (self->windows[i] == panel)
        {
            index = i;
            break;
        }
    }
    if (index != -1)
    {
        s64 remaining = self->count - index - 1;
        if (remaining > 0)
            Move_14119E100(self->windows + index, self->windows + (index + 1), remaining * sizeof(Object*));
        --self->count;
    }
    if (panel == self->current)
        self->current = self->root;
    if (!Call<0x10, Window*>(panel))
        return;
    Window* window = Call<0x10, Window*>(panel);
    RevokeDragDrop_141297330(window->hwnd);
    if (window->icon)
        Call<0x330, void>(self, panel, nullptr, nullptr, nullptr);
    Call<0x1d0, void>(self, panel, false);
    SetWindowLongPtr_141296C10(window->hwnd, -21, -1);
    SetWindowPos_141296C70(window->hwnd, reinterpret_cast<void*>(1), 0, 0, 1, 1, 0x88);
    if (window->bitmap)
        DeleteObject_141296260(window->bitmap);
    if (window->backup)
        DeleteDC_141296248(window->backup);
    if (window->display)
        ReleaseDC_141296AB8(window->hwnd, window->display);
    DeleteDC_141296248(window->dc);
    DestroyWindow_141296C80(window->hwnd);
    DeleteObject_141296260(window->brush);
    Delete_14117FCF0(window, sizeof(Window));
    Call<0x18, void>(panel, nullptr);
}
} // namespace src_m21

// --- Merged from zqsp_fontmetrics.cpp ---
namespace src_m22 {
namespace
{
struct Box { int xMin, yMin, xMax, yMax; };
struct Size { byte pad[0x1c]; int scaleX, scaleY; };
struct Slot { byte pad[0x40]; int advance; };
struct Face
{
    byte pad[0x58];
    Box bounds;
    byte gap[16];
    Slot* glyph;
    Size* size;
};
struct OS2 { byte pad[0x4c]; u16 ascent, descent; };
struct Metrics { int width, height, ascent; };
struct ABC { int left, width, advance; };

extern "C" int MulFix_140003250(int, int);
extern "C" OS2* GetTable_140002290(Face*, int);
extern "C" int LoadChar_140002A50(Face*, int, int);
extern "C" int GetGlyph_140001300(Slot*, void**);
extern "C" void GetBox_1400013F0(void*, int, Box*);
extern "C" void DoneGlyph_1400012C0(void*);

static FORCEINLINE int Floor(int value) { return (value & ~63) / 64; }
static FORCEINLINE int Ceil(int value) { return ((value + 63) & ~63) / 64; }
}

// @decomp va=0x140534400 symbol=Font_GetGlyphMetrics status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Font_GetGlyphMetrics(Face* face, int glyphIndex, int, ABC* metrics)
{
    memset(metrics, 0, sizeof(*metrics));
    if (LoadChar_140002A50(face, glyphIndex, 0))
        return;
    void* glyph;
    const int status = GetGlyph_140001300(face->glyph, &glyph);
    if (status)
        return;
    Box box;
    GetBox_1400013F0(glyph, 3, &box);
    const int left = box.xMin;
    const int width = box.xMax - left;
    metrics->left = left;
    metrics->width = width;
    metrics->advance = Ceil(face->glyph->advance);
    DoneGlyph_1400012C0(glyph);
}

// @decomp va=0x140534490 symbol=FontMetrics_140534490 status=cleaned name=GetFontMetrics subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FontMetrics_140534490(Face* face, int, int, int, Metrics* metrics, ABC* abc)
{
    int sx = face->size->scaleX;
    int sy = face->size->scaleY;
    int xMin = MulFix_140003250(face->bounds.xMin, sx);
    int xMax = MulFix_140003250(face->bounds.xMax, sx);
    int yMin = MulFix_140003250(face->bounds.yMin, sy);
    int yMax = MulFix_140003250(face->bounds.yMax, sy);
    OS2* table = GetTable_140002290(face, 2);
    if (table)
    {
        int up = table->ascent & 0x7fff;
        int down = table->descent & 0x7fff;
        if (up + down)
        {
            yMin = MulFix_140003250(-down, sy);
            yMax = MulFix_140003250(up, sy);
        }
    }
    metrics->ascent = Ceil(yMax);
    metrics->width = Ceil(xMax) - Floor(xMin);
    metrics->height = metrics->ascent - Floor(yMin);

    // Entries 1 through 255 cover the nonzero byte values.
    ++abc;
    s64 remaining = 255;
    for (int i = 1; remaining != 0; ++i, ++abc, --remaining)
    {
        memset(abc, 0, sizeof(ABC));
        if (LoadChar_140002A50(face, i, 0))
            continue;
        void* glyph;
        if (!GetGlyph_140001300(face->glyph, &glyph))
        {
            Box box;
            GetBox_1400013F0(glyph, 3, &box);
            abc->left = box.xMin;
            abc->width = box.xMax - box.xMin;
            abc->advance = Ceil(face->glyph->advance);
            DoneGlyph_1400012C0(glyph);
        }
    }
}
} // namespace src_m22

// --- Merged from zqsp_frame.cpp ---
namespace src_m23 {
namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void* skip[8];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
        void* gap[4];
        void (*SetZPos)(Manager*, void*, int);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad[0xd8 - 8];
        bool (*IsProportional)(Panel*);
        byte pad1[0x138 - 0xe0];
        bool (*IsVisible)(Panel*);
        byte pad2[0x208 - 0x140];
        void (*MoveToFront)(Panel*);
        byte pad3[0x918 - 0x210];
        int (*Edge)(Panel*);
        int (*Corner)(Panel*);
        int (*Grip)(Panel*);
        int (*TitleHeight)(Panel*);
    }* methods;
    byte pad[0x300 - 8];
    Panel* top;
    Panel* bottom;
    Panel* left;
    Panel* right;
    Panel* topLeft;
    Panel* topRight;
    Panel* bottomLeft;
    Panel* bottomRight;
    Panel* title;
    Panel* minimize;
    Panel* maximize;
    Panel* restore;
    Panel* close;
    Panel* menu;
    byte gap[0x39d - 0x370];
    byte flags;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetSize(int w, int h)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void SetZPos(int z)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetZPos(m, methods->GetHandle(this), z);
    }
    FORCEINLINE void Front() { methods->MoveToFront(this); }
    FORCEINLINE bool Visible() { return methods->IsVisible(this); }
    FORCEINLINE int TitleHeight() { return methods->TitleHeight(this); }
};
struct Surface
{
    struct Methods
    {
        void* pad[53];
        void (*GetScreenSize)(Surface*, int&, int&);
        byte gap[0x3b0 - 0x1b0];
        void (*GetProportionalBase)(Surface*, int&, int&);
    }* methods;
};
extern "C" Surface* Surface_14D40B3B0;
extern "C" void Layout_14049EBC0(Panel*);
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
extern "C" void UpdateButton_1404A5340(Panel*, Panel*);
}

// @decomp va=0x1404a5900 symbol=Layout_1404A5900 status=cleaned name=Frame_PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Layout_1404A5900(Panel* self)
{
    Layout_14049EBC0(self);
    int w, h;
    self->GetSize(w, h);
    int edge = self->methods->Edge(self);
    int corner = self->methods->Corner(self);
    int span = 2 * corner;
    int grip = self->methods->Grip(self);
    SetBounds_1404C3930(self->top, corner, 0, w - span, edge);
    SetBounds_1404C3930(self->left, 0, corner, edge, h - span);
    SetBounds_1404C3930(self->topLeft, 0, 0, corner, corner);
    SetBounds_1404C3930(self->topRight, w - corner, 0, corner, corner);
    SetBounds_1404C3930(self->bottomLeft, 0, h - corner, corner, corner);
    SetBounds_1404C3930(self->bottom, corner, h - edge, w - grip - corner, edge);
    SetBounds_1404C3930(self->right, w - edge, corner, edge, h - grip - corner);
    SetBounds_1404C3930(self->bottomRight, w - grip, h - grip, grip, grip);

    self->title->SetSize(w - 10, self->TitleHeight());
    self->title->SetZPos(-1);
    self->top->Front();
    self->bottom->Front();
    self->left->Front();
    self->right->Front();
    self->topLeft->Front();
    self->topRight->Front();
    self->bottomLeft->Front();
    self->bottomRight->Front();
    self->maximize->Front();
    self->menu->Front();
    self->minimize->Front();
    self->restore->Front();

    int menuH = self->TitleHeight() - 5;
    int menuW = self->TitleHeight() - 5;
    SetBounds_1404C3930(self->menu, 7, 8, menuW, menuH);

    float scale = 1.0f;
    if (self->methods->IsProportional(self))
    {
        int sw, sh, bw, bh;
        Surface_14D40B3B0->methods->GetScreenSize(Surface_14D40B3B0, sw, sh);
        Surface_14D40B3B0->methods->GetProportionalBase(Surface_14D40B3B0, bw, bh);
        scale = float(sh) / float(bh);
    }

    int step = int(20.0f * scale);
    int offset = step;
    int y = int(8.0f * scale);
    if (self->flags & 8) y = int(3.0f * scale);
    int margin = int(5.0f * scale);
    if (self->close->Visible())
    {
        self->close->SetPos(w - margin - offset, y);
        offset += step;
        UpdateButton_1404A5340(self, self->close);
        self->close->SetZPos(1);
    }
    if (self->restore->Visible())
    {
        self->restore->SetPos(w - margin - offset, y);
        offset += step;
        UpdateButton_1404A5340(self, self->restore);
    }
    if (self->maximize->Visible())
    {
        self->maximize->SetPos(w - margin - offset, y);
        offset += step;
        UpdateButton_1404A5340(self, self->maximize);
    }
    if (self->minimize->Visible())
    {
        self->minimize->SetPos(w - margin - offset, y);
        UpdateButton_1404A5340(self, self->minimize);
    }
}
} // namespace src_m23
