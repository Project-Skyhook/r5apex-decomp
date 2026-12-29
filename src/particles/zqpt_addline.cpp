// @decomp-ltcg
// Inserts or replaces a Squirrel debugger line breakpoint and sends an XML acknowledgement.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct String
{
    union { char local[16]; char* heap; };
    size_t size, capacity;
    const char* Text() const { return capacity >= 16 ? heap : local; }
};
struct Breakpoint
{
    int line;
    String file;
    String expression;
};
struct Tree
{
    void* head;
    size_t count;
};
struct Server
{
    byte pad[0xa0c];
    int depth;
    byte padA10[0x28];
    Tree points;
    byte padA48[0xf14 - 0xa48];
    char buffer[1024];
    unsigned used;
};
extern "C" char g_Text_16A303CF0[];
extern "C" int Format_1401DBD00(char*, const char*, ...);
extern "C" void Refresh_140B28870(Server*);
extern "C" const char g_CRLF_141334918[3];
extern "C" void** Find_140B29AD0(Tree*, void**, const void*);
extern "C" void** Erase_140B29BB0(Tree*, void**, void*);
struct InsertResult { void* item; bool added; };
// The insertion policy is passed by value and has no data members.
struct InsertTag {};
struct Node
{
    Node* left;
    Node* parent;
    Node* right;
    byte color, nil;
    Breakpoint point;
};
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" Node** InsertNode_140B2AE90(Tree*, Node**, bool, Node*, const Breakpoint*, InsertTag);

static FORCEINLINE bool Less(const Breakpoint& a, const Breakpoint& b)
{
    if (a.line < b.line)
        return true;
    return a.line == b.line && Compare_140466D30(a.file.Text(), b.file.Text()) < 0;
}

static DECOMP_NOINLINE InsertResult* Insert_140B2A760(Tree* tree, InsertResult* result, InsertTag,
                                                     const Breakpoint* point, InsertTag tag)
{
    Node* head = static_cast<Node*>(tree->head);
    Node* parent = head;
    Node* node = head->parent;
    bool left = true;
    while (!node->nil)
    {
        parent = node;
        left = Less(*point, node->point);
        node = left ? node->left : node->right;
    }
    Node* before = parent;
    if (left && parent != head->left)
    {
        if (parent->nil)
            before = parent->right;
        else if (!parent->left->nil)
        {
            before = parent->left;
            while (!before->right->nil)
                before = before->right;
        }
        else
        {
            while (!before->parent->nil && before == before->parent->left)
                before = before->parent;
            if (!before->nil)
                before = before->parent;
        }
    }
    if ((left && parent == head->left) || Less(before->point, *point))
    {
        Node* inserted;
        result->item = *InsertNode_140B2AE90(tree, &inserted, left, parent, point, tag);
        result->added = true;
    }
    else
    {
        result->item = before;
        result->added = false;
    }
    return result;
}

extern "C" bool SQDbgServer_BlockingSend(Server*, const char*, int);
extern "C" void StartElement_140B29370(Server*, const char*);
extern "C" void SetAttribute_140B294A0(Server*, const char*, const char*);
extern "C" void SQDbgServer_EndElem_140B296E0(Server*, const char*);

static FORCEINLINE bool Flush(Server* self)
{
    if (self->used)
    {
        if (!SQDbgServer_BlockingSend(self, self->buffer, self->used))
            return false;
        self->used = 0;
    }
    return true;
}

template<size_t N>
static FORCEINLINE void Write(Server* self, const char (&text)[N])
{
    const unsigned length = N - 1;
    if (self->used + length > sizeof(self->buffer))
    {
        if (!Flush(self))
            return;
        if (self->used + length > sizeof(self->buffer))
        {
            SQDbgServer_BlockingSend(self, text, length);
            return;
        }
    }
    memcpy(self->buffer + self->used, text, length);
    self->used += length;
}
}


// @decomp va=0x140b27e60 symbol=AddLineBreakpoint_140B27E60 status=cleaned name=AddLineBreakpoint subsys=particles
extern "C" DECOMP_NOINLINE void AddLineBreakpoint_140B27E60(Server* self, const Breakpoint* key)
{
    {
        void* item;
        Find_140B29AD0(&self->points, &item, key);
        if (item != self->points.head)
            Erase_140B29BB0(&self->points, &item, item);
    }
    {
        InsertResult result;
        InsertTag tag;
        Insert_140B2A760(&self->points, &result, tag, key, tag);
    }
    self->depth = -1;
    Write(self, "<?xml version='1.0' encoding='utf-8'?>");
    StartElement_140B29370(self, "addbreakpoint");
    Format_1401DBD00(g_Text_16A303CF0, "%d", key->line);
    SetAttribute_140B294A0(self, "line", g_Text_16A303CF0);
    SetAttribute_140B294A0(self, "src", key->file.Text());
    SetAttribute_140B294A0(self, "expr", key->expression.Text());
    SQDbgServer_EndElem_140B296E0(self, "addbreakpoint");
    Write(self, g_CRLF_141334918);
    Flush(self);
    Refresh_140B28870(self);
}
