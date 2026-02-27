#include "NPC.hpp"

#include <limits>

NPC::NPC(std::string name, unsigned int health, unsigned int attack, unsigned int speed)
    : Character(name, health, attack, speed),
      team(Team::NPCS),
      originalHealth(getHealth()),
      inRage(false) {
    describe();
}
