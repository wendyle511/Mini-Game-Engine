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

bool NPC::isInRage() const {
    return this->inRage;
}

Team NPC::getTeam() const {
    return this->team;
}

void NPC::takeDamage(unsigned int damage) {
    if (damage >= getHealth()) {
        if (!this->inRage) {
            setHealth(this->originalHealth);
            this->inRage = true;
        } else {
            setHealth(0);
        }
    } else {
        setHealth(getHealth() - damage);
    }
}

unsigned int NPC::calculateDamage() const {
    if (this->inRage) {
        if (getAttack() > std::numeric_limits<unsigned int>::max() / 2U) {
            return std::numeric_limits<unsigned int>::max();
        }
        return getAttack() * 2U;
    }
    return getAttack();
}

unsigned int NPC::calculateSpeed() const {
    if (this->inRage) {
        if (getSpeed() > std::numeric_limits<unsigned int>::max() / 2U) {
            return std::numeric_limits<unsigned int>::max();
        }
        return getSpeed() * 2U;
    }
    return getSpeed();
}
