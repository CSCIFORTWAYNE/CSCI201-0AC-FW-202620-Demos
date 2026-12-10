#include "DrinkFormV2.h"


DrinkFormV2::DrinkFormV2()
{
	CtrlLayout(*this, "Drink Order Form");
	Sizeable().Zoomable();
	scroller.EnableScroll();
	Add(scroller.SizePos());
	CtrlLayout(scroller_view);
	scroller.AddPane(scroller_view);
	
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
}
