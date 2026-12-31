#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"

// 0x4 bytes, as far as is known
class DemoActor_34
{
public:
    virtual sead::Matrix34f* getJointMatrix(const char* name) = 0; // v00

};
