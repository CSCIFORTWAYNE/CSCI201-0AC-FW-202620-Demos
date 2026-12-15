#include "DrinkFormV2.h"


DrinkFormV2::DrinkFormV2()
{
	CtrlLayout(*this, "Drink Order Form");
	Sizeable().Zoomable();
	scroller.EnableScroll();
	Add(scroller.SizePos());
	CtrlLayout(scroller_view);
	scroller.AddPane(scroller_view);
	theDrink = nullptr;
	
	scroller_view.base = -1;
	scroller_view.size = -1;
	scroller_view.temp = -1;
	
	for(int i = 0; i < NUM_DAIRY; i++)
	{
		scroller_view.dairy.Add(AttrText(dairyStr[i]).SetFont(Upp::StdFontZ(16)));
	}
	scroller_view.dairy.SetLineCy(24);
	scroller_view.dairy.GoBegin();
	scroller_view.flavorOptions.SetColumns(3);
	int i = 0;
	for(std::map<flavType, std::string>::iterator it = Drink::flavToStr.begin(); it != Drink::flavToStr.end(); ++it)
	{
		flavor[i].SetLabel(it->second.c_str()).SetFont(Upp::StdFontZ(16));
		scroller_view.flavorOptions.Add(flavor[i]);
		i++;
	}
	
	scroller_view.base << [&,this]
	{
		b = Drink::intToBase[(int)scroller_view.base];
		if(theDrink != nullptr)
		{
			theDrink->setBase(b);
		}
		checkPrice();
	};
}


void DrinkFormV2::checkPrice()
{
	if((int)scroller_view.base != -1 && (int)scroller_view.temp != -1 && (int)scroller_view.size != -1)
	{
		if(theDrink == nullptr)
		{
			d = scroller_view.dairy.GetData().ToString().ToStd();
			theDrink = new Drink(b,t,s,d);
		}
	}
}