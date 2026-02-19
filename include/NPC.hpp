#ifndef NPC_HPP
#define NPC_HPP
#include "Character.hpp"

class NPC : public Character {
    private:
    Team team;
    unsigned int originalHealth;
    bool inRage;
    public:
    NPC(std::string name, unsigned int health, unsigned int attack, unsigned int speed);
    virtual ~NPC() = default;
    void describe() const override;
    bool isInRage() const;
    Team getTeam() const override;
    
    protected:
    void takeDamage(unsigned int damage) override;
    unsigned int calculateDamage() const override;
    unsigned int calculateSpeed() const override;
};
#endif