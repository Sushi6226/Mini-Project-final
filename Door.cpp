#include "Door.h"
#include "Room.h"
#include "Player.h"

Door::Door(Room* first, int firstX, int firstY,
           Room* second, int secondX, int secondY)
    : first(first), firstX(firstX), firstY(firstY),
      second(second), secondX(secondX), secondY(secondY),
      lock(nullptr)
{
}

int Door::getX(const Room* room) const
{
    if (room == first) return firstX;
    if (room == second) return secondX;
    return -1;
}

int Door::getY(const Room* room) const
{
    if (room == first) return firstY;
    if (room == second) return secondY;
    return -1;
}

Room* Door::goThrough(Player& player, Room* room, char direction)
{
    if (room != first && room != second) return room;

    int dx = 0, dy = 0;

    switch (direction) {
        case 'w': --dy; break;
        case 's': ++dy; break;
        case 'a': --dx; break;
        case 'd': ++dx; break;
        default: return room;
    }

    int x = player.getCol() + dx;
    int y = player.getRow() + dy;

    // Only try the lock when the player walks into the door.
    if (x != getX(room) || y != getY(room)) return room;

    if (lock != nullptr && !lock->isUnlocked()) {
        char id = lock->getKeyId();

        if (player.hasItem(id)) {
            lock->tryKey(id);
        }

        if (!lock->isUnlocked()) return room;
    }

    Room* other;

    if (room == first) {
        other = second;
    } else {
        other = first;
    }
    

    // Take one step past the door in the other room.
    player.placeAt(getX(other) + dx, getY(other) + dy);

    return other;
}

void Door::setLock(KeyLock* lock)
{
    this->lock = lock;
}

KeyLock* Door::getLock() const
{
    return lock;
}