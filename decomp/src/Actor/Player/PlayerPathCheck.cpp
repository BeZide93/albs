#include "Actor/Player/PlayerPathCheckParts.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerPathCheck.hpp"
#include "Collision/Material.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Types.hpp"

extern f32 data_006A3268;
extern f32 data_006A326C;

bool PlayerPathCheck::onContact(ContactInfo* contact)
{
    sead::Vector3f direction;
    f32 x;
    if (mIgnoresLedges) {
        u16 attribute = contact->mAttribute;
        if ((attribute & 0x7E0) == 0x260 && (attribute & 0x1F) != 2) return false;
    }
    if (!mIsFloorOnly || contact->mNormal.x * 0.0f + contact->mNormal.y * 1.0f + contact->mNormal.z * 0.0f >= 0.1f) {
        u16 attribute2 = contact->mAttribute;
        if ((attribute2 & 0x7E0) == 0x260 && (attribute2 & 0x1F) == 2) {
            if (mIsAngleChecked) {
                makeVector(&direction, mAngle, 1.0f);
                direction.y = 0.0f;
                if (contact->mNormal.x * direction.x + contact->mNormal.y * 0.0f + contact->mNormal.z * direction.z > 0.0f) return false;
            }
        } else if (((attribute2 & 0x1F) != 3 && (attribute2 & 0x1F) != 4 && (attribute2 & 0x1F) != 6 && (attribute2 & 0x1F) != 5) || contact->mNormal.x * 0.0f + contact->mNormal.y * 1.0f + contact->mNormal.z * 0.0f > 0.99f) {
            return false;
        }
        mMaterial = (Material)((u32)(contact->mAttribute & 0x7E0) >> 5);
        mAttribute = contact->mAttribute;
        mNormal = contact->mNormal;
        return true;
    }
    return false;
}

PlayerPathCheck::PlayerPathCheck(s32 ownerId, bool ignoresLedges, bool isFloorOnly, f32 radius)
{
    f32 x = data_006A3268;
    f32 x2 = data_006A326C;
    mContactDelegate.mListener = this;
    (f32&)mContactDelegate.mFunction[0] = x;
    (f32&)mContactDelegate.mFunction[1] = x2;
    mOwnerId = ownerId;
    mRadius = radius;
    mAttribute = 0x1F;
    mAngle = 0;
    mIgnoresLedges = ignoresLedges;
    mIsFloorOnly = isFloorOnly;
    mIsAngleChecked = false;
}

PlayerPathCheck::PlayerPathCheck(s32 angle)
{
    f32 x = data_006A3268;
    f32 x2 = data_006A326C;
    mContactDelegate.mListener = this;
    (f32&)mContactDelegate.mFunction[0] = x;
    (f32&)mContactDelegate.mFunction[1] = x2;
    mOwnerId = 0;
    mRadius = 0.0f;
    mAttribute = 0x1F;
    mAngle = angle;
    mIgnoresLedges = false;
    mIsFloorOnly = false;
    mIsAngleChecked = true;
}
