#include "reg2_schema/decoder.hpp"
#include "reg2_schema/schema.hpp"
#include <reg2_net/protocol.hpp>

namespace reg2_schema {

bool SnapshotReassembler::FeedPart(uint32_t tick, uint8_t index, uint8_t count, const std::vector<uint8_t>& piece,
                                   std::vector<uint8_t>& outMessage) {
    if (tick == 0 || count == 0 || index >= count) {
        return false;
    }
    Parts& p = mParts[tick % 4];
    if (p.tick != tick || p.count != count) {
        p.tick = tick;
        p.count = count;
        p.have = 0;
        p.pieces.assign(count, std::vector<uint8_t>{});
    }
    if (!p.pieces[index].empty()) {
        return false;
    }
    p.pieces[index] = piece;
    if (++p.have < p.count) {
        return false;
    }
    outMessage.clear();
    for (uint8_t i = 0; i < count; ++i) {
        outMessage.insert(outMessage.end(), p.pieces[i].begin(), p.pieces[i].end());
    }
    p.tick = 0;
    return true;
}

void SnapshotReassembler::Reset() {
    for (Parts& p : mParts) {
        p.tick = 0;
        p.count = 0;
        p.have = 0;
        p.pieces.clear();
    }
}

bool SnapshotDecoder::Decode(net::BitReader& r, net::Snapshot& outSnap) {
    net::SnapshotHeader h{};
    if (!net::ReadSnapshotHeader(r, h) || h.tick <= mLatestTick) {
        return false;
    }
    static const net::Snapshot kEmpty{};
    const net::Snapshot* base = &kEmpty;
    if (h.baseTick != h.tick) {
        base = &mReceived[h.baseTick % kRing];
        if (base->tick != h.baseTick) {
            return false;
        }
    }
    net::Snapshot snap{};
    if (!net::ReadDelta(r, NetSchema(), *base, snap)) {
        return false;
    }
    snap.tick = h.tick;
    mReceived[h.tick % kRing] = snap;
    mLatestTick = h.tick;
    outSnap = std::move(snap);
    return true;
}

void SnapshotDecoder::Reset() {
    for (net::Snapshot& s : mReceived) {
        s = net::Snapshot{};
    }
    mLatestTick = 0;
}

}  // namespace reg2_schema
