#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class LMS_Flowchart;

// The interface that FlowPlayer is built on; it does nothing.
// 0xc bytes, as far as is known
class FlowPlayerBase
{
public:
    virtual ~FlowPlayerBase(); // 004941CC v00
    virtual bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* typeInfo) const { return false; } // never called: not in the game, v08
    virtual const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo() const { return NULL; } // never called: not in the game, v0C
    virtual void start(const sead::SafeString& label) {} // never called: not in the game, v10
    virtual void end() {} // never called: not in the game, v14
    virtual bool isMessageDone() { return false; } // never called: not in the game, v18
    virtual s32 executeEvent() { return 0; } // never called: not in the game, v1C
    virtual s32 evaluateBranch() { return 0; } // never called: not in the game, v20
    virtual void beginNode() {} // never called: not in the game, v24
    virtual bool isAtEnd() { return false; } // never called: not in the game, v28
    virtual void finish() {} // never called: not in the game, v2C
    virtual void closeMessage() {} // never called: not in the game, v30
    virtual bool showMessage() { return true; } // never called: not in the game, v34
    virtual bool leaveMessage() { return true; } // never called: not in the game, v38
    virtual void updateItemRequest() {} // never called: not in the game, v3C
    virtual bool isActorInvolved(Actor* actor) { return false; } // never called: not in the game, v40
    virtual Actor* getSpeakerActor() { return NULL; } // never called: not in the game, v44
    virtual bool showSingleMessage(const sead::SafeString& fileName, const sead::SafeString& label) { return false; } // never called: not in the game, v48

    LMS_Flowchart* mFlowchart; // 4
    s32 mNodeNum; // 8
};
