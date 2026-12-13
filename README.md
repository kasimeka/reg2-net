# reg2-net

Standalone C++20 package of [reG2-project/reG2](https://github.com/reG2-project/reG2)'s `port/net/core` protocol/snapshot/bitstream library and bundled `enet` transport.

## Usage (CMake)

```cmake
add_subdirectory(reg2-net) # or FetchContent_Declare(...)
target_link_libraries(your_target PRIVATE reg2_net)
```

Include headers as `<reg2_net/protocol.hpp>`, `<reg2_net/snapshot.hpp>`, `<enet/enet.h>`, etc. See [docs/netcode.md](docs/netcode.md).
