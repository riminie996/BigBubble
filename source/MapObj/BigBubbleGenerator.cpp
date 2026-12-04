#include "MapObj/BigBubbleGenerator.h"
#include "MapObj/BigBubbleHolder.h"
#include "Ride/BigBubble.h"
#include "Game/LiveActor/Spine.h"
#include "Game/Util.h"
#include "Game/Util/ActorMovementUtil.h"
#include "Game/Util/ActorSensorUtil.h"
#include "Game/Util/ActorSwitchUtil.h"
#include "Game/Util/JMapUtil.h"
#include "Game/Util/LiveActorUtil.h"
#include "Game/Util/ObjUtil.h"

namespace {
    static const f32 sActiveDistance = 1500.0f;
    static const f32 sNonActiveDistance = 2000.0f;
    static const f32 sGenerateOffsetY = 60.0f;
};  // namespace

namespace NrvBigBubbleGenerator {
    FULL_NERVE(BigBubbleGeneratorNrvNonActive, BigBubbleGenerator, NonActive);
    FULL_NERVE(BigBubbleGeneratorNrvActive, BigBubbleGenerator, Active);
};  // namespace NrvBigBubbleGenerator

BigBubbleGenerator::BigBubbleGenerator(const char* pName)
    : LiveActor(pName), mSpawnTimer(-1), mMinSize(1.0f), mMaxSize(1.0f), mIsObstruct(0), mShape(-1), mLimitterID(-1), mAttachedBubble(nullptr), mIsShrinkable(false){
    MR::createBigBubbleHolder();
}

void BigBubbleGenerator::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("AirBubbleGenerator", nullptr,nullptr, false);
    MR::connectToSceneMapObj(this);

    initHitSensor(1);
    MR::addBodyMessageSensorReceiver(this);

    MR::initCollisionParts(this, "AirBubbleGenerator", getSensor(nullptr), nullptr);
    initNerve(&NrvBigBubbleGenerator::BigBubbleGeneratorNrvNonActive::sInstance,0);
    initFromJMapParam(rIter);
    makeActorAppeared();
}

void BigBubbleGenerator::initFromJMapParam(const JMapInfoIter& rIter) {
    MR::getJMapInfoArg0NoInit(rIter, &mSpawnTimer);
    if (MR::getJMapInfoArg1NoInit(rIter, &mMinSize)) {
        mMinSize /= 100.0f;
    }
    if (MR::getJMapInfoArg2NoInit(rIter, &mMaxSize)) {
        mMaxSize /= 100.0f;
    }
    MR::getJMapInfoArg3WithInit(rIter, &mLimitterID);

    //4->5  no function matching the arguments could be found,
    MR::getJMapInfoArg5WithInit(rIter, &mShape);

    //restored shrinkable
    MR::getJMapInfoArg7WithInit(rIter, &mIsShrinkable);

    if (MR::useStageSwitchReadAppear(this, rIter)) {
        MR::listenStageSwitchOnOffAppear(this, MR::Functor(this, &BigBubbleGenerator::onActive), MR::Functor(this, &BigBubbleGenerator::offActive));
    }
}

void BigBubbleGenerator::initAfterPlacement() {
    if (mLimitterID != -1) {
        MR::limitBigBubblePosition(&mTranslation, 0.0f, mLimitterID);
    }
}

void BigBubbleGenerator::control() {
    if (mAttachedBubble == nullptr) {
        return;
    }

    if (MR::isDead(mAttachedBubble) || mAttachedBubble->mHost != this) {
        mAttachedBubble = nullptr;
    }
}

void BigBubbleGenerator::onActive() {
    if (isNerve(&NrvBigBubbleGenerator::BigBubbleGeneratorNrvNonActive::sInstance)) {
        MR::invalidateClipping(this);
        setNerve(&NrvBigBubbleGenerator::BigBubbleGeneratorNrvActive::sInstance);
    }
}

void BigBubbleGenerator::offActive() {
    if (isNerve(&NrvBigBubbleGenerator::BigBubbleGeneratorNrvActive::sInstance)) {
        MR::validateClipping(this);
        setNerve(&NrvBigBubbleGenerator::BigBubbleGeneratorNrvNonActive::sInstance);
    }
}

bool BigBubbleGenerator::isActiveRange() {
    return MR::isNearPlayerAnyTime(this, ::sActiveDistance);
}

bool BigBubbleGenerator::isNonActiveRange() {
    return !MR::isNearPlayerAnyTime(this, ::sNonActiveDistance);
}

bool BigBubbleGenerator::tryActive() {
    if (!MR::isValidSwitchAppear(this) && isActiveRange()) {
        MR::invalidateClipping(this);
        setNerve(&NrvBigBubbleGenerator::BigBubbleGeneratorNrvActive::sInstance);
        return true;
    }
    return false;
}

bool BigBubbleGenerator::tryNonActive() {
    if (!MR::isValidSwitchAppear(this) && isNonActiveRange()) {
        MR::validateClipping(this);
        setNerve(&NrvBigBubbleGenerator::BigBubbleGeneratorNrvNonActive::sInstance);
        return true;
    }
    return false;
}

void BigBubbleGenerator::exeNonActive() {
    tryActive();
}

void BigBubbleGenerator::exeActive() {
    bool spawn = false;
    bool attach = false;
    if (mSpawnTimer < 0) {
        if (mAttachedBubble == nullptr) {
            spawn = true;
            attach = true;
        }
    }
    else {
        if (getNerveStep() % mSpawnTimer == 0) {
            spawn = true;
            attach = false;
        }
    }

    if (spawn) {
        TVec3f up;
        MR::calcActorAxisY(&up, this);
        TVec3f pos = mTranslation + up * ::sGenerateOffsetY;
        MR::startBck(this, "Generate",nullptr);

        s32 actionType = (s32)mIsObstruct;
        actionType += mIsShrinkable ? 2 : 0; //By force ?

        BigBubble* bubble = MR::generateBigBubble(this, pos, up, MR::getRandom(mMinSize, mMaxSize), attach, actionType, mShape, mLimitterID);

        if (attach) {
            mAttachedBubble = bubble;
        }
    }

    tryNonActive();
}

NameObj* MR::createBigBubbleGenerator(const char* pName) {
    BigBubbleGenerator* generator = new BigBubbleGenerator(pName);
    generator->mIsObstruct = false;
    return generator;
}

NameObj* MR::createBigObstructBubbleGenerator(const char* pName) {
    BigBubbleGenerator* generator = new BigBubbleGenerator(pName);
    generator->mIsObstruct = true;
    return generator;
}