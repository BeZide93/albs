#include "Layout/WidgetGroup.hpp"

#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void WidgetGroup::startIn()
{
    InOutWidget::startIn();
    LayoutWindow* window = mWindow;
    if (window) {
        LayoutWidget** widgets = mWidgets.ptrs();
        LayoutWidget** end = &widgets[mWidgets.mPtrNum];
        while (widgets != end) {
            window->addWidget(*widgets);
            widgets = &widgets[1];
        }
    }
    mIsAdded = true;
}

void WidgetGroup::addChild(LayoutWidget* widget)
{
    mWidgets.pushBack(widget);
    if (mIsAdded) {
        LayoutWindow* window = mWindow;
        if (window) window->addWidget(widget);
    }
}

WidgetGroup::WidgetGroup()
{
    mWidgets.mPtrNum = 0;
    mWidgets.mPtrNumMax = 0;
    mWidgets.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mWidgets)->setBuffer(32, (void*)mWidgetBuffer);
    mIsAdded = false;
}

void WidgetGroup::onHidden()
{
    LayoutWindow* window = mWindow;
    if (window) {
        LayoutWidget** widgets = mWidgets.ptrs();
        LayoutWidget** end = &widgets[mWidgets.mPtrNum];
        while (widgets != end) {
            window->removeWidget(*widgets);
            widgets = &widgets[1];
        }
    }
    mIsAdded = false;
    InOutWidget::onHidden();
}
