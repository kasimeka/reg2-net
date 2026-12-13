#include <cassert>
#include <reg2_net/protocol.hpp>
#include <reg2_schema/decoder.hpp>
#include <reg2_schema/schema.hpp>

int main() {
    const net::Schema& s = reg2_schema::NetSchema();
    assert(s.types.size() == 7);

    net::Snapshot empty{};
    net::Snapshot snap{};
    snap.tick = 10;
    net::EntityState player{};
    player.id = 1;
    player.type = reg2_schema::kEntityPlayer;
    player.f[reg2_schema::kPlayerX] = 100 << 14;
    player.f[reg2_schema::kPlayerY] = 120 << 14;
    player.f[reg2_schema::kPlayerHealth] = 5;
    snap.entities.push_back(player);

    net::BitWriter w;
    net::WriteSnapshotHeader(w, net::SnapshotHeader{10, 10, 0});
    net::WriteDelta(w, s, empty, snap);

    net::BitReader r(w.Data().data(), w.ByteCount());
    net::SnapshotHeader hdr{};
    assert(net::ReadSnapshotHeader(r, hdr));
    // Rewind to before header for SnapshotDecoder::Decode
    net::BitReader r2(w.Data().data(), w.ByteCount());
    reg2_schema::SnapshotDecoder decoder;
    net::Snapshot decoded{};
    assert(decoder.Decode(r2, decoded));
    assert(decoder.LatestTick() == 10);
    assert(decoded.entities.size() == 1);
    assert(decoded.entities[0].f[reg2_schema::kPlayerX] == (100 << 14));
    assert(decoded.entities[0].f[reg2_schema::kPlayerHealth] == 5);

    reg2_schema::SnapshotReassembler reasm;
    std::vector<uint8_t> outMsg;
    assert(!reasm.FeedPart(10, 0, 2, {1, 2}, outMsg));
    assert(reasm.FeedPart(10, 1, 2, {3, 4}, outMsg));
    assert(outMsg.size() == 4 && outMsg[0] == 1 && outMsg[3] == 4);
    return 0;
}
