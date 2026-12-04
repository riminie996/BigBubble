#pragma once
#include "JSystem/JGeometry.h"
#include "Game/LiveActor/LiveActor.h"

//
// Since I wasn't sure whether this function originally existed in the original class or namespace, 
// I decided to declare it in its own namespace.
//
namespace AddBigBubbleFunction
{
    inline f32 abs(f32 x) {
        return x < 0.0f ? -x : x;
    }
    //TDDraw::
    void drawFillFan(const TVec3f& rCenter, const TVec3f& rNormal, const TVec3f& rAxis, u32 color, f32 startAngle, f32 endAngle, u32 segments);

    enum eActionType
    {
        ActionType_Default,
        ActionType_Obstruct,
        ActionType_Shrinkable,
        ActionType_ObstructShrinkable,
    };
}
namespace MR
{
    void requestStarPointerModeBigBubble(void* pRequester, const TVec3f& rPosition);
    bool requestBigBubbleGuidance();
    void vecScaleAdd(TVec3f* pScale, const TVec3f* pAdd, f32 scale);
    void orthogonalize(TVec3f* pVec, const TVec3f& rKillDir);
    bool isPressedMovingWall(const LiveActor* pActor);
}