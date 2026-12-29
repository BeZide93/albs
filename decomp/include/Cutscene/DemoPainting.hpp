#pragma once

#include "Cutscene/DemoActorBase.hpp"
#include "Cutscene/DemoPaintingDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ContactInfo;
class ModelTexture;
class WallTracer;

// A painting of a cutscene: flies until it meets a wall, then slides along it.
// 0xa0 bytes, as far as is known
class DemoPainting : public DemoActorBase
{
public:
    DemoPainting(); // 001FFD34
    bool onContact(ContactInfo* contact); // 001FF5FC
    void update(); // 001FF628
    void setPaintingVisible(bool isVisible); // 001FF5F0
    bool create(const sead::SafeString& resourceName, const sead::SafeString& modelName, s32 actorIndex, f32 textureScale, f32 width, f32 height, sead::Vector3f* textureCenter); // 001FF22C

    sead::Vector3f mPosition; // 34
    sead::Vector3f mPreviousPosition; // 40
    sead::Vector3f mTextureCenter; // 4C
    sead::Vector3f mWallNormal; // 58
    s32 unk64; // 64
    DemoPaintingDelegate mOwnContactDelegate; // 68
    DemoPaintingDelegate* mContactDelegate; // 78
    ModelTexture* mModelTexture; // 7C
    ActorModel* mPaintingModel; // 80
    WallTracer* mWallTracer; // 84
    s32 mActorIndex; // 88
    f32 mTextureScale; // 8C
    f32 mWidth; // 90
    f32 mHeight; // 94
    f32 mSpeed; // 98
    bool mIsOnWall; // 9C
    bool mIsMirrored; // 9D
    u8 unk9E; // 9E
    u8 unk9F[0x1];
};
