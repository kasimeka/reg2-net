#pragma once
#include <reg2_net/player_limit.hpp>
#include <reg2_net/round_state.hpp>
#include <reg2_net/snapshot.hpp>

namespace reg2_schema {

enum EntityType : uint8_t {
    kEntityPlayer = 0,
    kEntityCar = 1,
    kEntityPed = 2,
    kEntityWorld = 3,
    kEntityObject = 4,
    kEntityTrain = 5,
    kEntityShot = 6,
};

constexpr int kPlayerWeapons = 28;
constexpr int kPowerUps = 17;
constexpr int kPhaseFieldCount = 13;
constexpr int kTrainCarriages = 11;

enum PlayerField {
    kPlayerX = 0,
    kPlayerY,
    kPlayerZ,
    kPlayerRot,
    kPlayerInCar,
    kPlayerButtons,
    kPlayerHealth,
    kPlayerDeaths,
    kPlayerKiller,
    kPlayerWeapon,
    kPlayerFrags,
    kPlayerPoints,
    kPlayerAmmo0,
    kPlayerCar = kPlayerAmmo0 + kPlayerWeapons,
    kPlayerState,
    kPlayerTarget,
    kPlayerName,
    kPlayerNameEnd = kPlayerName + 4,
    kPlayerPowerUp = kPlayerNameEnd,
    kPlayerPowerUpEnd = kPlayerPowerUp + kPowerUps,
    kPlayerChatting = kPlayerPowerUpEnd,
    kPlayerChat,
    kPlayerChatEnd = kPlayerChat + 20,
    kPlayerWanted = kPlayerChatEnd,
    kPlayerMoney,
    kPlayerMultiplier,
    kPlayerDeathEvents,
    kPlayerBonus,
    kPlayerInvulnerable,
    kPlayerReload,
    kPlayerPhase,
};

enum PlayerStateBits {
    kPlayerTransition = 1,
    kPlayerDead = 2,
    kPlayerLeaving = 4,
    kPlayerOnFire = 8,
};

enum CarField {
    kCarX = 0,
    kCarY,
    kCarZ,
    kCarRot,
    kCarModel,
    kCarDriver,
    kCarDamage,
    kCarAreas,
    kCarWrecked,
    kCarLights,
    kCarFlash,
    kCarHorn,
    kCarHornCooldown,
    kCarRemap,
    kCarTurret,
    kCarTrailer,
    kCarFlags,
    kCarPhysics,
};

enum PedField {
    kPedX = 0,
    kPedY,
    kPedZ,
    kPedRot,
    kPedRemap,
    kPedCar,
    kPedState,
    kPedAi,
};

enum WorldField {
    kWorldCycle = 0,
    kWorldRand,
    kWorldReach,
    kWorldIt,
    kWorldItTime,
    kWorldZoneTurn = kWorldItTime + net::kMaxPlayers,
    kWorldRound,
    kWorldWinner,
    kWorldSecondsLeft,
    kWorldGame,
    kWorldSeed,
    kWorldLights,
    kWorldPhase,
    kWorldPhaseLeft,
    kWorldMinPlayers,
    kWorldReady,
    kWorldVote,
    kWorldVoteArg,
    kWorldVoteYes,
    kWorldVoteNo,
    kWorldVoteLeft,
    kWorldMapChoice,
    kWorldAmbient = kWorldMapChoice + net::kRoundSlots,
    kWorldTargetAmbient,
    kWorldAmbientStep,
    kWorldPoliceLevel,
    kWorldPoliceCrewType,
    kWorldPoliceCrewOnscreen,
    kWorldPoliceFiring,
    kWorldPursuitCriminal,
    kWorldPursuitLevel = kWorldPursuitCriminal + 4,
    kWorldPursuitState = kWorldPursuitLevel + 4,
    kWorldPursuitTimer = kWorldPursuitState + 4,
    kWorldPursuitCrews = kWorldPursuitTimer + 4,
    kWorldPursuitChased = kWorldPursuitCrews + 4,
    kWorldLead = kWorldPursuitChased + 4,
};

enum ObjectField {
    kObjX = 0,
    kObjY,
    kObjZ,
    kObjRot,
    kObjModel,
    kObjIdx,
    kObjAge,
};

const net::Schema& NetSchema();

}  // namespace reg2_schema
