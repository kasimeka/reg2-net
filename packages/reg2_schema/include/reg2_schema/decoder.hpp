#pragma once
#include <cstdint>
#include <reg2_net/snapshot.hpp>
#include <vector>

namespace reg2_schema {

class SnapshotReassembler {
   public:
    bool FeedPart(uint32_t tick, uint8_t index, uint8_t count, const std::vector<uint8_t>& piece,
                  std::vector<uint8_t>& outMessage);
    void Reset();

   private:
    struct Parts {
        uint32_t tick = 0;
        uint8_t count = 0;
        uint8_t have = 0;
        std::vector<std::vector<uint8_t>> pieces;
    };
    Parts mParts[4]{};
};

class SnapshotDecoder {
   public:
    static constexpr uint32_t kRing = 64;

    bool Decode(net::BitReader& r, net::Snapshot& outSnap);
    uint32_t LatestTick() const { return mLatestTick; }
    void Reset();

   private:
    net::Snapshot mReceived[kRing]{};
    uint32_t mLatestTick = 0;
};

}  // namespace reg2_schema
