#include <catch_amalgamated.hpp>
#include <sstream>
#include <numeric>
#include "Player.hpp"
#include "NPC.hpp"
#include "GameEngine.hpp"

namespace {
    struct NPCPlayerFixture {
        GameEngine engine;
        Player* makePlayer(std::string name, uint health, uint attack, uint speed, JobType jobType, CreatureType creatureType) {
            auto player = new Player(name, health, attack, speed, jobType, creatureType);
            return player;
        }
        NPC* makeNPC(std::string name, uint health, uint attack, uint speed) {
            auto npc = new NPC (name, health, attack, speed);
            return npc;
        }
        void enqueuePlayer(Character* player, int position) {
            engine.inqueue(player, position);
        }
    };
    TEST_CASE_METHOD(NPCPlayerFixture, "HW 5 NPC Player Test 1", "npcPlayerConstructorTest") {
        auto npc1 = makeNPC("Goblin", 50, 5, 8);
        REQUIRE(npc1);
        CHECK(npc1->getName() == "Goblin");
        CHECK(npc1->getHealth() == 50);
        CHECK(npc1->getAttack() == 5);
        CHECK(npc1->getSpeed() == 8);
        CHECK(npc1->getTeam() == Team::NPCS);
        CHECK(npc1->getTurnsCounter() == 0);
        delete npc1;
    }
    TEST_CASE_METHOD(NPCPlayerFixture, "HW 5 NPC Player Test 2", "npcPlayerDeathTest") {
        auto npc = makeNPC("Hydra", 10, 0, 0);
        auto hero = makePlayer("Hero", 200, 30, 15, JobType::WARRIOR, CreatureType::ORC);
        REQUIRE(npc);
        REQUIRE(hero);
        enqueuePlayer(hero, 0);
        enqueuePlayer(npc, 1);
        REQUIRE(npc->isAlive());
        Node* cur = engine.popFront();
        REQUIRE(cur);
        Node* target = engine.findTarget(cur->character->getTeam());
        REQUIRE(target);
        engine.combat(cur, target);
        CHECK(npc->isAlive());
        CHECK(npc->isInRage());
        engine.combat(cur, target);
        REQUIRE(!engine.findTarget(cur->character->getTeam()));
        delete cur->character;
        delete cur;
    }
    TEST_CASE_METHOD(NPCPlayerFixture, "HW 5 ORC Doubles Health Test 3", "orcDoublesHealthTest") {
        auto normalOrc = makePlayer("Normal Orc", 100, 10, 10, JobType::WARRIOR, CreatureType::ORC);
        // Normal orc should have its health doubled
        CHECK(normalOrc->getHealth() == 200);
        delete normalOrc;
    }

    TEST_CASE_METHOD(NPCPlayerFixture, "HW 5 Player Run-time Polymorphism Test 4", "playerPolymorphismTest") {
        auto orion = makePlayer("Orion", 120, 15, 10, JobType::ARCHER, CreatureType::CENTAUR);
        Character *ptr = orion;
        std::stringstream buffer;
        // Redirect std::cout to the buffer so we can capture the output
        std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
        ptr->describe();
        // End the redirection and restore std::cout
        std::cout.rdbuf(old);
        std::string expectedDescription = R"(********************
Team: PLAYERS
Job: ARCHER Creature: CENTAUR Status: Alive
Name: Orion Health: 120 Base Attack: 15 Base Speed: 10
Real Attack: 15 Real Speed: 10
********************
)";
        CHECK(buffer.str() == expectedDescription);
        delete orion;
    }

    TEST_CASE("HW 5 Player test 5", "[constructorTest]"){
        Player p1("Alice", 100, 10, 5, JobType::WARRIOR, CreatureType::ORC);
        CHECK(p1.getName() == "Alice");
        CHECK(p1.getHealth() == 200);
        CHECK(p1.getAttack() == 20);
        CHECK(p1.getJobType() == JobType::WARRIOR);
        CHECK(p1.getCreatureType() == CreatureType::ORC);
        CHECK(p1.getTeam() == Team::PLAYERS);

        Player p2("Bob", 150, 15, 3, JobType::ARCHER, CreatureType::CENTAUR);
        CHECK(p2.getName() == "Bob");
        CHECK(p2.getHealth() == 150);
        CHECK(p2.getAttack() == 15);
        CHECK(p2.getJobType() == JobType::ARCHER);
        CHECK(p2.getCreatureType() == CreatureType::CENTAUR);
        CHECK(p2.getTeam() == Team::PLAYERS);
    }

    TEST_CASE("HW 5 Player test 6", "[constructorDescribeTest]"){
        std::stringstream buffer1;
        std::stringstream buffer2;
        // Redirect std::cout to the buffer so we can capture the output
        std::streambuf* old = std::cout.rdbuf(buffer1.rdbuf());
        Player p1("Alice", 100, 10, 5, JobType::WARRIOR, CreatureType::ORC);
        std::cout.rdbuf(buffer2.rdbuf());
        Player p2("Bob", 150, 15, 3, JobType::ARCHER, CreatureType::CENTAUR);
        // End the redirection and restore std::cout
        std::cout.rdbuf(old);
        std::string expectedDescription1 = R"(********************
Team: PLAYERS
Job: WARRIOR Creature: ORC Status: Alive
Name: Alice Health: 200 Base Attack: 20 Base Speed: 5
Real Attack: 20 Real Speed: 5
********************
)";
        std::string expectedDescription2 = R"(********************
Team: PLAYERS
Job: ARCHER Creature: CENTAUR Status: Alive
Name: Bob Health: 150 Base Attack: 15 Base Speed: 3
Real Attack: 15 Real Speed: 3
********************
)";
        CHECK(buffer1.str() == expectedDescription1);
        CHECK(buffer2.str() == expectedDescription2);
    }
}