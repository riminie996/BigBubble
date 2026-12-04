#pragma once

#include "Game/AreaObj/CubeCamera.h"
#include "Game/AreaObj/SwitchArea.h"

class BigBubbleCameraArea : public CubeCameraArea {
public:
    BigBubbleCameraArea(const char* pName);

    virtual ~BigBubbleCameraArea();

    virtual bool isInVolume(const TVec3f& rPosition) const;

    virtual const char* getManagerName() const {
        return "CubeCamera";
    }
};

class BigBubbleSwitchArea : public SwitchArea {
public:
    BigBubbleSwitchArea(const char* pName);

    virtual ~BigBubbleSwitchArea();

    virtual bool isInVolume(const TVec3f& rPosition) const;

    virtual const char* getManagerName() const {
        return "SwitchArea";
    }
};
