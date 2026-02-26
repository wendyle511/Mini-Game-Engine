#include "Creature.hpp"

#include <limits>

Creature::Creature(std::string name, unsigned int health, unsigned int attack, unsigned int speed, CreatureType creatureType)
    : Character(name, health, attack, speed),
      creatureType(creatureType) {
    if (this->creatureType == CreatureType::ORC) {
        if (getHealth() > std::numeric_limits<unsigned int>::max() / 2U) {
            setHealth(std::numeric_limits<unsigned int>::max());
        } else {
            setHealth(getHealth() * 2U);
        }
    }
}

CreatureType Creature::getCreatureType() const {
    return this->creatureType;
}

unsigned int Creature::calculateSpeed() const {
    if (this->creatureType == CreatureType::CENTAUR && getTurnsCounter() > 0 && getTurnsCounter() % 2U == 1U) {
        if (getSpeed() > std::numeric_limits<unsigned int>::max() / 2U) {
            return std::numeric_limits<unsigned int>::max();
        }
        return getSpeed() * 2U;
    }
    return getSpeed();
}
