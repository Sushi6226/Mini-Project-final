#ifndef ROOM_H
#define ROOM_H

#include "Item.h"

class Player;
class Door;

class Room {
private:
    int rows, cols;
    char* map;
    const Player* player;
    Door* door;

public:
    Room(int r, int c, const Player& p);

    ~Room() {
        delete[] map;
    }

    Room(const Room&) = delete;
    Room& operator=(const Room&) = delete;

    bool isOpen(int r, int c) const;
    void placeItem(Item* item, int r, int c);
    char takeItem(int r, int c);
    void draw() const;

    void setDoor(Door* door);
    Door* getDoor() const;
};

#endif