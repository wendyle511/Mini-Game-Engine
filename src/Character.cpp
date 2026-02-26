#include "Character.hpp"

#include <climits>

namespace {
unsigned int normalizeValue(unsigned int value) {
    if (value > static_cast<unsigned int>(INT_MAX)) {
        return 0;
    }
    return value;
}
}

Character::Character(std::string name, unsigned int health, unsigned int attack, unsigned int speed)
    : name(name.empty() ? "UNNAMED" : name),
      health(normalizeValue(health)),
      attack(normalizeValue(attack)),
      speed(normalizeValue(speed)),
      turnsCounter(0) {}

const std::string& Character::getName() const {
    return this->name;
}

unsigned int Character::getHealth() const {
    return this->health;
}

unsigned int Character::getAttack() const {
    return this->attack;
}

unsigned int Character::getSpeed() const {
    return this->speed;
}

unsigned int Character::getTurnsCounter() const {
    return this->turnsCounter;
}

bool Character::isAlive() const {
    return this->health > 0;
}

void Character::describe() const {
    std::cout << "Name: " << this->name
              << " Health: " << this->health
              << " Base Attack: " << this->attack
              << " Base Speed: " << this->speed << std::endl;
}

void Character::setHealth(unsigned int health) {
    this->health = normalizeValue(health);
}


void Character::setAttack(unsigned int attack) {
    this->attack = normalizeValue(attack);
}

void Character::setSpeed(unsigned int speed) {
    this->speed = normalizeValue(speed);
}

void Character::setTurnsCounter(unsigned int turnsCounter) {
    this->turnsCounter = normalizeValue(turnsCounter);
}
