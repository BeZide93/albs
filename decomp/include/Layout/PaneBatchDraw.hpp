#pragma once


class PaneBatch;
namespace nngx { class Command; }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }

nngx::Command* drawPaneBatch(nw::lyt::Drawer* drawer, nngx::Command* command, PaneBatch* batch, nw::lyt::DrawInfo* drawInfo); // 005036A0
