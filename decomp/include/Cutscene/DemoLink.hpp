#pragma once

#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoLinkPart.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Animator;
class DemoAnimList;
class ModelResource;

// Link in a cutscene: wears the clothes, the bracelet, the gloves and the boots that the player has.
// 0x150 bytes, as far as is known
class DemoLink : public DemoActor
{
public:
    DemoLink() : mPlayerAnimResource(NULL), mClothAnimator(NULL), mSheathAnimator(NULL), mBraceletAnimator(NULL), mGloveAnimator(NULL), mBootsAnimator(NULL) {}
    virtual void loadModel(const sead::SafeString& name); // 004C84D0 v00
    virtual bool createAnimators(DemoAnimList* anims); // 004C7BF4 v08
    void setLook(DemoLinkPart part, s32 look); // 004C8510

    ModelResource* mPlayerAnimResource; // 138
    Animator* mClothAnimator; // 13C
    Animator* mSheathAnimator; // 140
    Animator* mBraceletAnimator; // 144
    Animator* mGloveAnimator; // 148
    Animator* mBootsAnimator; // 14C
};
