// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct ContactBody
{
    struct Methods
    {
        void* reserved;
        bool (*IsStatic)(ContactBody*);
        void* reserved2[12];
        void* (*GetOwner)(ContactBody*);
    }* methods;
};
struct ContactPair
{
    ContactBody* objects[2];
    int keys[2];
    byte reserved[4];
    float deltaTime;
    float collisionSpeed;
};
struct ContactList;
extern "C" ContactList g_Contacts_141809C40;
extern "C" void UpdateContact_1407372E0(ContactList*, void*, int, void*, void*, ContactBody*, int, int, float, float);
}

static DECOMP_NOINLINE void RecordClientContact_140737E50(void*, int index, const ContactPair* pair)
{
    auto* body = pair->objects[index];
    if (!body || body->methods->IsStatic(body))
        return;
    const int first = pair->keys[index];
    void* owner = body->methods->GetOwner(body);
    if (!owner || first < 0)
        return;
    const int second = pair->keys[index == 0];
    UpdateContact_1407372E0(&g_Contacts_141809C40, owner, 0, nullptr, nullptr, body, first, second, 1.0f, pair->collisionSpeed);
}

struct CollisionEventSys
{
    u8 m_pad00[0xA8];
    s32 m_nDepth; // +0xA8
};

extern "C" const float g_MinInterval_1415BB424;
extern "C" const float g_MinSpeed_1415BC028;
// @decomp va=0x140737f00 symbol=CClientCollisionEvent_PostCollision_140737F00 status=cleaned name=CClientCollisionEvent::PostCollision subsys=client_entities
extern "C" DECOMP_NOINLINE void CClientCollisionEvent_PostCollision_140737F00(CollisionEventSys* self, const ContactPair* pair)
{
    ++self->m_nDepth;
    if (pair->deltaTime > g_MinInterval_1415BB424 && pair->collisionSpeed > g_MinSpeed_1415BC028)
    {
        RecordClientContact_140737E50(self, 0, pair);
        RecordClientContact_140737E50(self, 1, pair);
    }
    --self->m_nDepth;
}
