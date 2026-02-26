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