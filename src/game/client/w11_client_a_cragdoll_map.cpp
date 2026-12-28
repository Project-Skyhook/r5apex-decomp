// @decomp-flags /GA
// @decomp-remove-flags /GT
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace CRagdollMap_W11ClientA
{
struct FieldBinding { u64 first, second; int index; };
static FORCEINLINE FieldBinding MakeBinding(bool initial = false)
{
    if (initial) _ReadWriteBarrier();
    FieldBinding value; value.first = 0; value.second = 0; value.index = -1; return value;
}
struct __declspec(align(16)) TypeDesc
{
    s32 fieldType; const char* fieldName; s32 fieldOffset; u16 fieldSize; s32 flags;
    const char* externalName; void* pSaveOps; FieldBinding binding; void* embedded;
    s32 fieldSizeInBytes; u8 packed; s32 alignment; u64 operations; int reserved1;
    float tolerance; int reserved2, reserved3; u16 tag;
    TypeDesc() : binding(MakeBinding(true)), embedded(nullptr), fieldSizeInBytes(0), packed(0),
        alignment(-1), operations(0), reserved1(0), tolerance(0), reserved2(0), reserved3(0), tag(0) {}
    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map)
    { memset(&fieldSizeInBytes, 0, sizeof(TypeDesc) - offsetof(TypeDesc, fieldSizeInBytes)); }
    TypeDesc(int type, const char* name, int offset, u16 count, int options, const char* ext, int bytes, int align, float error)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(ext), pSaveOps(nullptr), binding(MakeBinding()), embedded(nullptr),
          fieldSizeInBytes(bytes), packed(0), alignment(align), operations(0), reserved1(0),
          tolerance(error), reserved2(0), reserved3(0), tag(0) {}
    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, int align, float error = 0)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(0), alignment(align), operations(0), reserved1(0),
          tolerance(error), reserved2(0), reserved3(0), tag(0) {}
};
struct DataMap { TypeDesc* dataDesc; s32 dataNumFields; u8 pad[0x1c]; DataMap* baseMap; };
extern "C" void* InitRagdollDesc_1405A8190(void* dst, const char* name);
struct RagdollDesc { u8 data[0x30]; RagdollDesc(const char* name) { InitRagdollDesc_1405A8190(this, name); } ~RagdollDesc(); };
extern "C" DataMap g_DataMap_141721BB0;
} using namespace CRagdollMap_W11ClientA;

// @decomp va=0x14073de30 symbol=PredMapInit_14073DE30 status=matched name=sub_14073de30 subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_14073DE30()
{
    static RagdollDesc s_desc("CRagdoll");
    (void)&s_desc;
    g_DataMap_141721BB0.baseMap = nullptr;
    static TypeDesc fields[] = {
        {},
        { 5, "m_ragdoll.boneIndex", 0x508, 32, 0x2, nullptr, 128, 4 },
        { 5, "m_ragdoll.listCount", 0x0, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_ragdoll.allowStretch", 0x4, 1, 0x2, nullptr, 1, 1 },
        { 3, "m_ragdoll.list[0 + 0].originParentSpace", 0x8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 0].pObject", 0x18, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 0].pConstraint", 0x20, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 0].parentIndex", 0x28, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 1].originParentSpace", 0x30, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 1].pObject", 0x40, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 1].pConstraint", 0x48, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 1].parentIndex", 0x50, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 2].originParentSpace", 0x58, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 2].pObject", 0x68, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 2].pConstraint", 0x70, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 2].parentIndex", 0x78, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 3].originParentSpace", 0x80, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 3].pObject", 0x90, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 3].pConstraint", 0x98, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 3].parentIndex", 0xa0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 4].originParentSpace", 0xa8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 4].pObject", 0xb8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 4].pConstraint", 0xc0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 4].parentIndex", 0xc8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 5].originParentSpace", 0xd0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 5].pObject", 0xe0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 5].pConstraint", 0xe8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 5].parentIndex", 0xf0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 6].originParentSpace", 0xf8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 6].pObject", 0x108, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 6].pConstraint", 0x110, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 6].parentIndex", 0x118, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 7].originParentSpace", 0x120, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 7].pObject", 0x130, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 7].pConstraint", 0x138, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 7].parentIndex", 0x140, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 0].originParentSpace", 0x148, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 0].pObject", 0x158, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 0].pConstraint", 0x160, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 0].parentIndex", 0x168, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 1].originParentSpace", 0x170, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 1].pObject", 0x180, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 1].pConstraint", 0x188, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 1].parentIndex", 0x190, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 2].originParentSpace", 0x198, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 2].pObject", 0x1a8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 2].pConstraint", 0x1b0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 2].parentIndex", 0x1b8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 3].originParentSpace", 0x1c0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 3].pObject", 0x1d0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 3].pConstraint", 0x1d8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 3].parentIndex", 0x1e0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 4].originParentSpace", 0x1e8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 4].pObject", 0x1f8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 4].pConstraint", 0x200, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 4].parentIndex", 0x208, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 5].originParentSpace", 0x210, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 5].pObject", 0x220, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 5].pConstraint", 0x228, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 5].parentIndex", 0x230, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 6].originParentSpace", 0x238, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 6].pObject", 0x248, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 6].pConstraint", 0x250, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 6].parentIndex", 0x258, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 7].originParentSpace", 0x260, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 7].pObject", 0x270, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 7].pConstraint", 0x278, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 7].parentIndex", 0x280, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 0].originParentSpace", 0x288, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 0].pObject", 0x298, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 0].pConstraint", 0x2a0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 0].parentIndex", 0x2a8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 1].originParentSpace", 0x2b0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 1].pObject", 0x2c0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 1].pConstraint", 0x2c8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 1].parentIndex", 0x2d0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 2].originParentSpace", 0x2d8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 2].pObject", 0x2e8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 2].pConstraint", 0x2f0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 2].parentIndex", 0x2f8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 3].originParentSpace", 0x300, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 3].pObject", 0x310, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 3].pConstraint", 0x318, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 3].parentIndex", 0x320, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 4].originParentSpace", 0x328, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 4].pObject", 0x338, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 4].pConstraint", 0x340, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 4].parentIndex", 0x348, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 5].originParentSpace", 0x350, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 5].pObject", 0x360, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 5].pConstraint", 0x368, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 5].parentIndex", 0x370, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 6].originParentSpace", 0x378, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 6].pObject", 0x388, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 6].pConstraint", 0x390, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 6].parentIndex", 0x398, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 7].originParentSpace", 0x3a0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 7].pObject", 0x3b0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 7].pConstraint", 0x3b8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 7].parentIndex", 0x3c0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 0].originParentSpace", 0x3c8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 0].pObject", 0x3d8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 0].pConstraint", 0x3e0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 0].parentIndex", 0x3e8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 1].originParentSpace", 0x3f0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 1].pObject", 0x400, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 1].pConstraint", 0x408, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 1].parentIndex", 0x410, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 2].originParentSpace", 0x418, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 2].pObject", 0x428, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 2].pConstraint", 0x430, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 2].parentIndex", 0x438, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 3].originParentSpace", 0x440, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 3].pObject", 0x450, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 3].pConstraint", 0x458, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 3].parentIndex", 0x460, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 4].originParentSpace", 0x468, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 4].pObject", 0x478, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 4].pConstraint", 0x480, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 4].parentIndex", 0x488, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 5].originParentSpace", 0x490, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 5].pObject", 0x4a0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 5].pConstraint", 0x4a8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 5].parentIndex", 0x4b0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 6].originParentSpace", 0x4b8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 6].pObject", 0x4c8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 6].pConstraint", 0x4d0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 6].parentIndex", 0x4d8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 7].originParentSpace", 0x4e0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 7].pObject", 0x4f0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 7].pConstraint", 0x4f8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 7].parentIndex", 0x500, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_141721BB0.dataNumFields = 131;
    g_DataMap_141721BB0.dataDesc = fields + 1;
    return &g_DataMap_141721BB0;
}
