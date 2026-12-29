// Server: executes the server update tick helper.
// @decomp-ltcg
namespace ServerUpdate
{
struct State { char pad[0x28]; unsigned char active; };
extern State* g_State_1634F13D8;
extern bool g_Updating_14D4E6F1B;
extern void Update_140CFDCC0();
}
using namespace ServerUpdate;

// @decomp va=0x140d560a0 symbol=RunServerUpdate status=cleaned name=RunServerUpdate subsys=server_and_world
extern "C" void RunServerUpdate()
{
    State* state = g_State_1634F13D8;
    if (state)
    {
        bool previous = g_Updating_14D4E6F1B;
        unsigned char active = state->active;
        state->active &= ~1;
        g_Updating_14D4E6F1B = true;
        Update_140CFDCC0();
        state->active ^= (state->active ^ active) & 1;
        g_Updating_14D4E6F1B = previous;
    }
}
