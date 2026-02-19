#ifndef PLAYER_HPP
#define PLAYER_HPP
#include "Job.hpp"
#include "Creature.hpp"
class Player : public Job, public Creature{
    private:
    Team team;

    public:
    Player(std::string name, unsigned int health, unsigned int attack, unsigned int speed, JobType jobtype, CreatureType creaturetype);
    virtual ~Player() = default;
    Team getTeam() const override;
    void describe() const override;

    protected:
    void takeDamage(unsigned int damage) override;
};
#endif