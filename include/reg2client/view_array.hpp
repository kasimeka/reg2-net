// An array of records embedded in a host object (reG2's `sound_0x68 masSamples[2][32]`): `a[i]` is the i-th record's
// view, `a[i][j]` the j-th of the i-th row; records are the host's size apart (its layout's size).
#pragma once
#include <cstddef>
#include <cstdint>

namespace reg2client
{
template <class Element, size_t N>
struct ViewArray
{
    void* base;

    static uint32_t Size()
    {
        return static_cast<uint32_t>(N) * Element::Size();
    }
    static constexpr size_t Count()
    {
        return N;
    }
    Element operator[](size_t i) const
    {
        return Element(static_cast<unsigned char*>(base) + i * Element::Size());
    }
};
} // namespace reg2client
