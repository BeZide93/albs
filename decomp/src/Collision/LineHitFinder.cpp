#include "Collision/LineHitFinder.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool LineHitFinder::onContact(ContactInfo* contact)
{
    s32 b28[6];
    bool isAccepted;
    if ((lsl(1, contact->mAttribute & 0x1F) & 0x60) == 0) {
        ContactDelegate* filter = mFilter;
        if (filter) {
            isAccepted = filter->invoke(contact);
            if (!isAccepted) return isAccepted;
        }
        if (mIgnoresWireNet && (contact->mAttribute & 0x7E0) == 0x1C0) return false;
        if (mHasHit) {
            ((sead::Vector3f*)b28)->setSub(contact->mPosition, mStart);
            ((sead::Vector3f*)((s32)b28 + 0xC))->setSub(mPosition, mStart);
            f32 distanceX = field<f32>(b28, 0x0);
            f32 distanceZ = field<f32>(b28, 0x8);
            f32 distanceY = field<f32>(b28, 0x4);
            f32 nearestX = field<f32>(b28, 0xC);
            f32 nearestY = field<f32>(b28, 0x10);
            f32 nearestZ = field<f32>(b28, 0x14);
            if (!(nearestX * nearestX + nearestY * nearestY + nearestZ * nearestZ > distanceX * distanceX + distanceY * distanceY + distanceZ * distanceZ)) goto L43;
        }
        mPosition = contact->mPosition;
        mNormal = contact->mNormal;
        mActorId = contact->mOtherId;
        mHasHit = true;
    L43:;
        isAccepted = true;
        return isAccepted;
    }
    return false;
}
