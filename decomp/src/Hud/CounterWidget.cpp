#include "Hud/CounterWidget.hpp"

#include "Layout/InOutWidgetTypes.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Types.hpp"

void CounterWidget::startIn()
{
    setShown(1);
    InOutWidget::startIn();
}

void CounterWidget::setShown(s32 isShown)
{
    nw::lyt::Pane* pane = mPane;
    if (pane) {
        AnimLayout* layout = mLayout;
        if (layout) {
            u8 flags = pane->mFlags;
            s32 wasShown = flags & 1;
            if (wasShown != 0) wasShown = 1;
            if (wasShown != isShown) {
                pane->mFlags = flags & 0xFE | isShown;
                if (isShown != 0) layout->mFlags |= 2;
            }
        }
    }
}

void CounterWidget::reset()
{

}

void CounterWidget::forgetNumber()
{

}

void CounterWidget::onHidden()
{
    InOutWidget::onHidden();
    setShown(0);
}
