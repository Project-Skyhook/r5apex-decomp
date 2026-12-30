#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Message { byte header[32]; u64 checksum; char name[512]; };
struct Table { byte header[24]; u64 checksum; };
extern "C" Table* FindTable_1407F1EE0(const char*);
extern "C" void Format_1402FB4E0(const char*, const char**, int, char*, int, void*);
extern "C" void Print_140210590(int, const char*);
extern "C" void Disconnect_1402D4C90(byte*, bool);
extern "C" void CClientState_DisconnectWithTableMsg(byte*, const Message*, const char*);
}

// @decomp va=0x14028c8e0 symbol=ClientState_ProcessTableChecksum status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool ClientState_ProcessTableChecksum(byte* self, Message* message)
{
    const char* name = message->name;
    auto* table = FindTable_1407F1EE0(message->name);
    if (!table)
    {
        char reason[1024];
        const char* argument = name;
        Format_1402FB4E0("#DISCONNECT_MISSING_DATATABLE", &argument, 1, reason, sizeof(reason), nullptr);
        Print_140210590(1, reason);
        Disconnect_1402D4C90(self - 16, true);
    }
    else if (table->checksum != message->checksum)
    {
        CClientState_DisconnectWithTableMsg(self - 16, message, "#DISCONNECT_INVALID_DATATABLE");
    }
    return true;
}
