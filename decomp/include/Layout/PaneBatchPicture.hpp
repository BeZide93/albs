#pragma once

#include "Types.hpp"

class PaneBatch;
namespace nngx { class Command; }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Picture; } }

nngx::Command* drawBatchPicture(nw::lyt::Drawer* drawer, nngx::Command* command, nw::lyt::Picture* picture, PaneBatch* batch, s32 paneIndex, nw::lyt::DrawInfo* drawInfo); // 00503388
