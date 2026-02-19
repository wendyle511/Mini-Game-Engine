#ifndef JOB_HPP
#define JOB_HPP
#include "Character.hpp"
enum JobType {
    WARRIOR,
    ARCHER
};

class Job : virtual public Character {
    private:
    JobType jobType;

    public:
    Job(std::string name, unsigned int health, unsigned int attack, unsigned int speed, JobType jobType);
    virtual ~Job() = default;
    JobType getJobType() const;
    
    protected:
    unsigned int calculateDamage() const override;
};

#endif