#pragma once

#include "Layout/FileSelectButtonBase.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class AnimLayout;

// 0xac bytes
class FileSelectBStartButton : public FileSelectButtonBase
{
public:
    SEAD_RTTI_OVERRIDE(FileSelectBStartButton, FileSelectButtonBase);
    FileSelectBStartButton(AnimLayout* parent, const sead::SafeString& name); // 00482800

};
