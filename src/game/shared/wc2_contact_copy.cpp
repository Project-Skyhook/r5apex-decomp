// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: CopyValidContacts implementation.

#include "tier0/platform.h"
#include <cmath>

namespace
{
struct StoredContact
{
    u8 pad_00[0x10];
    f32 position[3];
    f32 normal[3];
    f32 depth;
    u8 pad_2c[0x14];
    bool valid;
    u8 pad_41[0x4f];
};

struct ContactWorkspace
{
    u8 pad_00[0x1480];
    const StoredContact* contacts;
    s32 count;
};

struct ContactRecord
{
    f32 position[4];
    f32 normal[4];
    f32 depth;
};
}

// @decomp va=0x140a91430 symbol=CopyValidContacts_140A91430 status=cleaned name=CopyValidContacts subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CopyValidContacts_140A91430(
    const ContactWorkspace* workspace, u8* output, s32 stride)
{
    s32 count = workspace->count;
    if (count > 12)
        count = 12;
    s32 invalidCount = 0;
    for (s32 i = 0; i < count; ++i)
    {
        const auto& entry = workspace->contacts[i];
        if (!entry.valid)
        {
            ++invalidCount;
        }
        else
        {
            auto* contact = reinterpret_cast<ContactRecord*>(output);
            contact->position[0] = entry.position[0];
            contact->position[1] = entry.position[1];
            contact->position[2] = entry.position[2];
            contact->normal[0] = entry.normal[0];
            contact->normal[1] = entry.normal[1];
            contact->normal[2] = entry.normal[2];
            contact->depth = static_cast<f32>(std::fabs(static_cast<double>(entry.depth)));
            output += stride;
        }
    }
    return count - invalidCount;
}
