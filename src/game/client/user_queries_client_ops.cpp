#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client user query helpers.
// ---------------------------------------------------------------------------

struct ClientService { const void* const* methods; };
using QueryUser = void (*)(ClientService*, u64);
extern "C" ClientService* g_ClientService_14D415040;
extern "C" u64 ParseUserId_14047C4B0(const char*);
extern "C" void SQ_FieldError_8DDB70(const char*, ...);

// @decomp va=0x140772840 symbol=Client_QueryUser_772840 status=cleaned name=Client_QueryUser_772840 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_QueryUser_772840(const char* userIdString)
{
    if (!*userIdString)
        return SQ_FieldError_8DDB70("userIdString cannot be an empty string");
    u64 id = ParseUserId_14047C4B0(userIdString);
    ClientService* service = g_ClientService_14D415040;
    reinterpret_cast<QueryUser>(service->methods[388])(service, id);
}

// @decomp va=0x140772950 symbol=Client_QueryUser_772950 status=cleaned name=Client_QueryUser_772950 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_QueryUser_772950(const char* userIdString)
{
    if (!*userIdString)
        return SQ_FieldError_8DDB70("userIdString cannot be an empty string");
    u64 id = ParseUserId_14047C4B0(userIdString);
    ClientService* service = g_ClientService_14D415040;
    reinterpret_cast<QueryUser>(service->methods[393])(service, id);
}

// @decomp va=0x140789620 symbol=Client_QueryUser_789620 status=cleaned name=Client_QueryUser_789620 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_QueryUser_789620(const char* userIdString)
{
    if (!*userIdString)
        return SQ_FieldError_8DDB70("userIdString cannot be an empty string");
    u64 id = ParseUserId_14047C4B0(userIdString);
    ClientService* service = g_ClientService_14D415040;
    reinterpret_cast<QueryUser>(service->methods[189])(service, id);
}
