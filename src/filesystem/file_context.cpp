// Source Engine filesystem: initializes per-operation file context state.
#include "tier0/platform.h"

struct FileSource
{
    u8 reserved[0x9fcb8];
    int version;
};

struct FileContext
{
    struct Frame
    {
        int start, end, position;
        void* data;
        FORCEINLINE Frame() : start(0), end(0), position(0), data(nullptr) {}
    };

    FileSource* source;
    void* context;
    bool active;
    int state, version, depth;
    char name[256], path[256], directory[256];
    Frame stack[32];

    FORCEINLINE FileContext(FileSource* owner, void* user, void* data)
    {
        state = 0;
        depth = 0;
        version = 0;
        name[0] = directory[0] = path[0] = 0;
        active = false;
        source = owner;
        context = user;
        version = owner->version;
        depth = 0;
        active = true;
        stack[depth].start = 0;
        stack[depth].end = 0;
        stack[depth].position = 0;
        stack[depth].data = data;
    }
};

#include <new>
// @decomp va=0x140361a30 symbol=InitFileContext_140361A30 status=cleaned name=InitFileContext subsys=files_and_rpak
extern "C" DECOMP_NOINLINE FileContext* InitFileContext_140361A30(FileContext* ptr, FileSource* owner, void* user, void* data)
{
    return new (ptr) FileContext(owner, user, data);
}
