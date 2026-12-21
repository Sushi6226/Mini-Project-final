#include <iostream>
#include "Room.h"
#include "Player.h"
#include "Door.h"

Room::Room(int r, int c, const Player& p)
    : rows(r), cols(c), map(new char[r * c]),
      player(&p), door(nullptr)
{
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j) {
            bool edge = i == 0 || j == 0 ||
                        i == rows - 1 || j == cols - 1;

            map[i * cols + j] = edge ? '#' : ' ';
        }
    }
}

bool Room::isOpen(int r, int c) const
{
    if (door != nullptr &&
        r == door->getY(this) &&
        c == door->getX(this)) {
        return false;
    }

    return r >= 0 && r < rows &&
           c >= 0 && c < cols &&
           map[r * cols + c] != '#';
}

void Room::placeItem(Item* item, int r, int c)
{
    if (item == nullptr || !isOpen(r, c)) return;
    if (r == player->getRow() && c == player->getCol()) return;

    if (map[r * cols + c] == ' ')
    {
        map[r * cols + c] = item->getId();
    }
}

char Room::takeItem(int r, int c)
{
    if (!isOpen(r, c)) return 0;

    char id = map[r * cols + c];

    if (id < 'a' || id > 'z') return 0;

    map[r * cols + c] = ' ';

    return id;
}

void Room::draw() const
{
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            if (i == player->getRow() && j == player->getCol())
            {
                std::cout << '@';
            }
            else if (door != nullptr &&
                     i == door->getY(this) &&
                     j == door->getX(this))
            {
                std::cout << '+';
            }
            else
            {
                std::cout << map[i * cols + j];
            }
        }

        std::cout << '\n';
    }
}

void Room::setDoor(Door* door)
{
    this->door = door;
}

Door* Room::getDoor() const
{
    return door;
}