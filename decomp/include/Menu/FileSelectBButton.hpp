#pragma once

#include "Layout/FileSelectButtonBase.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class AnimLayout;

// 0xac bytes
class FileSelectBButton : public FileSelectButtonBase
{
public:
    SEAD_RTTI_OVERRIDE(FileSelectBButton, FileSelectButtonBase);
    FileSelectBButton(AnimLayout* parent, const sead::SafeString& name); // 00482360
    virtual void updateWait(); // 00482218 v28

};
