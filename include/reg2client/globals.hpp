// The game's globals as the engine names them (game_views.hpp): each one reads the host's global, whose address the
// host gives in GlobalTable, at every use, so it follows the game as it changes (a new game's pools).
#pragma once
#include "game.hpp"

namespace reg2client
{
// A global pointer to a host object (reG2's `PedPool* gPedPool`): `gPedPool->…`, `if (gGame_0x40)`
template <class Ref, void* GlobalTable::* Address>
struct GlobalPtr
{
    Ref Get() const
    {
        return Ref(*static_cast<void**>(TheGame().globals.*Address));
    }
    operator Ref() const
    {
        return Get();
    }
    auto operator->() const
    {
        return Get().operator->();
    }
    explicit operator bool() const
    {
        return static_cast<bool>(Get());
    }
};

// A global host object (reG2's `TagGame gTagGame`): `gTagGame->…`
template <class Ref, void* GlobalTable::* Address>
struct GlobalObject
{
    Ref Get() const
    {
        return Ref(TheGame().globals.*Address);
    }
    operator Ref() const
    {
        return Get();
    }
    auto operator->() const
    {
        return Get().operator->();
    }
};

// A global plain value (reG2's `bool bDo_blood`): read and assigned in place
template <class T, void* GlobalTable::* Address>
struct GlobalValue
{
    T& Get() const
    {
        return *static_cast<T*>(TheGame().globals.*Address);
    }
    operator T&() const
    {
        return Get();
    }
    const GlobalValue& operator=(const T& v) const
    {
        Get() = v;
        return *this;
    }
};
} // namespace reg2client
