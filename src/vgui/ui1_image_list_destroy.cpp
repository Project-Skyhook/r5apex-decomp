// Source Engine vgui: DeleteImageList implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct Image
{
    struct Methods
    {
        void* slots[6];
        void (*Release)(Image*, unsigned);
    }* methods;
};

struct ImageList
{
    BufferCleanup::Buffer storage;
    int count;
    byte reserved[4];
    bool ownsImages;
};

extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404afbb0 symbol=DeleteImageList_1404AFBB0 status=cleaned name=DeleteImageList subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ImageList* DeleteImageList_1404AFBB0(ImageList* list)
{
    if (list->ownsImages)
    {
        for (int i = 1; i < list->count; ++i)
        {
            auto image = static_cast<Image**>(list->storage.data)[i];
            if (image)
                image->methods->Release(image, 1);
        }
    }

    list->count = 0;
    BufferCleanup::Purge(list->storage);
    BufferCleanup::Purge(list->storage);
    Delete_14117FCF0(list, sizeof(*list));
    return list;
}

