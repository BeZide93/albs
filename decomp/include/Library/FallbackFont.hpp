#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class Camera; }
namespace sead { class Color4f; }
namespace sead { class Projection; }

namespace sead { namespace NullFont { f32 getCharWidth(); } } // 005720B8
namespace sead { namespace NullFont { void end(); } } // 005720C4
namespace sead { namespace NullFont { void begin(); } } // 005720C8
namespace sead { namespace NullFont { void print(sead::Projection* projection, sead::Camera* camera, sead::Matrix34f* matrix, sead::Color4f* color, const char16* text, s32 length); } } // 005720CC
namespace sead { namespace NullFont { f32 getHeight(); } } // 005720D0
