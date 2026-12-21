#include <iostream>
#include "Player.h"
#include "Room.h"
#include "Door.h"
#include "KeyLock.h"

int main()
{
    Player player;
    player.placeAt(6, 3);

    // Room takes rows first, then columns.
    Room lobby(5, 9, player);
    Room gallery(5, 7, player);

    Door door(&lobby, 8, 2, &gallery, 0, 2);

    lobby.setDoor(&door);
    gallery.setDoor(&door);

    KeyLock lock('k');
    door.setLock(&lock);

    Item key('k'), potion('p');

    lobby.placeItem(&key, 1, 6);
    lobby.placeItem(&potion, 3, 7);

    Room* currentRoom = &lobby;

    std::cout << "w/a/s/d to move, q to quit. Press Enter.\n";

    currentRoom->draw();
    player.showInventory();

    char command;

    while (std::cin >> command && command != 'q')
    {
        int oldRow = player.getRow();
        int oldCol = player.getCol();

        player.move(command, *currentRoom);

        // Check if the player was blocked.
        if (player.getRow() == oldRow && player.getCol() == oldCol)
        {
            Room* oldRoom = currentRoom;

            Door* currentDoor = currentRoom->getDoor();

            if (currentDoor != nullptr)
            {
                currentRoom = currentDoor->goThrough(
                    player, currentRoom, command
                );
            }

            if (currentRoom == oldRoom)
            {
                std::cout << "You can't go that way.\n";
            }
        }

        
        currentRoom->draw();
        player.showInventory();
    }

    return 0;
}