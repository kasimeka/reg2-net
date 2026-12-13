#include "reg2_schema/schema.hpp"
#include <cstdio>
#include <deque>
#include <string>
#include <vector>

namespace reg2_schema {
namespace {

using net::FieldDesc;

struct MemberDesc {
    const char* name;
    uint8_t bytes;
    bool isSigned;
};

void AppendMembers(const MemberDesc* members, size_t count, std::vector<FieldDesc>& out) {
    for (size_t i = 0; i < count; ++i) {
        out.push_back(FieldDesc{members[i].name, static_cast<uint8_t>(members[i].bytes * 8), members[i].isSigned});
    }
}

void AppendNumbered(std::vector<FieldDesc>& out, const char* prefix, int count, uint8_t bits) {
    static std::deque<std::string> sNames;
    for (int i = 0; i < count; ++i) {
        char name[32];
        std::snprintf(name, sizeof(name), "%s%d", prefix, i);
        sNames.push_back(name);
        out.push_back(FieldDesc{sNames.back().c_str(), bits, false});
    }
}

void PhaseRecordFields(std::vector<FieldDesc>& out) {
    static const FieldDesc kFields[kPhaseFieldCount] = {
        {"phase", 4, false},       {"phase_timer", 16, false}, {"phase_car", 25, false},
        {"throw", 5, false},       {"throw_x", 22, false},     {"throw_y", 22, false},
        {"throw_z", 17, false},    {"throw_rot", 11, false},   {"throw_angle", 11, false},
        {"throw_speed", 18, true}, {"throw_zspeed", 18, true}, {"throw_zaccel", 18, true},
        {"throw_friction", 18, true},
    };
    out.insert(out.end(), kFields, kFields + kPhaseFieldCount);
}

void CarPhysicsFields(std::vector<FieldDesc>& out) {
    static const MemberDesc kPhysics[] = {
        {"mVelReadOnly.x", 4, true},
        {"mVelReadOnly.y", 4, true},
        {"mDamagedUntilCycle", 4, false},
        {"mLastSkidPos[0].x", 4, true},
        {"mLastSkidPos[0].y", 4, true},
        {"mLastSkidPos[1].x", 4, true},
        {"mLastSkidPos[1].y", 4, true},
        {"mLastSkidPos[2].x", 4, true},
        {"mLastSkidPos[2].y", 4, true},
        {"mLastSkidPos[3].x", 4, true},
        {"mLastSkidPos[3].y", 4, true},
        {"mCm1.x", 4, true},
        {"mCm1.y", 4, true},
        {"mCp1.x", 4, true},
        {"mCp1.y", 4, true},
        {"mLinvel1.x", 4, true},
        {"mLinvel1.y", 4, true},
        {"mForceAccum.x", 4, true},
        {"mForceAccum.y", 4, true},
        {"mLinearAccel.x", 4, true},
        {"mLinearAccel.y", 4, true},
        {"mTheta", 2, true},
        {"mGasPedal", 4, true},
        {"mBrakePressure", 4, true},
        {"mAirZVel", 4, true},
        {"mCp3", 4, true},
        {"mZVel", 4, true},
        {"mAngVelRad", 4, true},
        {"mPointingAngRad", 4, true},
        {"mTorqueAccum", 4, true},
        {"mAngularAccel", 4, true},
        {"mFrontSkid", 4, true},
        {"mRearSkid", 4, true},
        {"mState", 4, true},
        {"mTimerSinceLastMove", 1, false},
        {"mIsFootBrakeOn", 1, true},
        {"mIsHandBrakeOn", 1, true},
        {"mIsForwardGasOn", 1, true},
        {"mIsBackwardGasOn", 1, true},
        {"mIsCoasting", 1, true},
        {"mSurfaceType", 4, true},
        {"mBlockSpec", 4, true},
        {"mOilSpinDir", 4, true},
        {"mOilSpinTimer", 1, true},
        {"mCurrentSlopeLength", 1, false},
        {"mCurrentSlopeLeftTiles", 1, true},
        {"mCurrentTileZ", 1, false},
        {"mHandBrakeForce", 1, true},
        {"mCarModel", 1, true},
        {"mSbw", 1, true},
        {"mTpa", 1, true},
        {"mDriveWheelsLockedQ", 1, false},
        {"mTurnDirection", 1, true},
    };
    AppendMembers(kPhysics, sizeof(kPhysics) / sizeof(kPhysics[0]), out);
}

void CarAiFields(std::vector<FieldDesc>& out) {
    static const MemberDesc kAiValues[] = {
        {"mManeuverActive", 1, true},
        {"mProbeX", 1, true},
        {"mProbeY", 1, true},
        {"mAngle", 2, true},
        {"mSpeed", 4, true},
        {"mTargetSpeed", 4, true},
        {"mAcceleration", 4, true},
        {"mFlags", 4, false},
        {"mRouteIdx", 1, true},
        {"mStoppedTimer", 1, false},
        {"mTicksSinceAlloc", 1, false},
        {"mYieldTimer", 1, false},
        {"mArrowStart", 1, true},
        {"mArrowCur", 1, true},
        {"mArrowEnd", 1, true},
        {"mForcedStopTimer", 1, false},
        {"mJunctionTurnDirection", 4, true},
        {"mSeekingRoad", 4, true},
        {"mPrevTargetDirection", 4, true},
        {"mTargetDirection", 4, true},
        {"mProbeDirection", 4, true},
        {"mCurrDirection", 4, true},
        {"mSeekRoadTurn", 4, true},
        {"mAccelCooldown", 2, false},
        {"mRoutePos", 2, true},
        {"mOffRoadTimer", 2, false},
        {"mObstacleTimer", 2, true},
        {"mMaxSpeed", 4, true},
    };
    out.push_back(FieldDesc{"ai", 1, false});
    AppendMembers(kAiValues, sizeof(kAiValues) / sizeof(kAiValues[0]), out);
    out.push_back(FieldDesc{"ai_collided_car", 32, false});
    out.push_back(FieldDesc{"ai_yield_to_car", 32, false});
}

void PedStateFields(std::vector<FieldDesc>& out) {
    static const MemberDesc kPedValues[] = {
        {"mFacingAngle", 2, true},
        {"mAimAngle", 2, true},
        {"mTargetFacingAngle", 2, true},
        {"mFollowCarOffsetAngle", 2, true},
        {"mRotation", 2, true},
        {"mTargetX", 4, true},
        {"mTargetY", 4, true},
        {"mTargetZ", 4, true},
        {"mMoveTargetX", 4, true},
        {"mMoveTargetY", 4, true},
        {"mMoveTargetZ", 4, true},
        {"mInternalTargetX", 4, true},
        {"mInternalTargetY", 4, true},
        {"mInternalTargetZ", 4, true},
        {"mObjectiveTargetX", 4, true},
        {"mObjectiveTargetY", 4, true},
        {"mObjectiveTargetZ", 4, true},
        {"mTargetDistanceLimit", 4, true},
        {"mMaxSpeed", 4, true},
        {"mWalkSpeed", 4, true},
        {"mRunSpeed", 4, true},
        {"mFollowCarOffsetDistance", 4, true},
        {"mInvulnerability", 2, false},
        {"mWantedPoints", 2, true},
        {"mTargetUnseenCounter", 2, false},
        {"mShockCounter", 2, false},
        {"mElectrocutionThreshold", 2, false},
        {"mObjectiveTimer", 2, false},
        {"mInternalObjectiveTimer", 2, false},
        {"mLastVoiceRng", 4, true},
        {"mBf224", 1, false},
        {"mObjectiveStatus", 1, false},
        {"mInternalObjectiveStatus", 1, true},
        {"mHitCount", 1, true},
        {"mMugCount", 1, false},
        {"mPedClass", 4, true},
        {"mJumpOverMode", 4, true},
        {"mLifetimeTimer", 1, true},
        {"mPedType", 4, true},
        {"mOccupation", 4, true},
        {"mEnterCarAsPassenger", 4, true},
        {"mTargetCarDoor", 1, false},
        {"mObjective", 4, true},
        {"mInternalObjective", 4, true},
        {"mWaitCounter", 1, true},
        {"mAttackersCount", 1, false},
        {"mPrevAttackersCount", 1, false},
        {"mKillerIdTimer", 1, false},
        {"mElectrocutionTimer", 1, true},
        {"mRecentCrimeTimer", 1, false},
        {"mGraphicType", 4, true},
        {"mFireMode", 4, true},
        {"mGangCarModel", 4, true},
        {"mThreatSearch", 4, true},
        {"mThreatReaction", 4, true},
        {"mDeathCause", 4, true},
    };
    AppendMembers(kPedValues, sizeof(kPedValues) / sizeof(kPedValues[0]), out);
    out.push_back(FieldDesc{"flags", 32, false});
    out.push_back(FieldDesc{"health", 16, true});
    static const char* const kStateNames[4] = {"state1", "state2", "stored1", "stored2"};
    for (const char* name : kStateNames) {
        out.push_back(FieldDesc{name, 5, false});
    }
    static const char* const kPedRefNames[7] = {
        "attacker", "objective_ped", "internal_ped", "car_thief", "last_punched", "hit_target", "killer"};
    for (const char* name : kPedRefNames) {
        out.push_back(FieldDesc{name, 32, false});
    }
    static const char* const kCarRefNames[4] = {"stolen_car", "objective_car", "target_to_enter", "escape_car"};
    for (const char* name : kCarRefNames) {
        out.push_back(FieldDesc{name, 32, false});
    }
    out.push_back(FieldDesc{"gang", 4, false});
    out.push_back(FieldDesc{"dummy_gang", 4, false});
    static const MemberDesc kCharValues[] = {
        {"mCharState", 4, true},
        {"mTargetRotation", 2, true},
        {"mVelocity", 4, true},
        {"mRunOrJumpSpeed", 4, true},
        {"mVelocityVector.x", 4, true},
        {"mVelocityVector.y", 4, true},
        {"mAnimationState", 4, true},
        {"mAnimationFrame", 1, false},
        {"mFrameTimer", 1, true},
        {"mFrameDelay", 1, true},
        {"mTimer", 2, false},
        {"mRotationJitter", 2, true},
        {"mJumpScaleCounter", 1, true},
        {"mRepulsionTimer", 1, false},
        {"mRepulsionRotation", 2, true},
    };
    AppendMembers(kCharValues, sizeof(kCharValues) / sizeof(kCharValues[0]), out);
    out.push_back(FieldDesc{"group_leader", 32, false});
    out.push_back(FieldDesc{"group_idx", 8, false});
    out.push_back(FieldDesc{"group_type", 8, true});
    out.push_back(FieldDesc{"group_count", 8, false});
    out.push_back(FieldDesc{"group_count2", 8, false});
    out.push_back(FieldDesc{"weapon", 6, false});
    out.push_back(FieldDesc{"weapon2", 6, false});
}

void ShotMotionFields(std::vector<FieldDesc>& out) {
    static const MemberDesc kMotion[] = {
        {"mAngle", 2, true},
        {"mSpeed", 4, true},
        {"mZSpeed", 4, true},
        {"mSavedSpeed", 4, true},
        {"mFriction", 4, true},
        {"mZAccel", 4, true},
        {"mNextDefinitionTimer", 2, true},
        {"mbAirborne", 2, true},
        {"mSpriteCollideMode", 4, true},
        {"mbOnSlope", 1, false},
    };
    AppendMembers(kMotion, sizeof(kMotion) / sizeof(kMotion[0]), out);
}

net::Schema BuildSchema() {
    net::Schema s;
    net::EntityType player = {
        "player",
        {{"x", 22, false},
         {"y", 22, false},
         {"z", 17, false},
         {"rot", 11, false},
         {"in_car", 1, false},
         {"buttons", 22, false},
         {"health", 10, true},
         {"deaths", 8, false},
         {"killer", 6, false},
         {"weapon", 5, false},
         {"frags", 12, true},
         {"points", 32, true}}};
    AppendNumbered(player.fields, "ammo", kPlayerWeapons, 16);
    player.fields.push_back(FieldDesc{"car", 25, false});
    player.fields.push_back(FieldDesc{"state", 6, false});
    player.fields.push_back(FieldDesc{"target", 25, false});
    AppendNumbered(player.fields, "name", kPlayerNameEnd - kPlayerName, 32);
    AppendNumbered(player.fields, "power", kPowerUps, 16);
    player.fields.push_back(FieldDesc{"chatting", 1, false});
    AppendNumbered(player.fields, "chat", kPlayerChatEnd - kPlayerChat, 32);
    player.fields.push_back(FieldDesc{"wanted", 16, true});
    player.fields.push_back(FieldDesc{"money", 32, true});
    player.fields.push_back(FieldDesc{"multiplier", 8, false});
    player.fields.push_back(FieldDesc{"death_events", 8, false});
    player.fields.push_back(FieldDesc{"bonus", 12, false});
    player.fields.push_back(FieldDesc{"invulnerable", 16, false});
    player.fields.push_back(FieldDesc{"reload", 8, false});
    PhaseRecordFields(player.fields);

    net::EntityType car = {
        "car",
        {{"x", 22, false},
         {"y", 22, false},
         {"z", 17, false},
         {"rot", 11, false},
         {"model", 8, false},
         {"driver", 2, false},
         {"damage", 16, false},
         {"areas", 32, false},
         {"wrecked", 2, false},
         {"lights", 8, false},
         {"flash", 8, false},
         {"horn", 8, false},
         {"horn_cooldown", 8, false},
         {"remap", 16, true},
         {"turret", 11, false},
         {"trailer", 25, false},
         {"flags", 16, false}}};
    CarPhysicsFields(car.fields);
    CarAiFields(car.fields);

    net::EntityType ped = {
        "ped",
        {{"x", 22, false},
         {"y", 22, false},
         {"z", 17, false},
         {"rot", 11, false},
         {"remap", 8, false},
         {"car", 25, false},
         {"state", 1, false}}};
    PedStateFields(ped.fields);
    PhaseRecordFields(ped.fields);

    car.fields.push_back(FieldDesc{"age", 6, false});
    ped.fields.push_back(FieldDesc{"age", 6, false});

    net::EntityType world = {
        "world",
        {{"cycle", 32, false},
         {"rand", 32, false},
         {"reach", 10, false},
         {"it", static_cast<uint8_t>(net::BitsFor(net::kMaxPlayers)), false}}};
    AppendNumbered(world.fields, "it_time", net::kMaxPlayers, 16);
    world.fields.push_back(FieldDesc{"zone_turn", 16, true});
    world.fields.push_back(FieldDesc{"round", 16, false});
    world.fields.push_back(FieldDesc{"winner", static_cast<uint8_t>(net::BitsFor(net::kMaxPlayers)), false});
    world.fields.push_back(FieldDesc{"seconds_left", 13, false});
    world.fields.push_back(FieldDesc{"game", 16, false});
    world.fields.push_back(FieldDesc{"seed", 32, false});
    world.fields.push_back(FieldDesc{"lights", 16, false});
    world.fields.push_back(FieldDesc{"phase", 2, false});
    world.fields.push_back(FieldDesc{"phase_left", 10, false});
    world.fields.push_back(FieldDesc{"min_players", static_cast<uint8_t>(net::BitsFor(net::kRoundSlots)), false});
    world.fields.push_back(FieldDesc{"ready", net::kRoundSlots, false});
    world.fields.push_back(FieldDesc{"vote", 2, false});
    world.fields.push_back(FieldDesc{"vote_arg", 8, false});
    world.fields.push_back(FieldDesc{"vote_yes", net::kRoundSlots, false});
    world.fields.push_back(FieldDesc{"vote_no", net::kRoundSlots, false});
    world.fields.push_back(FieldDesc{"vote_left", 7, false});
    AppendNumbered(world.fields, "map_choice", net::kRoundSlots, 4);
    world.fields.push_back(FieldDesc{"ambient", 32, true});
    world.fields.push_back(FieldDesc{"target_ambient", 32, true});
    world.fields.push_back(FieldDesc{"ambient_step", 32, true});
    world.fields.push_back(FieldDesc{"police_level", 3, false});
    world.fields.push_back(FieldDesc{"police_crew_type", 3, false});
    world.fields.push_back(FieldDesc{"police_crew_onscreen", 1, false});
    world.fields.push_back(FieldDesc{"police_firing", 32, false});
    AppendNumbered(world.fields, "pursuit_criminal", 4, 32);
    AppendNumbered(world.fields, "pursuit_level", 4, 3);
    AppendNumbered(world.fields, "pursuit_state", 4, 3);
    AppendNumbered(world.fields, "pursuit_timer", 4, 16);
    AppendNumbered(world.fields, "pursuit_crews", 4, 3);
    AppendNumbered(world.fields, "pursuit_chased", 4, 1);
    AppendNumbered(world.fields, "lead", net::kMaxPlayers, 5);

    net::EntityType object = {
        "object",
        {{"x", 22, false},
         {"y", 22, false},
         {"z", 17, false},
         {"rot", 11, false},
         {"model", 9, false},
         {"idx", 8, false},
         {"age", 6, false}}};

    net::EntityType train = {
        "train",
        {{"x", 22, false},
         {"y", 22, false},
         {"z", 17, false},
         {"rot", 11, false},
         {"wagons", 4, false},
         {"reversed", 1, false},
         {"state", 3, false},
         {"stop_phase", 4, false},
         {"wait", 16, true},
         {"hijacked", 1, false},
         {"fleeing", 1, false},
         {"passenger_timer", 8, true},
         {"passengers", 8, true},
         {"speed", 32, true},
         {"driver", 4, false},
         {"station", 7, false},
         {"platform", 3, false},
         {"stopped", 4, false}}};
    AppendNumbered(train.fields, "carriage", kTrainCarriages, 25);
    AppendNumbered(train.fields, "damage", kTrainCarriages, 16);
    AppendNumbered(train.fields, "explosion", kTrainCarriages, 8);

    net::EntityType shot = {
        "shot",
        {{"x", 22, false},
         {"y", 22, false},
         {"z", 18, false},
         {"rot", 11, false},
         {"model", 9, false},
         {"kind", 6, false},
         {"timer", 16, false},
         {"owner", 32, false},
         {"born", 16, false}}};
    ShotMotionFields(shot.fields);

    s.types.push_back(player);
    s.types.push_back(car);
    s.types.push_back(ped);
    s.types.push_back(world);
    s.types.push_back(object);
    s.types.push_back(train);
    s.types.push_back(shot);
    return s;
}

}  // namespace

const net::Schema& NetSchema() {
    static const net::Schema s = BuildSchema();
    return s;
}

}  // namespace reg2_schema
