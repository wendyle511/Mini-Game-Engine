#include "Character.hpp"
#include "NPC.hpp"
#include "Player.hpp"
#include "GameEngine.hpp"

int main(){
    GameEngine game;
    Character* player1 = new Player("Player1", 100, 20, 10, JobType::WARRIOR, CreatureType::ORC);
    Character* player2 = new Player("Player2", 80, 25, 15, JobType::ARCHER, CreatureType::CENTAUR);
    Character* npc1 = new NPC("NPC1", 120, 15, 5);
    Character* npc2 = new NPC("NPC2", 90, 30, 20);
    game.inqueue(player1);
    game.inqueue(player2);
    game.inqueue(npc1);
    game.inqueue(npc2);
    game.run();
    return 0;
}
