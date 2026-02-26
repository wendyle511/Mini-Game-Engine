#include "Job.hpp"

#include <limits>

Job::Job(std::string name, unsigned int health, unsigned int attack, unsigned int speed, JobType jobType)
    : Character(name, health, attack, speed),
      jobType(jobType) {
    if (this->jobType == JobType::WARRIOR) {
        if (getAttack() > std::numeric_limits<unsigned int>::max() / 2U) {
            setAttack(std::numeric_limits<unsigned int>::max());
        } else {
            setAttack(getAttack() * 2U);
        }
    }
}

JobType Job::getJobType() const {
    return this->jobType;
}

unsigned int Job::calculateDamage() const {
    if (this->jobType == JobType::ARCHER && getTurnsCounter() > 0 && getTurnsCounter() % 3U == 0U) {
        if (getAttack() > std::numeric_limits<unsigned int>::max() / 4U) {
            return std::numeric_limits<unsigned int>::max();
        }
        return getAttack() * 4U;
    }
    return getAttack();
}
