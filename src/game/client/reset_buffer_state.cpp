#include <cstring>
#include <cstdint>

namespace {
struct Buffer {
    void* memory;
    int64_t capacity;
    int64_t growSize;
    int64_t cursor;
    void* data;
    unsigned char flags;
    int64_t limit;
    int64_t offset;
    void (*overflow)(Buffer*, int64_t);
};
struct BufferState {
    bool active, dirty, enabled, pending;
    int span[2];
    int index;
    void* context;
    char pad18[8];
    Buffer buffer;
    char pad68[16];
    bool ready;
    char pad79[255];
    int handle;
};
extern "C" void BufferInit_14037DBB0(Buffer*);
}

// @decomp va=0x140746510 symbol=ResetBufferState_140746510 status=cleaned subsys=client_entities
extern "C" void ResetBufferState_140746510(BufferState* self)
{
    self->enabled = true;
    self->pending = false;
    std::memset(self->span, 0, sizeof(self->span));
    self->context = nullptr;
    self->dirty = false;
    self->ready = false;
    self->index = 0;
    self->handle = -1;
    Buffer* sub = &self->buffer;
    if (self->buffer.data) {
        sub->cursor = 0;
        if (sub->limit < 0) {
            sub->flags |= 2;
            return;
        }
        sub->flags &= ~2;
        if (sub->offset > 0 || sub->capacity + sub->offset <= 0)
            sub->overflow(sub, -1);
    } else {
        BufferInit_14037DBB0(sub);
    }
}
