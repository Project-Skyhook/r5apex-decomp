#include <string.h>
#include "tier0/platform.h"

namespace
{
struct IMeshVtbl {
    void* pad0[83];
    void* (*LockVertexBuffer)(void* self, s32 count, void* desc, s32 flags); // +0x298
    void* pad84[1];
    void (*UnlockVertexBuffer)(void* self, s32 count);              // +0x2a8
    void* (*LockIndexBuffer)(void* self, s32 count, void* desc);    // +0x2b0
    void* pad87[1];
    void (*UnlockIndexBuffer)(void* self, s32 count);               // +0x2c0
    void (*Draw)(void* self, void* vdesc, void* idesc);             // +0x2c8
};
struct IMesh { IMeshVtbl* vtbl; };

struct FontBatchObj {
    u8 pad0[0x08];
    IMesh* mesh;             // +0x08
    u8 pad10[0x08];
    s32 vertCount;           // +0x18
    s32 polyCount;           // +0x1c
    s32 triCount;            // +0x20
    u8 pad24[0x200];
    u8 polySizes[0xb4];      // +0x224
    void* verts;             // +0x2d8
};

struct MeshDescV {
    u64 fmt;                 // +0x00
    u64 stride;              // +0x08
    u64 unused;              // +0x10
};
struct MeshDescI {
    volatile u64 buffer;         // +0x00
    byte offset[4];          // +0x08
};

extern "C" void* memmove_14119e100(void*, const void*, size_t);
}

// @decomp va=0x14053fec0 symbol=FontBatch_Flush status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FontBatch_Flush(FontBatchObj* self)
{
    MeshDescV vdesc;
    vdesc.fmt = 0x2000011ULL;
    vdesc.stride = 0x18ULL;
    vdesc.unused = 0;

    void* vb = self->mesh->vtbl->LockVertexBuffer(self->mesh, self->vertCount, &vdesc, 9);
    if (vb) {
        MeshDescI idesc;
        idesc.buffer = 0;
        memset(idesc.offset, 0, sizeof(idesc.offset));
        u16* ib = (u16*)self->mesh->vtbl->LockIndexBuffer(self->mesh, self->triCount * 3, &idesc);
        if (ib) {
            memmove_14119e100(vb, self->verts, (size_t)(u32)self->vertCount * 0x18);
            u32 baseVert = 0;
            for (u32 p = 0; p != (u32)self->polyCount; p++) {
                u32 n = self->polySizes[p];
                for (u32 j = 0; j != n - 2; j++) {
                    ib[0] = (u16)baseVert;
                    ib[1] = (u16)(baseVert + j + 1);
                    ib[2] = (u16)(baseVert + j + 2);
                    ib += 3;
                }
                baseVert += n;
            }
            self->mesh->vtbl->UnlockIndexBuffer(self->mesh, self->triCount * 3);
            self->mesh->vtbl->UnlockVertexBuffer(self->mesh, self->vertCount);
            self->mesh->vtbl->Draw(self->mesh, &vdesc, &idesc);
        } else {
            self->mesh->vtbl->UnlockVertexBuffer(self->mesh, 0);
        }
    }
    self->vertCount = 0;
    self->polyCount = 0;
    self->triCount = 0;
}
