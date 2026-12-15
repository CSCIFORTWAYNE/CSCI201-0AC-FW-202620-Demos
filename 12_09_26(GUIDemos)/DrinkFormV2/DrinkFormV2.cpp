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
	numFlav = 0;
	writeBtn.SetLabel("Complete Order").SetFont(Upp::StdFontZ(16));
	scroller_view.colorHolder.Add(color.HSizePosZ().VSizePosZ());
	color.WithHex();
	
	scroller_view.base = -1;
	scroller_view.size = -1;
	scroller_view.temp = -1;
	scroller_view.numDrinks.SetData(1);
	
	for(int i = 0; i < NUM_DAIRY; i++)
	{
		scroller_view.dairy.Add(AttrText(dairyStr[i]).SetFont(Upp::StdFontZ(16)));
	}
	scroller_view.dairy.SetLineCy(24);
	scroller_view.dairy.GoBegin();
	scroller_view.flavorOptions.SetColumns(1);
	int i = 0;
	optree.SetRoot("All Flavors");
	optree.Add(0, "Gourmand");
	optree.Add(0,"Fruit");
	for(std::map<flavType, std::string>::iterator it = Drink::flavToStr.begin(); it != Drink::flavToStr.end(); ++it)
	{
		//flavor[i].SetLabel(it->second.c_str()).SetFont(Upp::StdFontZ(16));
		//scroller_view.flavorOptions.Add(flavor[i]);
		optree.Add(i%2 + 1, flavor[i], it->second.c_str());
		flavor[i] <<[&, this, i]
		{
			handleFlavor(i);
		};
		i++;
	}
	
	scroller_view.flavorOptions.Add(optree);
	optree.WhenOption = [&, this]
	{
		for(int i = 0; i < NUM_FLAV; i++)
		{
			handleFlavor(i);
		}
	};
	scroller_view.base << [&,this]
	{
		b = Drink::intToBase[(int)scroller_view.base];
		if(theDrink != nullptr)
		{
			theDrink->setBase(b);
		}
		checkPrice();
	};
	scroller_view.size << [&, this]
	{
		s = Drink::intToSize[scroller_view.size.GetData()];
		if(theDrink != nullptr)
		{
			theDrink->setSize(s);
		}
		checkPrice();
	};
	scroller_view.temp << [&, this]
	{
		t = Drink::intToTemp[scroller_view.temp.GetData()];
		if(theDrink != nullptr)
		{
			theDrink->setTemperature(t);
		}
		checkPrice();
	};
	
	scroller_view.dairy << [&, this]
	{
		d = scroller_view.dairy.GetData().ToString().ToStd();
		if(theDrink != nullptr)
		{
			theDrink->setDairy(d);
		}
		checkPrice();
	};
	scroller_view.addBtn << [&, this]
	{
		saveDrink();
		
	};
	writeBtn << [&, this]
	{
		saveOrder();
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
		if(numFlav != theDrink->getNumFlavor())
		{
			theDrink->removeAllFlavor();
			for(int i = 0; i < NUM_FLAV && theDrink->getNumFlavor() != numFlav; i++)
			{
				std::string flavStr = getFlavorStr(i);
				if(flavor[i].Get())
				{
					theDrink->addFlavor(Drink::strToFlav[flavStr]);
				}
			}
		}
		
		std::ostringstream priceStr;
		priceStr << std::setprecision(2) << std::fixed << std::showpoint;
		priceStr << "$" << theDrink->getPrice();
		scroller_view.price.SetData(priceStr.str());
	}
}

void DrinkFormV2::handleFlavor(int i)
{
	if(theDrink != nullptr)
	{
		std::string flavStr = getFlavorStr(i);
		
		if(flavor[i].Get())
		{
			theDrink->addFlavor(Drink::strToFlav[flavStr]);
			numFlav++;
		}
		else
		{
			theDrink->removeFlavor(Drink::strToFlav[flavStr]);
			numFlav--;
		}
	}
	else
	{
		if(flavor[i].Get())
		{
			numFlav++;
		}
		else
		{
			numFlav--;
		}
	}
	checkPrice();
}
std::string DrinkFormV2::getFlavorStr(int i)
{
	std::string flavStr = flavor[i].GetLabel().ToStd();
	std::transform(flavStr.begin(), flavStr.end(), flavStr.begin(), ::tolower);
	return flavStr;
}

void DrinkFormV2::saveDrink()
{
	if(theDrink == nullptr)
	{
		if(scroller_view.size.GetData() == -1)
		{
			int response = ErrorYesNo("No size selected.\n Would you like to order a small?");
			if(!response)
			{
				return;
			}
			else
			{
				scroller_view.size = 0;
				s = SMALL;
				checkPrice();
			}
		}
		if(scroller_view.base.GetData() == -1)
		{
			int response = ErrorYesNo("No base selected.\n Would you like to order a cream drink?");
			if(!response)
			{
				return;
			}
			else
			{
				scroller_view.base = 2;
				b = CREAM;
				checkPrice();
			}
		}
		if(scroller_view.temp.GetData() == -1)
		{
			int response = ErrorYesNo("No temperature selected.\n Would you like to order a hot drink?");
			if(!response)
			{
				return;
			}
			else
			{
				scroller_view.temp = 0;
				t = HOT;
				checkPrice();
			}
		}
	}
	std::string colorStr = color.GetData().ToString().ToStd();
	int numDrinks = scroller_view.numDrinks.GetData();
	for (int i = 0; i < numDrinks; i++)
	{
		Drink * drinkToAdd = new Drink(*theDrink);
		order.push_back(drinkToAdd);
		std::ostringstream drinkStr;
		drinkStr << *theDrink << std::endl;
		scroller_view.drinkList.Append(drinkStr.str());
	}
	delete theDrink;
	scroller_view.base = -1;
	scroller_view.temp = -1;
	scroller_view.size = -1;
	theDrink = nullptr;
	scroller_view.dairy.GoBegin();
	numFlav = 0;
	scroller_view.numDrinks.SetData(1);
	optree.Set(0,0);
	/*for(int i = 0; i < NUM_FLAV; i++)
	{
		flavor[i] = 0;
	}*/
	scroller_view.price.SetData("");
	scroller_view.writeBtnHolder.Add(writeBtn.HSizePosZ().VSizePosZ());
}

void DrinkFormV2::saveOrder()
{
	//std::ofstream outFile("order.txt");
	SelectFileOut outFile("Text files\t*.txt");
	std::ostringstream out;
	out << std::setprecision(2) << std::showpoint << std::fixed;
	
	double total = 0;
	for(Drink * d : order)
	{
		outFile << d->toString() << "\n";
		total += d->getPrice();
	}
	out << "Total: $" << total;
	outFile << out.str();
	outFile.Close();
	Close();
	
}

DrinkFormV2::~DrinkFormV2()
{
	delete theDrink;
	for(Drink *d:order)
	{
		delete d;
	}
	theDrink = nullptr;
}