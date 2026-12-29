#pragma once

#include "Raw.hpp"
#include "Scene/SimpleFader.hpp"

namespace sead { class TaskConstructArg; }

// Fades to an almost white color and back.
// 0x208 bytes, as far as is known
class SimpleWhiteFader : public SimpleFader
{
public:
    SimpleWhiteFader(sead::TaskConstructArg* arg, const char* name) : SimpleFader(arg, name) {}
    ~SimpleWhiteFader(); // 003C2318

};
