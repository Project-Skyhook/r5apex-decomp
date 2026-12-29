// Source Engine networksystem: formats human-readable ToString() descriptions for CLC/SVC/NET messages.
#include <intrin.h>
#include "tier0/platform.h"

namespace MessageDescription
{
struct Message
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual const char* GetName() const = 0;

    // Preserve a register copy across the other format argument loads.
    static FORCEINLINE const char* KeepString(const char* text)
    {
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(text), 0, &address);
        return reinterpret_cast<const char*>(address);
    }

    FORCEINLINE const char* FormatName() const { return KeepString(GetName()); }

    template<typename T>
    FORCEINLINE T Read(int offset) const
    {
        return *reinterpret_cast<const T*>(reinterpret_cast<const u8*>(this) + offset);
    }
    FORCEINLINE int Bytes(int offset) const
    {
        u32 bytes;
        _addcarry_u32(0, (Read<int>(offset) + 7) >> 3, 0, &bytes);
        return static_cast<int>(bytes);
    }
};

struct KeyValuesSystem
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual const char* Name(int symbol) = 0;
};

extern u8 keyValues[]; // 0x141f105c0
extern char description[4096]; // 0x16710fc10
extern "C" int Format_14047CBE0(char*, int, const char*, ...);

static FORCEINLINE void DescribeVersion(char (&version)[128], u64 id)
{
    if (id == 0)
        Format_14047CBE0(version, sizeof(version), "INVALID-%d", static_cast<int>(id));
    else if (id <= 0xffff)
        Format_14047CBE0(version, sizeof(version), "LEGACY-%d", static_cast<int>(id));
    else
        Format_14047CBE0(version, sizeof(version), "DG-%016llX", id);
}

} // namespace MessageDescription

using namespace MessageDescription;

// @decomp va=0x140351910 symbol=CLC_PINTelemetryData_ToString_140351910 status=cleaned name=CLC_PINTelemetryData::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_PINTelemetryData_ToString_140351910(const Message* msg)
{
    auto bytes = msg->Bytes(0x78);
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: numKVPairs %d, bytes %i",
        name, msg->Read<int>(0x20), bytes);
    return description;
}

// @decomp va=0x140351970 symbol=CLC_Move_ToString_140351970 status=cleaned name=CLC_Move::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_Move_ToString_140351970(const Message* msg)
{
    auto bytes = msg->Bytes(0x28);
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: backup %i, new %i, bytes %i",
        name, msg->Read<int>(0x20), msg->Read<int>(0x24), bytes);
    return description;
}

// @decomp va=0x140351df0 symbol=CLC_ClientInfo_ToString_140351DF0 status=cleaned name=CLC_ClientInfo::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_ClientInfo_ToString_140351DF0(const Message* msg)
{
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: SendTableCRC %lu",
        name, msg->Read<unsigned long>(0x20));
    return description;
}

// @decomp va=0x1403522b0 symbol=CLC_LoadingProgress_ToString_1403522B0 status=cleaned name=CLC_LoadingProgress::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_LoadingProgress_ToString_1403522B0(const Message* msg)
{
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: LoadingProgress %i",
        name, msg->Read<int>(0x20));
    return description;
}

// @decomp va=0x1403538d0 symbol=SVC_Print_ToString_1403538D0 status=cleaned name=SVC_Print::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_Print_ToString_1403538D0(const Message* msg)
{
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: \"%s\"",
        name, msg->Read<const char*>(0x28));
    return description;
}

// @decomp va=0x1403539c0 symbol=SVC_DatatableChecksum_ToString_1403539C0 status=cleaned name=SVC_DatatableChecksum::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_DatatableChecksum_ToString_1403539C0(const Message* msg)
{
    const char* table = Message::KeepString(reinterpret_cast<const char*>(msg) + 0x28);
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: Datatable %s has CRC of %llu",
        name, table, msg->Read<u64>(0x20));
    return description;
}

// @decomp va=0x140353bc0 symbol=CLC_AntiCheat_ToString_140353BC0 status=cleaned name=CLC_AntiCheat::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_AntiCheat_ToString_140353BC0(const Message* msg)
{
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: %i",
        name, msg->Read<int>(0x28));
    return description;
}

// @decomp va=0x140353e30 symbol=NET_StringCmd_ToString_140353E30 status=cleaned name=NET_StringCmd::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* NET_StringCmd_ToString_140353E30(const Message* msg)
{
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: \"%s\"",
        name, msg->Read<const char*>(0x20));
    return description;
}

// @decomp va=0x140354e80 symbol=SVC_ServerInfo_ToString_140354E80 status=cleaned name=SVC_ServerInfo::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_ServerInfo_ToString_140354E80(const Message* msg)
{
    auto mode = Message::KeepString(msg->Read<int>(0x2c) == 3 ? "SP" : "MP");
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: game \"%s\", map \"%s\", type \"%s\", max %i",
        name, msg->Read<const char*>(0x48), msg->Read<const char*>(0x50), mode, msg->Read<int>(0x38));
    return description;
}

// @decomp va=0x140355120 symbol=SVC_PersistenceDefFile_ToString_140355120 status=cleaned name=SVC_PersistenceDefFile::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_PersistenceDefFile_ToString_140355120(const Message* msg)
{
    char version[128];
    DescribeVersion(version, msg->Read<u64>(0x20));
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: length %llu, defFileVersion %s",
        name, msg->Read<u64>(0x30), version);
    return description;
}

// @decomp va=0x140355220 symbol=SVC_UseCachedPersistenceDefFile_ToString_140355220 status=cleaned name=SVC_UseCachedPersistenceDefFile::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_UseCachedPersistenceDefFile_ToString_140355220(const Message* msg)
{
    char version[128];
    DescribeVersion(version, msg->Read<u64>(0x20));
    Format_14047CBE0(description, sizeof(description), "%s: defFileVersion %s",
        msg->GetName(), version);
    return description;
}

// @decomp va=0x140355840 symbol=SVC_SetTeam_ToString_140355840 status=cleaned name=SVC_SetTeam::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_SetTeam_ToString_140355840(const Message* msg)
{
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: team %llu",
        name, msg->Read<u64>(0x20));
    return description;
}

// @decomp va=0x140356250 symbol=SVC_PersistenceUpdateVar_ToString_140356250 status=cleaned name=SVC_PersistenceUpdateVar::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_PersistenceUpdateVar_ToString_140356250(const Message* msg)
{
    int type = msg->Read<int>(0x28);
    const char* name = msg->FormatName();
    if (type == 3)
        Format_14047CBE0(description, sizeof(description), "%s: type #%d string - \"%s\"", name, type, msg->Read<const char*>(0x30));
    else
        Format_14047CBE0(description, sizeof(description), "%s: type #%d", name, type);
    return description;
}

// @decomp va=0x140356a90 symbol=NET_SignonState_ToString_140356A90 status=cleaned name=NET_SignonState::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* NET_SignonState_ToString_140356A90(const Message* msg)
{
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: state %i, count %i",
        name, msg->Read<int>(0x20), msg->Read<int>(0x24));
    return description;
}

// @decomp va=0x140356e90 symbol=SVC_FixAngle_ToString_140356E90 status=cleaned name=SVC_FixAngle::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_FixAngle_ToString_140356E90(const Message* msg)
{
    float rollValue = msg->Read<float>(0x2c);
    float yawValue = msg->Read<float>(0x28);
    float pitchValue = msg->Read<float>(0x24);
    double roll = rollValue;
    double yaw = yawValue;
    double pitch = pitchValue;
    const char* mode = Message::KeepString(msg->Read<bool>(0x20) ? "relative" : "absolute");
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: %s %.1f %.1f %.1f tick %d",
        name, mode, pitch, yaw, roll, msg->Read<int>(0x34));
    return description;
}

// @decomp va=0x140357960 symbol=SVC_VoiceData_ToString_140357960 status=cleaned name=SVC_VoiceData::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_VoiceData_ToString_140357960(const Message* msg)
{
    auto bytes = msg->Bytes(0x24);
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: client %i, bytes %i",
        name, msg->Read<int>(0x20), bytes);
    return description;
}

// @decomp va=0x140357f50 symbol=CLC_ClientTick_ToString_140357F50 status=cleaned name=CLC_ClientTick::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_ClientTick_ToString_140357F50(const Message* msg)
{
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: client tick %i",
        name, msg->Read<int>(0x20));
    return description;
}

// @decomp va=0x1403587d0 symbol=SVC_ServerTick_ToString_1403587D0 status=cleaned name=SVC_ServerTick::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_ServerTick_ToString_1403587D0(const Message* msg)
{
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: server tick %i",
        name, msg->Read<int>(0x20));
    return description;
}

// @decomp va=0x140358b30 symbol=SVC_UserMessage_ToString_140358B30 status=cleaned name=SVC_UserMessage::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_UserMessage_ToString_140358B30(const Message* msg)
{
    const char* userName = "";
    if (msg->Read<u64>(0xa0))
        userName = msg->Read<const char*>(0x88);
    auto bytes = msg->Bytes(0x24);
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s(%s): bytes %i",
        name, userName, bytes);
    return description;
}

// @decomp va=0x1403598e0 symbol=SVC_UpdateStringTable_ToString_1403598E0 status=cleaned name=SVC_UpdateStringTable::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_UpdateStringTable_ToString_1403598E0(const Message* msg)
{
    auto bytes = msg->Bytes(0x28);
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: table %i, changed %i, bytes %i",
        name, msg->Read<int>(0x20), msg->Read<int>(0x24), bytes);
    return description;
}

// @decomp va=0x14035a210 symbol=SVC_CreateStringTable_ToString_14035A210 status=cleaned name=SVC_CreateStringTable::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_CreateStringTable_ToString_14035A210(const Message* msg)
{
    auto bytes = msg->Bytes(0x40);
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: table %s, entries %i, bytes %i userdatasize %i userdatabits %i",
        name, msg->Read<const char*>(0x20), msg->Read<int>(0x2c), bytes, msg->Read<int>(0x34), msg->Read<int>(0x38));
    return description;
}

// @decomp va=0x14035a9e0 symbol=SVC_TempEntities_ToString_14035A9E0 status=cleaned name=SVC_TempEntities::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_TempEntities_ToString_14035A9E0(const Message* msg)
{
    auto bytes = msg->Bytes(0x24);
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: number %i, bytes %i",
        name, msg->Read<int>(0x20), bytes);
    return description;
}

// @decomp va=0x14035b0d0 symbol=SVC_ClassInfo_ToString_14035B0D0 status=cleaned name=SVC_ClassInfo::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_ClassInfo_ToString_14035B0D0(const Message* msg)
{
    const char* source = Message::KeepString(msg->Read<bool>(0x20)
        ? "client should load their local sendtable file" : "server sending full update");
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: num %i, %s",
        name, msg->Read<int>(0x48), source);
    return description;
}

// @decomp va=0x14035c1f0 symbol=SVC_Snapshot_ToString_14035C1F0 status=cleaned name=SVC_Snapshot::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_Snapshot_ToString_14035C1F0(const Message* msg)
{
    auto bytes = msg->Bytes(0x54);
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: snapshot delta from tick %i (from raw tick %i to raw tick %i), "
        "max entities: %i, changed entities: %i, snapshot delta bytes: %i",
        name, msg->Read<int>(0x30), msg->Read<int>(0x34), msg->Read<int>(0x60),
        msg->Read<int>(0x24), msg->Read<int>(0x28), bytes);
    return description;
}

// @decomp va=0x14035c770 symbol=SVC_Menu_ToString_14035C770 status=cleaned name=SVC_Menu::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_Menu_ToString_14035C770(const Message* msg)
{
    auto* data = msg->Read<const u8*>(0x20);
    const char* menu = data
        ? reinterpret_cast<KeyValuesSystem*>(keyValues)->Name((*reinterpret_cast<const u16*>(data + 0x2a) << 8) | data[3])
        : "No KeyValues";
    const char* name = msg->FormatName();
    Format_14047CBE0(description, sizeof(description), "%s: %i \"%s\" (len:%i)",
        name, msg->Read<int>(0x28), menu, msg->Read<int>(0x2c));
    return description;
}
