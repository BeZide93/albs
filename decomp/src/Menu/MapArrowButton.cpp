#include "Menu/MapArrowButton.hpp"

#include "Layout/ButtonWidget.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/AreaMapArrow.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Types.hpp"

void MapArrowButton::startIn()
{
    u8 direction = mDirection;
    AreaMapArrow** arrows = &sMenuMgr->mAreaMapArrows[0];
    if (direction < 4) arrows = &arrows[direction];
    (*arrows)->mNextState = 3;
    InOutWidget::startIn();
}

void MapArrowButton::onHidden()
{
    u8 direction = mDirection;
    AreaMapArrow** arrows = &sMenuMgr->mAreaMapArrows[0];
    if (direction < 4) arrows = &arrows[direction];
    AreaMapArrow* arrow = *arrows;
    arrow->onHidden();
    arrow->mNextState = 0;
    arrow->mState = 0;
    ButtonWidget::onHidden();
}
