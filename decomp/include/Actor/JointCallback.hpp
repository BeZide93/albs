#pragma once

#include "Types.hpp"

class H3dSkeletonState;

// Its only function is called for each joint while the matrices of a model are made, and may change the joint.
// 0x4 bytes, as far as is known
class JointCallback
{
public:
    virtual bool onJoint(H3dSkeletonState* skeleton, s32 joint) = 0; // v00

};
