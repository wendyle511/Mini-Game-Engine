#ifndef CHARACTER_HPP
#define CHARACTER_HPP
#include <string>
#include <iostream>
#include <limits>
enum Team{
    PLAYERS,
    NPCS
};

class GameEngine;

class Character{
    friend class GameEngine;

    private:
    std::string name;
    unsigned int health;
    unsigned int attack;
    unsigned int speed;
    unsigned int turnsCounter;

    public:
    Character(std::string name, unsigned int health, unsigned int attack, unsigned int speed);
    virtual ~Character() = default;
    const std::string& getName() const;
    unsigned int getHealth() const;
    unsigned int getAttack() const;
    unsigned int getSpeed() const;
    unsigned int getTurnsCounter() const;
    bool isAlive() const;
    virtual void describe() const;
    virtual Team getTeam() const = 0;
    
    protected:
    void setHealth(unsigned int health);
    void setAttack(unsigned int attack);
    void setSpeed(unsigned int speed);
    void setTurnsCounter(unsigned int turnsCounter);
    virtual unsigned int calculateDamage() const = 0;
    virtual unsigned int calculateSpeed() const = 0;
    virtual void takeDamage(unsigned int damage) = 0;
};
#endif