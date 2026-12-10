#ifndef DRINK_H
#define DRINK_H
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <set>
#include <map>

enum baseType
{
    COFFEE,
    TEA,
    CREAM
};
enum sizeType
{
    SMALL,
    MED,
    LARGE
};

enum flavType
{
    HAZELNUT,
    APPLE,
    BUTTERPECAN,
    BLUEBERRY,
    CARAMEL,
    PEACH,
    MOCHA,
    RASPBERRY,
    FRENCHVANILLA,
    STRAWBERRY,
    PEPPERMINT,
    MANGO,
    HORCHATA,
    RAZZLEBERRY,
    COOKIESNCREAM,
    BLACKCURRANT,
    ALMOND,
    ORANGE

};
enum tempType
{
    HOT,
    ICE,
    BLEND
};

const int NUM_DAIRY = 6;
const int NUM_FLAV = 18;

const std::string dairyStr[] = {"None",
                                "Skim Milk",
                                "Whole Milk",
                                "Oat Milk",
                                "Cream",
                                "Almond Milk"};
class Drink
{
public:
    Drink(baseType b, tempType t, sizeType s, std::string dairy);
    std::string getBaseStr() const;
    std::string getTemperature() const;
    std::string getSize() const;
    std::string getDairy() const;
    std::string getFlavor() const;
    int getNumFlavor() const;
    double getPrice() const;
    void setBase(baseType b);
    void setTemperature(tempType t);
    void setSize(sizeType s);
    void setDairy(std::string d);
    void addFlavor(flavType);
    void removeFlavor(flavType);
    void removeAllFlavor();
    std::string toString() const;

    static std::map<baseType, std::string> baseToStr; // map for output
    static std::map<std::string, baseType> strToBase; // map for input
    static std::map<sizeType, std::string> sizeToStr;
    static std::map<std::string, sizeType> strToSize;
    static std::map<tempType, std::string> tempToStr;
    static std::map<std::string, tempType> strToTemp;
    static std::map<flavType, std::string> flavToStr;
    static std::map<std::string, flavType> strToFlav;
    static std::map<int, baseType> intToBase;
    static std::map<int, tempType> intToTemp;
    static std::map<int, sizeType> intToSize;
    bool operator>=(const Drink &rightDrink) const;
    friend std::ostream &operator<<(std::ostream &, const Drink &);

private:
    baseType base;
    tempType temp;
    sizeType size;
    std::string dairy;
    std::set<flavType> flavors;
};

#endif