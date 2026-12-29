// Server: CServerGameDLL game initialization (executes game.cfg).
// @decomp-ltcg
namespace GameInit
{
struct Globals { double realtime; char pad[8]; float curtime; };
struct Engine { void** methods; };
extern Engine* g_Engine_14D4EC388;
extern Globals* gpGlobals_14D4EC368;
extern float g_StartTime_14D4ECC28;
extern float g_StartRealTime_14D4ECC2C;
extern float g_Elapsed_14D4ECC30;
}
using namespace GameInit;

// @decomp va=0x140d55c40 symbol=ServerGameInit status=cleaned name=CServerGameDLL::GameInit subsys=server_and_world
extern "C" bool ServerGameInit(void*)
{
    using Command = void (*)(Engine*, const char*);
    using Execute = void (*)(Engine*);
    reinterpret_cast<Command>(g_Engine_14D4EC388->methods[0xb8 / 8])(g_Engine_14D4EC388, "exec game.cfg\n");
    reinterpret_cast<Execute>(g_Engine_14D4EC388->methods[0xc8 / 8])(g_Engine_14D4EC388);
    g_Elapsed_14D4ECC30 = 0;
    float time = gpGlobals_14D4EC368->curtime;
    double realtime = gpGlobals_14D4EC368->realtime;
    g_StartTime_14D4ECC28 = time;
    g_StartRealTime_14D4ECC2C = float(realtime);
    return true;
}
