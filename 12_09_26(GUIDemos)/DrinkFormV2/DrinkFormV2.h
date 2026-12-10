#ifndef _DrinkFormV2_DrinkFormV2_h
#define _DrinkFormV2_DrinkFormV2_h

#include <CtrlLib/CtrlLib.h>
#include <GridLayoutCtrl/GridLayoutCtrl.h>

using namespace Upp;

#define LAYOUTFILE <DrinkFormV2/DrinkFormV2.lay>
#include <CtrlCore/lay.h>
#include <AutoScroller/AutoScroller.h>

#include "drink.h"


class DrinkFormV2 : public WithMainAppWindow<TopWindow> {
public:
	DrinkFormV2();
private:
	WithDrinkForm<ParentCtrl> scroller_view;
	AutoScroller scroller;
	Option flavor[NUM_FLAV];
};


#endif
