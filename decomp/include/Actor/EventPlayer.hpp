// Plays what belongs to an actor's states and animations by name: an actor has one, and its state machine tells it each state.
#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"

class ActorModel;
class Animator;
class EventPlayerArg;
class EventPlayerTarget;
class StateMachineBase;

namespace xlink {
class EventArgELink;
class HandleELink;
class UserInstanceELink;
class UserInstanceSLink;
} // namespace xlink

namespace nw {
namespace eft {
class EmitterSet;
}
} // namespace nw

class EventPlayer : public sead::IDisposer
{
public:
    EventPlayer();
    virtual ~EventPlayer();

    void start(const sead::SafeString& name);
    void update(bool active, f32 frame);
    void play(const sead::SafeString& name, f32 frame);
    void playEvents(const sead::SafeString& name, s32 kind, f32 frame);
    void setMaterial(s32 material);
    void setVariation(s32 variation);
    void initialize(EventPlayerArg* arg, void* soundHost);
    void changeTarget(EventPlayerTarget* target);
    void calc();                     // moves the effects and sounds on
    void startEffect(xlink::HandleELink* effect, const char* name);
    void playNamed(const sead::SafeString& name); // events that belong neither to an animation nor to a state
    void playEffectSound(xlink::EventArgELink* arg);
    void lightEmitterSet(nw::eft::EmitterSet* emitterSet);

    sead::ListNode mNode;            // 10
    EventPlayer* unk18;              // 18
    void* unk1C;                     // 1C
    xlink::UserInstanceELink* mEffects; // 20
    xlink::UserInstanceSLink* mSounds;  // 24
    ActorModel* mModel;              // 28
    Animator* mAnimator;             // 2C
    StateMachineBase* mStateMachine; // 30
    u16 unk34;                       // 34
    u16 mStateNum;                   // 36
    u16 unk38;                       // 38
    u8 unk3A;                        // 3A
    bool mFollowsEffectFrame;        // 3B the effects are told the frame
    bool mFollowsSoundFrame;         // 3C and the sounds
    u8 unk3D;                        // 3D
    u8 unk3E[2];                     // 3E
};
