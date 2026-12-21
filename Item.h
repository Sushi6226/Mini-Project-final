#ifndef ITEM_H
#define ITEM_H

#include <string>

class Item
{
private:
    char id;
    std::string name;

public:
    explicit Item(char letter) : id(letter), name(getNameFromId(letter)) {}

    char getId() const
    {
        return id;
    }

    const std::string& getName() const
    {
        return name;
    }

    static std::string getNameFromId(char id)
    {
        switch (id)
        {
            case 'k': return "key";
            case 'p': return "potion";
            case 'c': return "coin";
            case 'g': return "gem";
            default:  return std::string(1, id);
        }
    }
};

#endif