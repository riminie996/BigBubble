#include "AddBigBubbleFunction.h"
#include "MapObj/BigBubbleHolder.h"
#include "Game/Util/StarPointerUtil.h"
#include "Game/Util/LiveActorUtil.h"
#include "Game/Util/DirectDraw.h"
#include "Game/Util/MapUtil.h"
#include "Game/Screen/StarPointerDirector.h"
//
// Since I wasn't sure whether this function originally existed in the original class or namespace, 
// I decided to declare it in its own namespace.
//
namespace AddBigBubbleFunction
{
    //TDDraw::
    void drawFillFan(const TVec3f& rCenter, const TVec3f& rNormal, const TVec3f& rAxis, u32 color, f32 startAngle, f32 endAngle, u32 segments) {
        Mtx startRotation;
        PSMTXRotAxisRad(startRotation, rNormal, startAngle);
        Mtx stepRotation;
        PSMTXRotAxisRad(stepRotation, rNormal, (endAngle - startAngle) / (segments));
        TVec3f axis;
        PSMTXMultVec(startRotation, rAxis, axis);

        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, segments + 2);
        {
            GXPosition3f32(rCenter.x, rCenter.y, rCenter.z);
            GXColor1u32(color);

            for (u32 i = 0; i <= segments; i++) {
                TVec3f point(axis);
                point += rCenter;
                GXPosition3f32(point.x, point.y, point.z);
                GXColor1u32(color);
                PSMTXMultVec(stepRotation, axis, axis);
            }
        }

        GXEnd();
    }
   
}

#include "Game/System/StarPointerOnOffController.h"

extern "C" {
    StarPointerOnOffController* __kAutoMap_8005BCB0(); // getStarPointerOnOffController__29@unnamed@StarPointerUtil_cpp@Fv
}
namespace MR
{
  
    void requestStarPointerModeBigBubble(void* pRequester, const TVec3f& rPosition) {
        __kAutoMap_8005BCB0()->requestMode(pRequester, StarPointerMode_BigBubble);
        StarPointerFunction::getStarPointerDirector()->mNozzleAimPos.set(rPosition);
    }
    bool requestBigBubbleGuidance() {
        return StarPointerFunction::getStarPointerDirector()->mGuidance->request1PGuidance("PointerGuidance_BigBubble", true);
    }

    //MathUtil
    void vecScaleAdd(TVec3f* pA1, const TVec3f* pA2, f32 a3) {
        pA1->x += pA2->x * a3;
        pA1->y += pA2->y * a3;
        pA1->z += pA2->z * a3;
    }
    void orthogonalize(TVec3f* pVec, const TVec3f& rKillDir) {
        JMAVECScaleAdd(
            reinterpret_cast<const Vec*>(&rKillDir),
            reinterpret_cast<const Vec*>(pVec),
            reinterpret_cast<Vec*>(pVec),
            -rKillDir.dot(*pVec)
        );
    }


    bool isPressedMovingWall(const LiveActor* pActor) {
        if (!MR::isBindedWall(pActor)) {
            return false;
        }

        s32 planeNum = pActor->mBinder->mPlaneNum;

        for (s32 i = 0; i < planeNum - 1; i++) {
            const HitInfo* plane1 = pActor->mBinder->getPlane(i);
            const TVec3f* faceNormal = plane1->mParentTriangle.getFaceNormal();

            if (!MR::isWallPolygon(*faceNormal, pActor->mGravity)) {
                continue;
            }

            TVec3f power1;
            plane1->mParentTriangle.calcForceMovePower(&power1, plane1->mHitPos);

            for (s32 j = i + 1; j < planeNum; j++) {
                const HitInfo* plane2 = pActor->mBinder->getPlane(j);
                const TVec3f* faceNormal2 = plane2->mParentTriangle.getFaceNormal();
                if (!MR::isWallPolygon(*faceNormal2, pActor->mGravity)) {
                    continue;
                }

                if (0.0f <= plane1->mParentTriangle.getFaceNormal()->dot(*plane2->mParentTriangle.getFaceNormal())) {
                    continue;
                }

                TVec3f power2;
                plane2->mParentTriangle.calcForceMovePower(&power2, plane2->mHitPos);

                TVec3f diffHit(plane1->mHitPos);
                diffHit.sub(plane2->mHitPos);

                TVec3f diffPower(power2);
                diffPower.sub(power1);

                if (0.0f < diffPower.dot(diffHit)) {
                    return true;
                }
            }
        }

        return false;
    }
}