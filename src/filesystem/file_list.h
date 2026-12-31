#pragma once
#include "tier0/platform.h"

namespace FileSystemList
{
struct Node
{
    void* object;
    u16 prev, next;
};

struct FileList
{
    Node* nodes;
    u16 capacity;
    u8 reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};

static_assert(sizeof(Node) == 16, "File list node stride");
static_assert(offsetof(FileList, head) == 0x18, "File list head offset");

extern "C" FileList g_FileList_141877440;
extern "C" void FileList_Unlink_393790(void*, u16);
extern "C" u16 UtlLinkedList16_AllocGlobal_141877440();
}
