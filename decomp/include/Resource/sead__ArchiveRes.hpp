#pragma once

#include "Resource/DirectResource.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class ArchiveRes; }

// 0x24 bytes, as far as is known
class sead::ArchiveRes : public sead::DirectResource
{
public:
    SEAD_RTTI_OVERRIDE(sead::ArchiveRes, sead::DirectResource);
};
