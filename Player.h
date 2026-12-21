#ifndef PLAYER_H
#define PLAYER_H

#include "Room.h"
#include "Inventory.h"

class Player {
private:
    int row = 1, col = 1;
    Inventory inventory;

public:
    int getRow() const {
        return row;
    }

    int getCol() const {
        return col;
    }

    void placeAt(int x, int y) {
        col = x;
        row = y;
    }

    bool hasItem(char id) const {
        return inventory.hasItem(id);
    }

    void showInventory() const {
        inventory.print();
    }

    void move(char key, Room& room) {
        int r = row, c = col;

        switch (key) {
            case 'w': --r; break;
            case 's': ++r; break;
            case 'a': --c; break;
            case 'd': ++c; break;
            default: return;
        }

        // if the move is blocked then nothing will happen.
        if (!room.isOpen(r, c)) return;

        row = r;
        col = c;

        char id = room.takeItem(row, col);

        if (id != 0) {
            inventory.addItem(new Item(id));
        }
    }
};

#endif