#include "Player.hpp"

#include <iostream>

Player::Player(std::string name, unsigned int health, unsigned int attack, unsigned int speed, JobType jobtype, CreatureType creaturetype)
    : Character(name, health, attack, speed),
      Job(name, health, attack, speed, jobtype),
      Creature(name, health, attack, speed, creaturetype),
      team(Team::PLAYERS) {
    describe();
}

Team Player::getTeam() const {
    return this->team;
}

void Player::describe() const {
    std::cout << std::string(20, '*') << '\n';
    std::cout << "Team: PLAYERS\n";
    std::cout << "Job: " << (getJobType() == JobType::WARRIOR ? "WARRIOR" : "ARCHER")
              << " Creature: " << (getCreatureType() == CreatureType::ORC ? "ORC" : "CENTAUR")
              << " Status: " << (isAlive() ? "Alive" : "Dead") << '\n';
    std::cout << "Name: " << getName()
              << " Health: " << getHealth()
              << " Base Attack: " << getAttack()
              << " Base Speed: " << getSpeed() << '\n';
    std::cout << "Real Attack: " << calculateDamage()
              << " Real Speed: " << calculateSpeed() << '\n';
    std::cout << std::string(20, '*') << std::endl;
}

void Player::takeDamage(unsigned int damage) {
    if (damage >= getHealth()) {
        setHealth(0);
    } else {
        setHealth(getHealth() - damage);
    }
}
