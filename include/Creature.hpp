#ifndef CREATURE_HPP
#define CREATURE_HPP
#include "Character.hpp"

enum CreatureType {
    ORC,
    CENTAUR,
};

class Creature : virtual public Character {
    private:
    CreatureType creatureType;

    public:
    Creature(std::string name, unsigned int health, unsigned int attack, unsigned int speed, CreatureType creatureType);
    virtual ~Creature() = default;
    CreatureType getCreatureType() const;
    
    protected:
    unsigned int calculateSpeed() const override;
};
#endif