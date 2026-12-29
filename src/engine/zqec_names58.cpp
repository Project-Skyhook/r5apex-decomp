#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct Buffer
{
    byte* data;
    s64 capacity, grow, get, put;
    byte error, flags;
    int tab;
    s64 maximum, offset;
    void (*read)();
    bool (*write)(Buffer*, int);
    unsigned state : 2;
};
struct FS
{
    struct Methods
    {
        void* pad[14];
        bool (*Read)(FS*, const char*, const char*, Buffer*, size_t, size_t, void*);
    }* methods;
};
struct Manager { void* pad; FS fs; };
struct Memory
{
    struct Methods
    {
        void* pad[5];
        void (*Free)(Memory*, void*);
    }* methods;
};
struct String
{
    char* data;
    s64 capacity, grow, length;
};
struct Message
{
    void* vtable;
    byte flags;
    char text[256];
    size_t length;
};
struct Node { int left, right, parent, color; String key; };
struct Tree
{
    bool (*less)(const String*, const String*);
    Node* nodes;
    s64 capacity, grow;
    int root;
};
extern "C"
{
extern Manager* g_Manager_14D40B390;
extern Memory* g_Memory_14D40B538;
void Read_1401F9930();
bool Write_14047F000(Buffer*, int);
Memory* Init_140462930();
s64 Next_14047E8C0(Buffer*, byte*, char*, s64);
void NormalizeCase_1411C1878(char*);
Message* StudioLog_CtorFormat(Message*, const char*, ...);
void Set_14047FA30(String*, const char*, size_t);
Node* Get_14026B570(Tree*, int);
void Insert_140269840(Tree*, String*);
}
template <class T> static FORCEINLINE void Free(T*& data)
{
    if (data)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = Init_140462930();
        g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, data);
    }
}
}

// @decomp va=0x14044d550 symbol=LoadNames_14044D550 status=cleaned name=sub_14044d550 subsys=engine_core
extern "C" DECOMP_NOINLINE void LoadNames_14044D550(Tree* self, const char* path)
{
    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.error = 0;
    buffer.flags = 1;
    buffer.get = 0;
    buffer.put = 0;
    buffer.tab = 0;
    buffer.offset = 0;
    buffer.maximum = 0;
    buffer.read = Read_1401F9930;
    buffer.write = Write_14047F000;
    buffer.state = 0;
    if (g_Manager_14D40B390->fs.methods->Read(&g_Manager_14D40B390->fs, path, "GAME", &buffer, 0, 0, nullptr))
    {
        byte breaks[256] = {};
        char name[260];
        while (Next_14047E8C0(&buffer, breaks, name, sizeof(name)) > 0)
        {
            NormalizeCase_1411C1878(name);
            for (char* ptr = name; *ptr; ++ptr)
                if (*ptr == '/' || *ptr == '\\')
                    *ptr = '/';
            String key;
            key.data = nullptr;
            key.capacity = 0;
            key.grow = 0;
            key.length = 0;
            if (*name == '"')
                Set_14047FA30(&key, name, strlen(name) + 1);
            else
            {
                Message message;
                const char* quoted = StudioLog_CtorFormat(&message, "\"%s\"", name)->text;
                Set_14047FA30(&key, quoted, quoted ? strlen(quoted) + 1 : 0);
            }
            int index = self->root;
            while (index != -1)
            {
                if (self->less(&key, &self->nodes[index].key))
                    index = Get_14026B570(self, index)->left;
                else if (self->less(&self->nodes[index].key, &key))
                    index = Get_14026B570(self, index)->right;
                else
                    break;
            }
            if (index == -1)
                Insert_140269840(self, &key);
            key.length = 0;
            if (key.grow >= 0)
                Free(key.data);
        }
    }
    if (buffer.grow >= 0)
        Free(buffer.data);
}
