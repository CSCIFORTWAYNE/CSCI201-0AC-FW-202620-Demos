#ifndef _DrinkFormV2_DrinkFormV2_h
#define _DrinkFormV2_DrinkFormV2_h

#include <CtrlLib/CtrlLib.h>
#include <GridLayoutCtrl/GridLayoutCtrl.h>

using namespace Upp;

#define LAYOUTFILE <DrinkFormV2/DrinkFormV2.lay>
#include <CtrlCore/lay.h>
#include <AutoScroller/AutoScroller.h>
#include <vector>
#include <sstream>
#include <fstream>

#include "drink.h"


class DrinkFormV2 : public WithMainAppWindow<TopWindow> {
public:
	DrinkFormV2();
	void checkPrice();
	~DrinkFormV2();
	void handleFlavor(int i);
	std::string getFlavorStr(int i);
	void saveDrink();
	void saveOrder();
	
private:
	WithDrinkForm<ParentCtrl> scroller_view;
	AutoScroller scroller;
	Option flavor[NUM_FLAV];
	baseType b;
	tempType t;
	sizeType s;
	std::string d;
	Drink * theDrink;
	std::vector<Drink *> order;
	int numFlav;
	Button writeBtn;
	OptionTree optree;
	ColorPusher color;
};


#endif
