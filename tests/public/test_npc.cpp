#include <catch_amalgamated.hpp>
#include "NPC.hpp"


// A derived class to access protected members of NPC for testing purposes
class NPCProb : public NPC {
public:
    NPCProb(const std::string& name, int health, int attack, int speed)
        : NPC(name, health, attack, speed) {}
    using NPC::setHealth;
    using NPC::setAttack;
    using NPC::setSpeed;
    using NPC::setTurnsCounter;
    using NPC::calculateDamage;
    using NPC::calculateSpeed;
    using NPC::takeDamage;
};

namespace{
    TEST_CASE("HW 5 NPC test 1", "[constructorTest]"){
        NPC npc1("Alice", 100, 10, 5);
        CHECK(npc1.getName() == "Alice");
        CHECK(npc1.getHealth() == 100);
        CHECK(npc1.getAttack() == 10);
        CHECK(npc1.getSpeed() == 5);
        CHECK(npc1.getTeam() == Team::NPCS);
        CHECK(npc1.isInRage() == false);

        NPC npc2("Bob", 150, 15, 3);
        CHECK(npc2.getName() == "Bob");
        CHECK(npc2.getHealth() == 150);
        CHECK(npc2.getAttack() == 15);
        CHECK(npc2.getSpeed() == 3);
        CHECK(npc2.getTeam() == Team::NPCS);
        CHECK(npc2.isInRage() == false);
    }

    TEST_CASE("HW 5 NPC test 2", "[descriptionTest]"){
        NPC npc("Charlie", 120, 12, 4);
        std::string expectedDescription = R"(********************
Team: NPCS
Status: Alive
Name: Charlie Health: 120 Base Attack: 12 Base Speed: 4
Real Attack: 12 Real Speed: 4
********************
)";
        std::stringstream buffer;
        // Redirect std::cout to the buffer so we can capture the output
        std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
        NPC npc1("Charlie", 120, 12, 4);
        // End the redirection and restore std::cout
        std::cout.rdbuf(old);
        CHECK(buffer.str() == expectedDescription);
    }

    TEST_CASE("HW 5 NPC test 3", "[protectedSettersTest]"){
        // Using the NPCProb class to access protected setters
        NPCProb npc("Charlie", 120, 12, 4);
        npc.setHealth(80);
        npc.setAttack(20);
        npc.setSpeed(6);
        std::string expectedDescription = R"(********************
Team: NPCS
Status: Alive
Name: Charlie Health: 80 Base Attack: 20 Base Speed: 6
Real Attack: 20 Real Speed: 6
********************
)";
        std::stringstream buffer;
        // Redirect std::cout to the buffer so we can capture the output
        std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
        npc.describe();
        // End the redirection and restore std::cout
        std::cout.rdbuf(old);
        CHECK(buffer.str() == expectedDescription);
    }

    TEST_CASE("HW 5 NPC test 4", "[calculatorsTest]"){
        NPCProb npc("Charlie", 120, 12, 4);
        CHECK(npc.calculateDamage() == 12);
        CHECK(npc.calculateSpeed() == 4);
    }

    TEST_CASE("HW 5 NPC test 5", "[takeDamageTest]"){
        NPCProb npc("Charlie", 120, 12, 4);
        npc.takeDamage(30);
        CHECK(npc.getHealth() == 90);
        CHECK(npc.isAlive() == true);
        CHECK(npc.isInRage() == false);
        CHECK(npc.calculateDamage() == 12);
        CHECK(npc.calculateSpeed() == 4);

        npc.takeDamage(90);
        CHECK(npc.getHealth() == 120);
        CHECK(npc.isAlive() == true);
        CHECK(npc.isInRage() == true);
        CHECK(npc.calculateDamage() == 24);
        CHECK(npc.calculateSpeed() == 8);

        npc.takeDamage(60);
        CHECK(npc.getHealth() == 60);
        CHECK(npc.isAlive() == true);
        CHECK(npc.isInRage() == true);
        CHECK(npc.calculateDamage() == 24);
        CHECK(npc.calculateSpeed() == 8);

        std::string expectedDescription = R"(********************
Team: NPCS
Status: Alive (In Rage)
Name: Charlie Health: 60 Base Attack: 12 Base Speed: 4
Real Attack: 24 Real Speed: 8
********************
)";
        std::stringstream buffer;
        // Redirect std::cout to the buffer so we can capture the output
        std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
        npc.describe();
        // End the redirection and restore std::cout
        std::cout.rdbuf(old);
        CHECK(buffer.str() == expectedDescription);

        npc.takeDamage(60);
        CHECK(npc.getHealth() == 0);
        CHECK(npc.isAlive() == false);

        expectedDescription = R"(********************
Team: NPCS
Status: Dead (In Rage)
Name: Charlie Health: 0 Base Attack: 12 Base Speed: 4
Real Attack: 24 Real Speed: 8
********************
)";
        buffer.str(""); // Clear the buffer
        // Redirect std::cout to the buffer so we can capture the output
        old = std::cout.rdbuf(buffer.rdbuf());
        npc.describe();
        // End the redirection and restore std::cout
        std::cout.rdbuf(old);
        CHECK(buffer.str() == expectedDescription);
    }
}