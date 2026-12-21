#ifndef INVENTORY_H
#define INVENTORY_H

#include <iostream>
#include "Item.h"

class Inventory {
private:
    int count = 0;
    int capacity = 2;
    Item** items = new Item*[capacity];

public:
    Inventory() = default;

    // A copied inventory would try to delete the same items twice.
    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;

    ~Inventory() 
    {
        
        for (int i = 0; i < count; ++i) 
        {
            delete items[i];
        }
        delete[] items;
    }

    void addItem(Item* item) 
    {
        
        if (item == nullptr) return;

        if (count == capacity) 
        {
            Item** bigger = new Item*[capacity * 2];

            for (int i = 0; i < count; ++i) 
            {
                bigger[i] = items[i];
            }

            // The items are still alive. Only the old array is released.
            delete[] items;
            items = bigger;
            capacity *= 2;
        }

        items[count] = item;
        ++count;
    }

    bool hasItem(char id) const 
    {
        for (int i = 0; i < count; ++i) 
        {
            if (items[i]->getId() == id) 
            {
                return true;
            }
        }
        return false;
    }

    bool removeItem(char id) {
        for (int i = 0; i < count; ++i) 
        {
            if (items[i]->getId() == id) 
            {
                delete items[i];

                // Close the gap and preserve pickup order.
                for (int j = i + 1; j < count; ++j) 
                {
                    items[j - 1] = items[j];
                }

                --count;
                return true;
            }
        }
        return false;
    }

    void print() const {
        std::cout << "Carrying: ";

        if (count == 0) {
            std::cout << "nothing";
        }

        for (int i = 0; i < count; ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << items[i]->getName();
        }

        std::cout << '\n';
    }
};

#endif