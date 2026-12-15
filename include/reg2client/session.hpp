// A network game's life on the client (reG2's port/net/net_main.cpp, its client half): joining a server, playing the
// game it welcomes us to, and leaving. The host's loop stays its own: once Play() has run, it consults the hooks as
// reG2's frame loop does (hooks.hpp: gPortNetFrameLoop, gPortNetAfterTickHook after each tick, gPortIdleHook while it
// waits for the next step, gPortNetPaceUs for the time between steps), and the game's NetPlay::SendToAll before each
// tick is the netcode's frame (netplay.hpp).
#pragma once
#include <cstdint>
#include <string>

namespace net
{
namespace engine
{
struct NetworkGame;
}
} // namespace net

namespace reg2client
{
// The reG2 build this client is ("0.10.0 93de89380a", upstream.json): a server plays only with its own
const char* Build();

struct JoinRequest
{
    std::string host;
    uint16_t port; // reG2's default: net::kDefaultPort
    std::string name; // empty: the server gives one
};

enum class JoinStatus
{
    Waiting,
    Welcomed, // the game to boot is known (PollJoin's game): the host boots it, then calls Play
    Failed, // PollJoin's error says why
};

// A join in the background: Join, then PollJoin every frame until it is welcomed or fails
bool Join(const JoinRequest& request, std::string* error);
JoinStatus PollJoin(net::engine::NetworkGame* game, std::string* error);
void CancelJoin();

// The welcomed game booted: the network game on, the netcode's hooks installed
void Play();

// The network game over (winmain.cpp's end of a game): back to the network page, the netcode as before the join; -1: the
// game ended its own way (the window closed), else the frontend page to show. LeftWhy: why ("": the player left)
int Leave();
const std::string& LeftWhy();
} // namespace reg2client
