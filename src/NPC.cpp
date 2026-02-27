#include "NPC.hpp"

#include <limits>

NPC::NPC(std::string name, unsigned int health, unsigned int attack, unsigned int speed)
    : Character(name, health, attack, speed),
      team(Team::NPCS),
      originalHealth(getHealth()),
      inRage(false) {
    describe();
}

void NPC::describe() const {
    std::cout << std::string(20, '*') << '\n';
    std::cout << "Team: NPCS\n";
    std::cout << "Status: " << (isAlive() ? "Alive" : "Dead");
    if (this->inRage) {
        std::cout << " (In Rage)";
    }
    std::cout << '\n';
    std::cout << "Name: " << getName()
              << " Health: " << getHealth()
              << " Base Attack: " << getAttack()
              << " Base Speed: " << getSpeed() << '\n';
    std::cout << "Real Attack: " << calculateDamage()
              << " Real Speed: " << calculateSpeed() << '\n';
    std::cout << std::string(20, '*') << std::endl;
}
