#include "tier0/pointer_bits.h"

namespace
{
struct ConCmdBaseVtbl { u8 pad00[0x30]; const char* (*GetName)(void*); u8 pad38[0x18]; bool (*IsRegistered)(void*); };
struct ConCmdBase { ConCmdBaseVtbl* vtbl; ConCmdBase* next; u8 registered; };
struct HashCmdNode { u32 hash; u32 pad04; ConCmdBase* cmd; u8 pad10[0x08]; HashCmdNode* next; };
struct CVarUnregObj { u8 pad00[0x50]; ConCmdBase* listHead; HashCmdNode** buckets; u8 pad60[0x18]; u8 hashList[0x28]; HashCmdNode* freeHead; };
extern "C" u32 HashStringCaseless(const char* s);
extern "C" void PhysList_Unlink_59a610_w3e(void* list, HashCmdNode* node);
}

// @decomp va=0x1405981f0 symbol=CCvar_UnregisterConCommand status=cleaned name=CCvar::UnregisterConCommand subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_UnregisterConCommand(CVarUnregObj* self, ConCmdBase* cmd)
{
    if (!cmd->vtbl->IsRegistered(cmd))
        return;
    cmd->registered = 0;
    ConCmdBase* prev = nullptr;
    for (ConCmdBase* cur = self->listHead; cur; cur = cur->next)
    {
        if (cur == cmd)
        {
            if (!prev)
                self->listHead = cur->next;
            else
                prev->next = cur->next;
            cur->next = nullptr;
            u32 h = HashStringCaseless(cur->vtbl->GetName(cur));
            HashCmdNode* node = self->buckets[h & 255u];
            while (node)
            {
                if (node->hash == h && node->cmd == cur)
                    goto found;
                node = node->next;
            }
            // A registered command must have a corresponding hash entry.
            node = reinterpret_cast<HashCmdNode*>(-1);
        found:
            _ReadBarrier();
            HashCmdNode** slot = &self->buckets[static_cast<u8>(node->hash)];
            if (*slot == node)
                *slot = node->next;
            else
                PhysList_Unlink_59a610_w3e(PointerOps::ThroughSimd(self->hashList), node);
            PhysList_Unlink_59a610_w3e(self->hashList, node);
            node->next = self->freeHead;
            self->freeHead = node;
            return;
        }
        prev = cur;
    }
}
