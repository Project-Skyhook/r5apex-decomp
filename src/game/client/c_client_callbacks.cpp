#include "tier0/platform.h"

namespace ClientCommands
{
struct IndexCommand
{
    void (*execute)(IndexCommand*);
    u16 index;
};

struct RangeCommand
{
    void (*execute)(RangeCommand*);
    void* items;
    int count;
};

extern "C" void (*g_RunIndexCommand_14D410A48)(IndexCommand*);
extern "C" void (*g_RunRangeCommand_14D410A50)(RangeCommand*);

// @decomp va=0x14071bb20 symbol=RunIndexCommand_14071BB20 status=cleaned subsys=client_entities
extern "C" void RunIndexCommand_14071BB20(IndexCommand* command)
{
    g_RunIndexCommand_14D410A48(command);
}

// @decomp va=0x14071bb30 symbol=RunRangeCommand_14071BB30 status=cleaned subsys=client_entities
extern "C" void RunRangeCommand_14071BB30(RangeCommand* command)
{
    g_RunRangeCommand_14D410A50(command);
}
}

extern "C" void ClientUpdate_1405BE500();
extern "C" void Pre74C_B_14074CDD0();

// @decomp va=0x1407306f0 symbol=ClientUpdate_1407306F0 status=cleaned subsys=client_entities
extern "C" void ClientUpdate_1407306F0()
{
    ClientUpdate_1405BE500();
}

// @decomp va=0x14074cdc0 symbol=CallItems_PreRun_14074CDC0 status=cleaned subsys=client_entities
extern "C" void CallItems_PreRun_14074CDC0()
{
    Pre74C_B_14074CDD0();
}
