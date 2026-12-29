#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoAnimKind.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Library/FindText.hpp"
#include "Math/Angle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The angles are in degrees; lights 3 and up are the second set.
void DemoMgr::setLightDirection(s32 light, f32 angleX, f32 angleY)
{
    s32 b48[12];
    if (sLightMgr) {
        makeRotationXY((sead::Matrix33f*)((s32)b48 + 0xC), degToAngle(angleX), degToAngle(angleY));
        field<f32>(b48, 0x0) = 0.0f;
        field<f32>(b48, 0x4) = 0.0f;
        field<f32>(b48, 0x8) = 1.0f;
        transformVector((sead::Vector3f*)b48, (sead::Matrix33f*)((s32)b48 + 0xC), (sead::Vector3f*)b48);
        ((sead::Vector3f*)b48)->normalize();
        if (light >= 3) {
            sLightMgr->setSecondLightDirection((u16)(light - 3), (sead::Vector3f*)b48);
            return;
        }
        sLightMgr->setLightDirection((u16)light, (sead::Vector3f*)b48);
    }
}

sead::Matrix34f* DemoMgr::getActorNodeMatrix(s32 index, s32 node)
{
    DemoActor* actor = mActors[safeIndex(index, 16)];
    if (!actor) return &sIdentityMatrix;
    return actor->getNodeMatrix(node);
}

// Tells an animation's kind by the end of its name in the script and cuts that end off.
DemoAnimKind DemoMgr::cutAnimKind(sead::BufferedSafeString* name)
{
    s32 kind = 0;
    s32 length = name->calcLength();
    s32 newLength = length - 3;
    if ((rfindText(*name, ":NT") >> 0x1F) + 1 != 0) {
        kind = 1;
    } else if ((rfindText(*name, ":VI") >> 0x1F) + 1 != 0) {
        kind = 2;
    } else if ((rfindText(*name, ":MT") >> 0x1F) + 1 != 0) {
        kind = 3;
    } else {
        newLength += 3;
    }
    if (newLength < name->mBufferSize) {
        const char* stringTop = name->mStringTop;
        if (newLength < 0) newLength = 0;
        ((char*)stringTop)[newLength] = 0;
    } else {
        const char* p = name->cstr();
        s32 i = 0;
        while (p[i] != 0) {
            i++;
            if (i > 0x40000) break;
        }
    }
    return (DemoAnimKind)kind;
}
