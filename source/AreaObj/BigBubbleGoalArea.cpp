#include "AreaObj/BigBubbleGoalArea.h"
#include "Ride/BigBubble.h"
#include "AddBigBubbleFunction.h"

#include "Game/Scene/SceneFunction.h"
#include "Game/Util/AreaObjUtil.h"
#include "Game/Util/CameraUtil.h"
#include "Game/Util/DirectDraw.h"
#include "Game/Util/JMapUtil.h"
#include "Game/Util/ObjUtil.h"

namespace {
    static const f32 sMeterUpSpeed = 0.05f;
};  // namespace

BigBubbleGoalArea::BigBubbleGoalArea(const char* pName)
    : AreaObj(pName), mTrans(0.0f, 0.0f, 0.0f), mMeterCapacity(1.0f), mMeterDisplayAmount(), mMeterAmount() {
}

void BigBubbleGoalArea::init(const JMapInfoIter& rIter) {
    AreaObj::init(rIter);

    mMeterCapacity = mObjArg0 <= 0 ? 1.0f : mObjArg0;

    MR::getJMapInfoTrans(rIter, &mTrans);
    MR::connectToScene(this, MR::MovementType_MapObj, -1/*MR::CalcAnimType_None*/, -1/*MR::DrawBufferType_None*/, MR::DrawType_BigBubbleGoal);
}

void BigBubbleGoalArea::addBubble(BigBubble* pBubble) {
    if (isValidSwitchA() && !isOnSwitchA()) {
        f32 volume = pBubble->mVolume;
        mMeterAmount += volume;

        if (mMeterAmount >= mMeterCapacity) {
            mMeterAmount = mMeterCapacity;
        }
    }
}

void BigBubbleGoalArea::movement() {
    if (!isValidSwitchA() || isOnSwitchA()) {
        return;
    }

    if (!(mMeterDisplayAmount < mMeterAmount)) {
        return;
    }

    mMeterDisplayAmount += ::sMeterUpSpeed;

    if (mMeterDisplayAmount >= mMeterCapacity) {
        mMeterDisplayAmount = mMeterCapacity;
        onSwitchA();
        mValidate = false;
        return;
    }

    if (mMeterDisplayAmount > mMeterAmount) {
        mMeterDisplayAmount = mMeterAmount;
    }
}

void BigBubbleGoalArea::draw() const {
    if (!isValidSwitchA() || isOnSwitchA()) {
        return;
    }

    TDDraw::setup(0, 1, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);

    f32 f = TWO_PI * (mMeterDisplayAmount / mMeterCapacity);

    //TDDraw::drawFillFan(mTrans, MR::getCamZdir(), MR::getCamYdir() * 150.0f, 0xFFFF00FF, 0.0f, f, 16);
    //TDDraw::drawFillFan(mTrans, MR::getCamZdir(), MR::getCamYdir() * 150.0f, 0x80FF, f, TWO_PI, 16);
    AddBigBubbleFunction::drawFillFan(mTrans, MR::getCamZdir(), MR::getCamYdir() * 150.0f, 0xFFFF00FF, 0.0f, f, 16);
    AddBigBubbleFunction::drawFillFan(mTrans, MR::getCamZdir(), MR::getCamYdir() * 150.0f, 0x80FF, f, TWO_PI, 16);
}

bool MR::checkBigBubbleGoal(BigBubble* pBubble) {
    BigBubbleGoalArea* goalArea = static_cast<BigBubbleGoalArea*>(MR::getAreaObj("BigBubbleGoalArea", pBubble->mTranslation));

    if (goalArea != nullptr) {
        goalArea->addBubble(pBubble);

        return true;
    }

    return false;
}
