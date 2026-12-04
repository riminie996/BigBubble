#include "AreaObj/BigBubbleCameraArea.h"
#include "MapObj/BigBubbleHolder.h"

BigBubbleCameraArea::BigBubbleCameraArea(const char* pName) : CubeCameraArea(pName) {
}

bool BigBubbleCameraArea::isInVolume(const TVec3f& rPosition) const {
    if (MR::isPlayerBindedBigBubble()) {
        return CubeCameraArea::isInVolume(rPosition);
    }

    return false;
}

BigBubbleSwitchArea::BigBubbleSwitchArea(const char* pName) : SwitchArea(pName) {
}

bool BigBubbleSwitchArea::isInVolume(const TVec3f& rPosition) const {
    if (MR::isPlayerBindedBigBubble()) {
        return AreaObj::isInVolume(rPosition);
    }

    return false;
}

BigBubbleCameraArea::~BigBubbleCameraArea() {
}

BigBubbleSwitchArea::~BigBubbleSwitchArea() {
}
