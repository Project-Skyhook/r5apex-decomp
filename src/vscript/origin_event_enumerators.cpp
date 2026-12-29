// @decomp-flags /EHsc /fp:precise
// Origin event enumerator DataConvert specializations.

#include "tier0/platform.h"

// Origin SDK EventEnumerator<EventT, ItemT, HandlerT>::ConvertData instantiations


namespace lsx
{
    struct AchievementSetsT { u8 _pad[0x18]; };
    struct BlockListUpdatedT { u8 _pad[0x01]; };
    struct BroadcastEventT { u8 _pad[0x04]; };
    struct ChatMessageEventT { u8 _pad[0x68]; };
    struct ChatStateUpdateEventT { u8 _pad[0x10]; };
    struct ChunkStatusT { u8 _pad[0x68]; };
    struct CoreContentUpdatedT { u8 _pad[0x18]; };
    struct CurrentUserPresenceEventT { u8 _pad[0x110]; };
    struct GameMessageEventT { u8 _pad[0x40]; };
    struct GetPresenceResponseT { u8 _pad[0x110]; };
    struct GroupEnterEventT { u8 _pad[0x50]; };
    struct GroupEventT { u8 _pad[0x18]; };
    struct GroupInviteEventT { u8 _pad[0x50]; };
    struct GroupLeaveEventT { u8 _pad[0x20]; };
    struct IGOEventT { u8 _pad[0x04]; };
    struct IGOUnavailableT { u8 _pad[0x04]; };
    struct LoginT { u8 _pad[0x01]; };
    struct MinimizeRequestT { u8 _pad[0x01]; };
    struct MultiplayerInvitePendingT { u8 _pad[0x68]; };
    struct MultiplayerInviteT { u8 _pad[0x90]; };
    struct OnlineStatusEventT { u8 _pad[0x01]; };
}

struct OriginAchievementSetT { u8 _pad[0x20]; };
struct OriginChatMessageT { u8 _pad[0x20]; };
struct OriginChatStateUpdateMessageT { u8 _pad[0x10]; };
struct OriginChunkStatusT { u8 _pad[0x30]; };
struct OriginContentT { u8 _pad[0x28]; };
struct OriginFriendT { u8 _pad[0x60]; };
struct OriginGameMessageT { u8 _pad[0x10]; };
struct OriginGroupInfoT { u8 _pad[0x20]; };
struct OriginGroupInviteT { u8 _pad[0x20]; };
struct OriginInvitePendingT { u8 _pad[0x20]; };
struct OriginInviteT { u8 _pad[0x30]; };
struct OriginPresenceT { u8 _pad[0x48]; };

namespace Origin
{
    const char* GetErrorDescription(s32 err);
    s32 LogError(s32 err, const char* msg, const char* file, s32 line, const char* func);

    template<typename EventT, typename ItemT>
    class EventHandler
    {
    public:
        virtual void V00();
        virtual void V01();
        virtual void V02();
        virtual void V03();
        virtual void V04();
        virtual void V05();
        virtual void V06();
        virtual void V07();
        virtual void V08();
        virtual void V09();
        virtual void V10();
        virtual void V11();
        virtual u64 GetItemCount(const EventT* ev);                        // +0x60
        virtual void ConvertItem(const EventT* ev, u64 idx, ItemT* out);   // +0x68
    };

    template<typename EventT, typename ItemT, typename HandlerT>
    class EventEnumerator
    {
    public:
        void* m_pVftable;       // +0x00
        void* m_pUnknown08;     // +0x08
        HandlerT* m_pHandler;   // +0x10
        EventT* m_pEvents;      // +0x18
        u64 m_nCap20;           // +0x20
        u64 m_nCap28;           // +0x28
        u64 m_nTotalCount;      // +0x30

        DECOMP_NOINLINE s32 ConvertData(
            void* pBuffer, u64 nBufferSize, u64 nStartIndex, u64 nCount, u64* pOutCount)
        {
            const char* kFile = "c:\\depot\\r5dev\\thirdparty\\origin-10.6.2.7\\src\\impl\\origineventclasses.h";
            if (nCount * sizeof(ItemT) > nBufferSize)
            {
                return LogError(0xA2000006, GetErrorDescription(0xA2000006), kFile, 0x43, __FUNCTION__);
            }
            if (nStartIndex > m_nTotalCount)
            {
                *pOutCount = 0;
                return LogError(0, GetErrorDescription(0), kFile, 0x48, __FUNCTION__);
            }

            if (nCount > m_nTotalCount - nStartIndex)
            {
                nCount = m_nTotalCount - nStartIndex;
            }

            ItemT* pOut = reinterpret_cast<ItemT*>(pBuffer);
            u64 nEventIdx = 0;
            u64 nWritten = 0;
            u64 nGlobalIdx = 0;

            while (nWritten < nCount)
            {
                const u64 nEventItems = ([](HandlerT* h, const EventT* e) -> u64 { return h->GetItemCount(e); })(m_pHandler, &m_pEvents[nEventIdx]);
                for (u64 i = 0; i < nEventItems && nWritten < nCount; ++i, ++nGlobalIdx)
                {
                    if (nGlobalIdx >= nStartIndex && nGlobalIdx < nStartIndex + nCount)
                    {
                        m_pHandler->ConvertItem(&m_pEvents[nEventIdx], i, &pOut[nWritten]);
                        ++nWritten;
                    }
                }
                ++nEventIdx;
            }

            *pOutCount = nWritten;
            return LogError(0, GetErrorDescription(0), kFile, 0x64, __FUNCTION__);
        }
    };
}

using namespace Origin;

// @decomp va=0x1410bdac0 symbol=?ConvertData@?$EventEnumerator@UAchievementSetsT@lsx@@UOriginAchievementSetT@@V?$EventHandler@UAchievementSetsT@lsx@@UOriginAchievementSetT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<AchievementSetsT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::AchievementSetsT, OriginAchievementSetT, EventHandler<lsx::AchievementSetsT, OriginAchievementSetT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410bdc90 symbol=?ConvertData@?$EventEnumerator@UBlockListUpdatedT@lsx@@IV?$EventHandler@UBlockListUpdatedT@lsx@@I@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<BlockListUpdatedT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::BlockListUpdatedT, unsigned int, EventHandler<lsx::BlockListUpdatedT, unsigned int>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410bde50 symbol=?ConvertData@?$EventEnumerator@UBroadcastEventT@lsx@@IV?$EventHandler@UBroadcastEventT@lsx@@I@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<BroadcastEventT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::BroadcastEventT, unsigned int, EventHandler<lsx::BroadcastEventT, unsigned int>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410be020 symbol=?ConvertData@?$EventEnumerator@UChatMessageEventT@lsx@@UOriginChatMessageT@@V?$EventHandler@UChatMessageEventT@lsx@@UOriginChatMessageT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<ChatMessageEventT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::ChatMessageEventT, OriginChatMessageT, EventHandler<lsx::ChatMessageEventT, OriginChatMessageT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410be1f0 symbol=?ConvertData@?$EventEnumerator@UChatStateUpdateEventT@lsx@@UOriginChatStateUpdateMessageT@@V?$EventHandler@UChatStateUpdateEventT@lsx@@UOriginChatStateUpdateMessageT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<ChatStateUpdateEventT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::ChatStateUpdateEventT, OriginChatStateUpdateMessageT, EventHandler<lsx::ChatStateUpdateEventT, OriginChatStateUpdateMessageT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410be3c0 symbol=?ConvertData@?$EventEnumerator@UChunkStatusT@lsx@@UOriginChunkStatusT@@V?$EventHandler@UChunkStatusT@lsx@@UOriginChunkStatusT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<ChunkStatusT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::ChunkStatusT, OriginChunkStatusT, EventHandler<lsx::ChunkStatusT, OriginChunkStatusT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410be590 symbol=?ConvertData@?$EventEnumerator@UCoreContentUpdatedT@lsx@@UOriginContentT@@V?$EventHandler@UCoreContentUpdatedT@lsx@@UOriginContentT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<CoreContentUpdatedT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::CoreContentUpdatedT, OriginContentT, EventHandler<lsx::CoreContentUpdatedT, OriginContentT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410be760 symbol=?ConvertData@?$EventEnumerator@UCurrentUserPresenceEventT@lsx@@UOriginPresenceT@@V?$EventHandler@UCurrentUserPresenceEventT@lsx@@UOriginPresenceT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<CurrentUserPresenceEventT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::CurrentUserPresenceEventT, OriginPresenceT, EventHandler<lsx::CurrentUserPresenceEventT, OriginPresenceT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410be930 symbol=?ConvertData@?$EventEnumerator@UGameMessageEventT@lsx@@UOriginGameMessageT@@V?$EventHandler@UGameMessageEventT@lsx@@UOriginGameMessageT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<GameMessageEventT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::GameMessageEventT, OriginGameMessageT, EventHandler<lsx::GameMessageEventT, OriginGameMessageT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410beb00 symbol=?ConvertData@?$EventEnumerator@UGetPresenceResponseT@lsx@@UOriginPresenceT@@V?$EventHandler@UGetPresenceResponseT@lsx@@UOriginPresenceT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<GetPresenceResponseT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::GetPresenceResponseT, OriginPresenceT, EventHandler<lsx::GetPresenceResponseT, OriginPresenceT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410becd0 symbol=?ConvertData@?$EventEnumerator@UGroupEnterEventT@lsx@@UOriginGroupInfoT@@V?$EventHandler@UGroupEnterEventT@lsx@@UOriginGroupInfoT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<GroupEnterEventT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::GroupEnterEventT, OriginGroupInfoT, EventHandler<lsx::GroupEnterEventT, OriginGroupInfoT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410beea0 symbol=?ConvertData@?$EventEnumerator@UGroupEventT@lsx@@UOriginFriendT@@V?$EventHandler@UGroupEventT@lsx@@UOriginFriendT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<GroupEventT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::GroupEventT, OriginFriendT, EventHandler<lsx::GroupEventT, OriginFriendT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410bf070 symbol=?ConvertData@?$EventEnumerator@UGroupInviteEventT@lsx@@UOriginGroupInviteT@@V?$EventHandler@UGroupInviteEventT@lsx@@UOriginGroupInviteT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<GroupInviteEventT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::GroupInviteEventT, OriginGroupInviteT, EventHandler<lsx::GroupInviteEventT, OriginGroupInviteT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410bf240 symbol=?ConvertData@?$EventEnumerator@UGroupLeaveEventT@lsx@@PEBDV?$EventHandler@UGroupLeaveEventT@lsx@@PEBD@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<GroupLeaveEventT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::GroupLeaveEventT, const char*, EventHandler<lsx::GroupLeaveEventT, const char*>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410bf410 symbol=?ConvertData@?$EventEnumerator@UIGOEventT@lsx@@IV?$EventHandler@UIGOEventT@lsx@@I@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<IGOEventT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::IGOEventT, unsigned int, EventHandler<lsx::IGOEventT, unsigned int>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410bf5e0 symbol=?ConvertData@?$EventEnumerator@UIGOUnavailableT@lsx@@IV?$EventHandler@UIGOUnavailableT@lsx@@I@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<IGOUnavailableT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::IGOUnavailableT, unsigned int, EventHandler<lsx::IGOUnavailableT, unsigned int>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410bf7b0 symbol=?ConvertData@?$EventEnumerator@ULoginT@lsx@@IV?$EventHandler@ULoginT@lsx@@I@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<LoginT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::LoginT, unsigned int, EventHandler<lsx::LoginT, unsigned int>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410bf970 symbol=?ConvertData@?$EventEnumerator@UMinimizeRequestT@lsx@@IV?$EventHandler@UMinimizeRequestT@lsx@@I@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<MinimizeRequestT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::MinimizeRequestT, unsigned int, EventHandler<lsx::MinimizeRequestT, unsigned int>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410bfb30 symbol=?ConvertData@?$EventEnumerator@UMultiplayerInvitePendingT@lsx@@UOriginInvitePendingT@@V?$EventHandler@UMultiplayerInvitePendingT@lsx@@UOriginInvitePendingT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<MultiplayerInvitePendingT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::MultiplayerInvitePendingT, OriginInvitePendingT, EventHandler<lsx::MultiplayerInvitePendingT, OriginInvitePendingT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410bfd00 symbol=?ConvertData@?$EventEnumerator@UMultiplayerInviteT@lsx@@UOriginInviteT@@V?$EventHandler@UMultiplayerInviteT@lsx@@UOriginInviteT@@@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<MultiplayerInviteT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::MultiplayerInviteT, OriginInviteT, EventHandler<lsx::MultiplayerInviteT, OriginInviteT>>::ConvertData(void*, u64, u64, u64, u64*);
// @decomp va=0x1410bfed0 symbol=?ConvertData@?$EventEnumerator@UOnlineStatusEventT@lsx@@_NV?$EventHandler@UOnlineStatusEventT@lsx@@_N@Origin@@@Origin@@QEAAHPEAX_K11PEA_K@Z status=cleaned name=Origin::EventEnumerator::ConvertData<OnlineStatusEventT> subsys=squirrel_vm
template s32 EventEnumerator<lsx::OnlineStatusEventT, bool, EventHandler<lsx::OnlineStatusEventT, bool>>::ConvertData(void*, u64, u64, u64, u64*);
