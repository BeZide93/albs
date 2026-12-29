#pragma once

#include "Layout/FileSelectButtonBase.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class AnimLayout;

// 0xac bytes
class FileSelectBBackButton : public FileSelectButtonBase
{
public:
    SEAD_RTTI_OVERRIDE(FileSelectBBackButton, FileSelectButtonBase);
    FileSelectBBackButton(AnimLayout* parent, const sead::SafeString& name); // 00481F98

};
