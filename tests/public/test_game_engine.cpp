#include <catch_amalgamated.hpp>
#include "GameEngine.hpp"
#include "Player.hpp"
#include "NPC.hpp"

namespace{
    TEST_CASE("HW 5 game engine test 1", "[inqueueTest]"){
        GameEngine ge;
        Player *p1 = new Player("Alice", 100, 10, 15, JobType::WARRIOR, CreatureType::ORC);
        Player *p2 = new Player("Bob", 150, 15, 12, JobType::ARCHER, CreatureType::CENTAUR);
        NPC *npc1 = new NPC("Goblin", 50, 5, 8);
        NPC *npc2 = new NPC("Troll", 80, 8, 10);

        ge.inqueue(p1, 90);
        ge.inqueue(p2, 50);
        ge.inqueue(npc1, 55);
        ge.inqueue(npc2, 95);

        Node* frontNode = ge.popFront();
        REQUIRE(frontNode->character == p2);
        delete p2;
        delete frontNode;

        frontNode = ge.popFront();
        REQUIRE(frontNode->character == npc1);
        delete npc1;
        delete frontNode;

        frontNode = ge.popFront();
        REQUIRE(frontNode->character == p1);
        delete p1;
        delete frontNode;
        
        frontNode = ge.popFront();
        REQUIRE(frontNode->character == npc2);
        delete npc2;
        delete frontNode;
    }

    TEST_CASE("HW 5 game engine test 2", "[findTargetTest]"){
        GameEngine ge;
        Player *p1 = new Player("Alice", 100, 10, 15, JobType::WARRIOR, CreatureType::ORC);
        Player *p2 = new Player("Bob", 150, 15, 12, JobType::ARCHER, CreatureType::CENTAUR);
        NPC *npc1 = new NPC("Goblin", 50, 5, 8);
        NPC *npc2 = new NPC("Troll", 80, 8, 10);

        Node *target = ge.findTarget(Team::PLAYERS);
        REQUIRE(target == nullptr);

        ge.inqueue(p1, 90);
        ge.inqueue(p2, 50);
        ge.inqueue(npc1, 55);
        ge.inqueue(npc2, 95);

        target = ge.findTarget(Team::NPCS);
        // the first non-NPC character in the queue is p2
        REQUIRE(target->character == p2);

        target = ge.findTarget(Team::PLAYERS);
        // the first non-Player character in the queue is npc1
        REQUIRE(target->character == npc1);

    }

    TEST_CASE("HW 5 game engine test 3", "[deleteNodeTest]"){
        GameEngine ge;
        Player *p1 = new Player("Alice", 100, 10, 15, JobType::WARRIOR, CreatureType::ORC);
        Player *p2 = new Player("Bob", 150, 15, 12, JobType::ARCHER, CreatureType::CENTAUR);
        NPC *npc1 = new NPC("Goblin", 50, 5, 8);
        NPC *npc2 = new NPC("Troll", 80, 8, 10);

        Node *target = ge.findTarget(Team::PLAYERS);
        REQUIRE(target == nullptr);

        ge.inqueue(p1, 90);
        ge.inqueue(p2, 50);
        ge.inqueue(npc1, 55);
        ge.inqueue(npc2, 95);

        target = ge.findTarget(Team::NPCS);
        // the first non-NPC character in the queue is p2
        REQUIRE(target->character == p2);
        ge.deleteNode(target);

        target = ge.findTarget(Team::NPCS);
        REQUIRE(target->character == p1);
        ge.deleteNode(target);

        target = ge.findTarget(Team::PLAYERS);
        REQUIRE(target->character == npc1);
        ge.deleteNode(target);

        target = ge.findTarget(Team::PLAYERS);
        REQUIRE(target->character == npc2);
        ge.deleteNode(target);

        target = ge.findTarget(Team::PLAYERS);
        REQUIRE(target == nullptr);

    }

    TEST_CASE("HW 5 game engine test 4", "[popFrontTest]"){
        GameEngine ge;
        Player *p1 = new Player("Alice", 100, 10, 15, JobType::WARRIOR, CreatureType::ORC);
        Player *p2 = new Player("Bob", 150, 15, 12, JobType::ARCHER, CreatureType::CENTAUR);
        NPC *npc1 = new NPC("Goblin", 50, 5, 8);
        NPC *npc2 = new NPC("Troll", 80, 8, 10);

        REQUIRE(ge.popFront() == nullptr); // Queue is empty

        ge.inqueue(p1);
        ge.inqueue(p2);
        ge.inqueue(npc1);
        ge.inqueue(npc2);

        Node* frontNode = ge.popFront();
        REQUIRE(frontNode->character == p1);
        // memory cleanup
        delete p1;
        delete frontNode;

        frontNode = ge.popFront();
        REQUIRE(frontNode->character == p2);
        delete p2;
        delete frontNode;

        frontNode = ge.popFront();
        REQUIRE(frontNode->character == npc1);
        delete npc1;
        delete frontNode;

        frontNode = ge.popFront();
        REQUIRE(frontNode->character == npc2);
        delete npc2;
        delete frontNode;

        REQUIRE(ge.popFront() == nullptr); // Queue is empty again
    }

    TEST_CASE("HW 5 game engine test 5", "[runTest]"){
        GameEngine ge;
        std::stringstream buffer;
        std::streambuf* oldCoutBuffer = std::cout.rdbuf(buffer.rdbuf());
        Player *p1 = new Player("Alice", 30, 10, 15, JobType::WARRIOR, CreatureType::ORC);
        NPC *npc1 = new NPC("Goblin", 20, 5, 8);
        ge.inqueue(p1);
        ge.inqueue(npc1);
        ge.run();
        std::cout.rdbuf(oldCoutBuffer); // Restore original buffer

        std::string expectedOutput = R"(********************
Team: PLAYERS
Job: WARRIOR Creature: ORC Status: Alive
Name: Alice Health: 60 Base Attack: 20 Base Speed: 15
Real Attack: 20 Real Speed: 15
********************
********************
Team: NPCS
Status: Alive
Name: Goblin Health: 20 Base Attack: 5 Base Speed: 8
Real Attack: 5 Real Speed: 8
********************
====================
Current Game State: Ongoing...
-> Alice(Player) HP: 60 POS: -5-> Goblin(NPC) HP: 20 POS: 44
====================
Alice attacks Goblin for 20 damage!
====================
Current Game State: Ongoing...
-> Goblin(NPC) HP: 20 POS: -4-> Alice(Player) HP: 60 POS: 50
====================
Goblin attacks Alice for 10 damage!
====================
Current Game State: Ongoing...
-> Alice(Player) HP: 50 POS: -10-> Goblin(NPC) HP: 20 POS: 32
====================
Alice attacks Goblin for 20 damage!
====================
Current Game State: Player Win!
====================
)";
        REQUIRE(buffer.str() == expectedOutput);
    }
}