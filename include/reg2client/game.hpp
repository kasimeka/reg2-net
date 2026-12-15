// reg2client's game boundary (docs/boundary.md): everything the netcode knows of a game, which the host fills in once.
#pragma once
#include "ang16.hpp"
#include "decomp.hpp"
#include "fix16.hpp"
#include <compare>
#include <cstddef>
#include <cstdint>
#include <functional>

namespace reg2client
{
// A host object of one kind. Never dereferenced here: `->` gives its view (game_generated.hpp), whose members are
// the host's own memory and whose methods are the host's operations.
template <class View>
class Handle
{
  public:
    constexpr Handle() = default;
    constexpr Handle(std::nullptr_t) {}
    constexpr explicit Handle(void* object) : mObject(object) {}

    View operator->() const
    {
        return View(mObject);
    }
    constexpr explicit operator bool() const
    {
        return mObject != nullptr;
    }
    constexpr void* Object() const
    {
        return mObject;
    }
    friend constexpr bool operator==(Handle, Handle) = default;
    friend constexpr auto operator<=>(Handle, Handle) = default;
    friend constexpr bool operator==(Handle h, std::nullptr_t)
    {
        return h.mObject == nullptr;
    }

  private:
    void* mObject = nullptr;
};

// A member of the host object at <base>, by the offset its layout gives. The library is built with
// -fno-strict-aliasing: T is the library's copy of the host's type, which the host asserts has its layout.
template <class T>
T& Field(void* base, uint32_t offset)
{
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(base) + offset);
}

inline void* At(void* base, uint32_t offset)
{
    return static_cast<unsigned char*>(base) + offset;
}

struct Game;
const Game& TheGame();
} // namespace reg2client

template <class View>
struct std::hash<reg2client::Handle<View>>
{
    size_t operator()(reg2client::Handle<View> h) const noexcept
    {
        return std::hash<void*>()(h.Object());
    }
};

#include "game_generated.hpp"

namespace reg2client
{
// The tables the host hands over (they have to live as long as the library is used)
struct Game
{
    LayoutTable layouts;
    OpsTable ops;
    GlobalTable globals;
    FunctionTable functions;
    // The game's sine and cosine tables (Fix16 per 1/4 degree, 1440 each): Ang16's arithmetic reads them
    const Fix16* sinTable;
    const Fix16* cosTable;
};

inline const LayoutTable& Layouts()
{
    return TheGame().layouts;
}
inline const OpsTable& Ops()
{
    return TheGame().ops;
}
} // namespace reg2client

#include "game_views.hpp"
