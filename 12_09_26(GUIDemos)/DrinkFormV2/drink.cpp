#include "drink.h"

Drink::Drink(baseType b, tempType t, sizeType s, std::string dairy)
{
    setBase(b);
    setTemperature(t);
    setSize(s);
    setDairy(dairy);
}

void Drink::setBase(baseType b)
{
    base = b;
}

void Drink::setTemperature(tempType t)
{
    temp = t;
}

void Drink::setSize(sizeType s)
{
    size = s;
}

void Drink::setDairy(std::string d)
{
    dairy = d;
}

void Drink::addFlavor(flavType f)
{
    flavors.insert(f);
}
void Drink::removeFlavor(flavType f)
{
    flavors.erase(f);
}
void Drink::removeAllFlavor()
{
    flavors.clear();
}
std::string Drink::getBaseStr() const
{
    return baseToStr[base];
}

std::string Drink::getTemperature() const
{
    return tempToStr[temp];
}

std::string Drink::getSize() const
{
    return sizeToStr[size];
}

std::string Drink::getDairy() const
{
    return dairy;
}

std::string Drink::getFlavor() const
{
    std::ostringstream out;
    if (flavors.empty())
    {
        return "None";
    }
    std::set<flavType>::iterator it = flavors.begin();
    out << flavToStr[*it];
    for (++it; it != flavors.end(); ++it)
    {
        out << ", " << flavToStr[*it];
    }
    return out.str();
}

double Drink::getPrice() const
{
    double price = 0;
    switch (size)
    {
    case sizeType::SMALL:
        price = 2;
        break;
    case sizeType::MED:
        price = 3;
        break;
    case sizeType::LARGE:
        price = 4;
        break;
    }
    switch (base)
    {
    case COFFEE:
        price += 2.75;
        break;
    case TEA:
        price += 1.75;
        break;
    case CREAM:
        break;
    }
    switch (temp)
    {
    case HOT:
        break;
    case ICE:
        price += .5;
        break;
    case BLEND:
        price += .75;
        break;
    }
    price += .25 * flavors.size();
    std::string lowerD = dairy;
    std::transform(lowerD.begin(), lowerD.end(), lowerD.begin(), ::tolower);
    if (lowerD == "whole milk")
    {
        price += .75;
    }
    else if (lowerD == "skim milk")
    {
        price += .75;
    }
    else if (lowerD == "cream")
    {
        price += 1.5;
    }
    else if (lowerD == "oat milk")
    {
        price += 2;
    }
    else if (lowerD == "almond milk")
    {
        price += 2;
    }
    else
    {
        price += .5;
    }

    return price;
}

int Drink::getNumFlavor() const
{
    return flavors.size();
}

std::string Drink::toString() const
{
    std::ostringstream out;
    out << std::setprecision(2) << std::fixed << std::showpoint;
    out << "Size: " << getSize() << std::endl;
    out << "Base: " << getBaseStr() << std::endl;
    out << "Temperature: " << getTemperature() << std::endl;
    out << "Flavor: " << getFlavor() << std::endl;
    out << "Dairy: " << getDairy() << std::endl;
    out << "Price: $" << getPrice() << std::endl;

    return out.str();
}

bool Drink::operator>=(const Drink &rightDrink) const
{
    double lprice = this->getPrice();
    double rprice = rightDrink.getPrice();
    return lprice >= rprice;
}

std::ostream &operator<<(std::ostream &out, const Drink &d)
{
    out << d.toString();
    return out;
}

std::map<baseType, std::string> Drink::baseToStr = {{COFFEE, "Coffee"}, {TEA, "Tea"}, {CREAM, "Cream"}};
std::map<tempType, std::string> Drink::tempToStr = {{HOT, "Hot"},
                                                    {ICE, "Iced"},
                                                    {BLEND, "Blended"}};
std::map<sizeType, std::string> Drink::sizeToStr = {{sizeType::SMALL, "Small"},
                                                    {sizeType::MED, "Medium"},
                                                    {sizeType::LARGE, "Large"}};
std::map<std::string, baseType> Drink::strToBase = {{"COFFEE", COFFEE},
                                                    {"TEA", TEA},
                                                    {"CREAM", CREAM}};
std::map<std::string, tempType> Drink::strToTemp = {{"hot", HOT},
                                                    {"iced", ICE},
                                                    {"blended", BLEND}};
std::map<std::string, sizeType> Drink::strToSize = {{"SMALL", sizeType::SMALL},
                                                    {"MEDIUM", sizeType::MED},
                                                    {"LARGE", sizeType::LARGE}};
std::map<flavType, std::string> Drink::flavToStr = {{HAZELNUT, "Hazelnut"},
                                                    {APPLE, "Apple"},
                                                    {BUTTERPECAN, "Butter Pecan"},
                                                    {BLUEBERRY, "Blueberry"},
                                                    {CARAMEL, "Caramel"},
                                                    {PEACH, "Peach"},
                                                    {MOCHA, "Mocha"},
                                                    {RASPBERRY, "Raspberry"},
                                                    {FRENCHVANILLA, "French Vanilla"},
                                                    {STRAWBERRY, "Strawberry"},
                                                    {PEPPERMINT, "Peppermint"},
                                                    {MANGO, "Mango"},
                                                    {HORCHATA, "Horchata"},
                                                    {COOKIESNCREAM, "Cookies & Cream"},
                                                    {RAZZLEBERRY, "Razzleberry"},
                                                    {BLACKCURRANT, "Blackcurrant"},
                                                    {ORANGE, "Orange"},
                                                    {ALMOND, "Almond"}};

std::map<int, baseType> Drink::intToBase = {{0, COFFEE}, {1, TEA}, {2, CREAM}};
std::map<int, tempType> Drink::intToTemp = {{0, HOT}, {1, ICE}, {2, BLEND}};
std::map<int, sizeType> Drink::intToSize = {{0, SMALL}, {1, MED}, {2, LARGE}};

std::map<std::string, flavType> Drink::strToFlav = {{"hazelnut", HAZELNUT},
                                                    {"apple", APPLE},
                                                    {"butter pecan", BUTTERPECAN},
                                                    {"blueberry", BLUEBERRY},
                                                    {"caramel", CARAMEL},
                                                    {"peach", PEACH},
                                                    {"mocha", MOCHA},
                                                    {"raspberry", RASPBERRY},
                                                    {"french vanilla", FRENCHVANILLA},
                                                    {"strawberry", STRAWBERRY},
                                                    {"peppermint", PEPPERMINT},
                                                    {"mango", MANGO},
                                                    {"horchata", HORCHATA},
                                                    {"cookies & cream", COOKIESNCREAM},
                                                    {"razzleberry", RAZZLEBERRY},
                                                    {"blackcurrant", BLACKCURRANT},
                                                    {"orange", ORANGE},
                                                    {"almond", ALMOND}};