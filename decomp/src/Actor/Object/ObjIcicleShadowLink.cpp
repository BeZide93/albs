#include "Actor/Object/ObjIcicle.hpp"
#include "Collision/ContactDelegate.hpp"

// For the icicles of a shadow Link: they hit the player.
void ObjIcicle::setShadowLinkAttack()
{
    mLayer = 3;
    mCollider.mAttr.unk12 = 0x1F00;
    mCollider.mContactDelegate = (ContactDelegate*)&mAttackDelegate;
}
