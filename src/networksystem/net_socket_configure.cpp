#include "tier0/platform.h"
#include <winsock2.h>
#include <string.h>

// @decomp va=0x1402daa10 size=132 symbol=NetSocket_ConfigureTCP status=cleaned subsys=network
extern "C" DECOMP_NOINLINE bool NetSocket_ConfigureTCP(void* self, SOCKET sock)
{
    {
        // Use the receiver slot for the four-byte socket option.
        const s32 one = 1;
        memcpy(&self, &one, sizeof(one));
        setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char*>(&self), sizeof(one));
        memcpy(&self, &one, sizeof(one));
        setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&self), sizeof(one));
    }
    unsigned long nonblock = 1;
    return ioctlsocket(sock, FIONBIO, &nonblock) != SOCKET_ERROR;
}
