# Mini Game Engine - Inheritance and Friend Classes (C++)

## 1. Purpose and Learning Objectives

In this assignment, you will design and implement a small turn-based role-play combat simulation that demonstrates **inheritance**, **virtual functions**, and **friend classes** in C++.

You will build a minimal game engine in which 2 different teams, **PLAYERS** and **NPCS**, take turns to attack each other based on their postions in the queue.
In this assignment, you will:

* Apply **inheritance hierarchies** to express relationships between objects.
* Use **virtual functions** and **overriding** to define polymorphic behavior.
* Employ **friend class** to coordinate closely related objects.
* Manage object state and formatted console output within a simulation.
---

## 2. Repository Layout

```
hw05_inheritance/
├─ assets/
|  ├─ HW05_UML.svg (UML diagram for class specifications)
│  └─ HW05_UML.txt
├─ include/
│  ├─ catch_amalgamated.hpp (Do not modify or delete it)
│  ├─ test_utils.h (Do not modify or delete it)
│  ├─ Character.hpp
│  ├─ GameEngine.hpp
│  ├─ Job.hpp
│  ├─ NPC.hpp
│  ├─ Player.hpp
│  └─ Creature.hpp
└─ src/
   ├─ Character.cpp
   ├─ GameEngine.cpp
   ├─ hw05_main.cpp
   ├─ Job.cpp
   ├─ NPC.cpp
   ├─ Player.cpp
   └─ Creature.cpp

```
You must complete the implementation of the source files in `src/`, except `hw05_main.cpp`.

---

## 3. Class-by-Class Specifications
![UML](assets/HW05_UML.svg)
To implement the role-playing combat game you must implement the classes outlined in the UML diagram provided. You will utilize the following classes:
- **Character**: The base class for all characters in the game, containing common attributes and methods.
- **Job**: A class representing the job or profession of a player character, with specific attributes and behaviors
- **Creature**: A class representing the creature of a player character, with specific attributes and behaviors.
- **Player**: A class representing a player character, inheriting from both `Job` and `Creature`, and containing additional attributes and methods specific to player characters.
- **NPC**: A class representing a non-player character, inheriting from `Character`, and containing additional attributes and methods specific to NPCs.
- **GameEngine**: A class responsible for managing the game state, including the turn order, character actions, and determining the outcome of the game.

## A Note About Diamond Inheritance

While implementing multiple inheritance you will explore a diamond inheritance structure. This happens when different classes inherit from a common ancestor base class. 

In this assignment, the `Character` class serves as the common base class. The `Job` and `Creature` classes both inherit from `Character`. The `Player` class then inherits from both `Job` and `Creature`, creating a diamond inheritance pattern:

```
     Character
      /     \
    Job     Creature
      \     /
       Player
```

This can cause ambiguity when accessing members of the common base class `Character`. To resolve this, **virtual inheritance** is used so that `Character` is not duplicated, ensuring that derived classes share a single `Character` instance. 

Without virtual inheritance, a `Player` would contain two separate `Character` subobjects (one through `Job`, one through `Creature`). This causes several problems:
- **Duplicates state**: attributes like `name`, `health`, `attack`, `speed` would exist twice
- **Creates ambiguity**: calls like `player.getName()` become ambiguous—which `Character::getName()`?
- **Risks double construction/destruction**: the base class constructor and destructor would be called twice

By using `virtual public Character` in both `Job` and `Creature` class declarations, we ensure that both paths to `Character` share the same instance of `Character`, owned by the most-derived class (`Player`). This allows `Player` to access `Character`'s members without ambiguity and ensures proper construction and destruction of the base class. That is why we avoid the diamond inheritance problem by using virtual inheritance.

---

## Class Specifications
The following sections describe the required attributes and methods for each class. You must implement these according to the specifications provided. Expected outputs are illustrated using placeholder notations like `<name>`, `<health>`, etc. You should replace these (`<name>`, `<health>`, etc.) with the actual values from your implementation.

**NOTE: For all `unsigned int` attribute values, you must check if the values passed in the constructor or during calculation are non-negative or are close to the numeric limits of an unsigned integer, and ensure that the string values passed in the constructor are non-empty. In these cases, invalid input values should automatically be set to zero, clamped to `std::numeric_limits<unsigned int>::max()`, or set to "UNNAMED" for the constructor parameters.**

**The suggested implementation order is Character -> NPC -> Job/Creature -> Player -> GameEngine, but you can implement them in any order you like as long as you meet the specifications.**

### 3.1 Character Class
**Purpose**: The `Character` class serves as the base class for all characters in the game, providing common attributes and methods that will be inherited by both `Player` and `NPC` classes.

**Team Enumeration**: The `Team` enumeration is defined to indicate the team affiliation of a character, with possible values `Team::PLAYERS` and `Team::NPCS`. This will be used to differentiate between player characters and non-player characters in the game.

**Data Members**:
- `std::string name`: The name of the character.
- `unsigned int health`: The health points of the character.
- `unsigned int attack`: The attack power of the character.
- `unsigned int speed`: The speed of the character, which determines turn order.
- `unsigned int turnsCounter`: A counter to track the number of turns taken by the character
- `Team team`: An enumeration to indicate whether the character belongs to the `Team::PLAYERS` or `Team::NPCS` team.

**Member Functions**:
- `Character(std::string name, unsigned int health, unsigned int attack, unsigned int speed)`: Constructor to initialize the character's attributes.
- `virtual ~Character() = default`: Virtual destructor to allow for proper cleanup of derived classes.
- `std::string getName() const`: Returns the name of the character.
- `unsigned int getHealth() const`: Returns the health points of the character.
- `unsigned int getAttack() const`: Returns the attack power of the character.
- `unsigned int getSpeed() const`: Returns the speed of the character.
- `unsigned int getTurnsCounter() const`: Returns the number of turns taken by the character.
- `bool isAlive() const`: Returns `true` if the character's health is greater than 0, indicating that the character is alive; otherwise, returns `false`.
- `virtual void describe() const`: A virtual function to print a description of the character, including its name, health, attack, and speed. This function can be overridden by derived classes to provide more specific descriptions. The output should be formatted as follows (The number of stars are 20 and after the print, start a new line):
```
********************
Base Character Name: <name> Health: <health> Base Attack: <attack> Base Speed: <speed>
********************
```
- `virtual Team getTeam() const = 0`: A pure virtual function to return the team of the character. This function must be implemented by derived classes.
- `void setHealth(unsigned int health)`: Sets the health points of the character.
- `void setAttack(unsigned int attack)`: Sets the attack power of the character.
- `void setSpeed(unsigned int speed)`: Sets the speed of the character.
- `void setTurnsCounter(unsigned int turnsCounter)`: Sets the number of turns taken by the character.
- `virtual unsigned int calculateDamage() const = 0`: A pure virtual function to calculate the damage dealt by the character. This function must be implemented by derived classes to provide specific damage calculations based on character attributes.
- `virtual unsigned int calculateSpeed() const = 0`: A pure virtual function to calculate the effective speed of the character. This function must be implemented by derived classes to provide specific speed calculations based on character attributes.
- `virtual void takeDamage(unsigned int damage) = 0`: A pure virtual function to apply damage to the character, reducing its health accordingly. This function must be implemented by derived classes to provide specific damage-taking behavior.

**friend class**:
- `friend class GameEngine`: The `GameEngine` class is declared as a friend of `Character`, allowing it to access private and protected members of `Character` for managing game state and character interactions.

### 3.2 Job Class
**Purpose**: The `Job` class represents the job or profession of a player character, providing specific attributes and behaviors related to the character's job in the game.

There are 2 different job types: `WARRIOR` and `ARCHER`. Each job type has different attribute with the following rules:
- `WARRIOR`: Will gain twice the attack power directly from the parameters passed in the constructor. (Note: to implement this, you should directly modify the `attack` attribute inherited from `Character` in the constructor **function body** instead of in the initializer list. This is because in diamond inheritance, the most derived class(`Player`) is responsible for constructing the shared base class (`Character`), so that the `Job`'s initializer list will be automatically skipped during the construction of a `Player` object. If you modify the `attack` attribute in the initializer list of `Job`, it will not affect the `attack` attribute of the `Character` base class that is shared with `Player`. Since the `Job`'s constructor body is executed after the `Character` constructor, you are allowed to safely modify the `attack` attribute. Therefore, you should modify the `attack` attribute in the constructor body of `Job` to ensure that it correctly updates the shared `Character` instance's attack value when a `Player` object is created.)
- `ARCHER`: The `attack` attribute remains the same as the base attack passed in the constructor, but the damage calculation will be different based on the number of turns taken. The rule is `ARCHER` will deal 4 times attack damage for each 3rd turn taken. For example, if an `ARCHER` has an attack of 10, it will deal 10 damage on the 1st and 2nd turns, but on the 3rd turn, it will deal 40 damage (4 times the base attack), and then it will reset back to 10 damage for the 4th and 5th turns, and so on.

**JobType Enumeration**: The `JobType` enumeration is defined to indicate the type of job, with possible values `JobType::WARRIOR` and `JobType::ARCHER`. This will be used to determine the specific attributes and behaviors of a player character based on their job.

**Data Members**:
- `JobType jobType`: An enumeration to indicate the type of job, which can be either `JobType::WARRIOR` or `JobType::ARCHER`.
  
**Member Functions**:
- `Job(std::string name, unsigned int health, unsigned int attack, unsigned int speed, JobType jobType)`: Constructor to initialize the job's attributes, including the base character attributes by calling the `Character` constructor. (And remember to modify the `attack` attribute in the constructor body if the job type is `JobType::WARRIOR`.)
- `virtual ~Job() = default`: Virtual destructor to allow for proper cleanup of derived classes.
- `JobType getJobType() const`: Returns the type of job, which can be either `JobType::WARRIOR` or `JobType::ARCHER`.
- `unsigned int calculateDamage() const override`: Overrides the `calculateDamage` function from `Character` to provide specific damage calculations based on the job type. For `JobType::WARRIOR`, the damage is equal to the attack power. For `JobType::ARCHER`, the damage is determined by the number of turns taken, as described in the rules above.

### 3.3 Creature Class
**Purpose**: The `Creature` class represents the creature of a player character, providing specific attributes and behaviors related to the character's racial traits in the game.

There are 2 different creature types: `ORC` and `CENTAUR`. Each creature type has different attribute with the following rules:
- `ORC`: Will gain twice the health points directly from the parameters passed in the constructor. (Similar to `WARRIOR`, you should modify the `health` attribute in the constructor body of `Creature` to ensure that it correctly updates the shared `Character` instance's health value when a `Player` object is created.)
- `CENTAUR`: The `health` attribute remains the same as the base health passed in the constructor, but the speed calculation will be different based on the number of turns taken. The rule is `CENTAUR` will gain 2 extra speed for each turn taken. For example, if a `CENTAUR` has a speed of 5, it will have an effective speed of 5 on the 1st turn, 7 on the 2nd turn, 9 on the 3rd turn, and so on.

**CreatureType Enumeration**: The `CreatureType` enumeration is defined to indicate the type of creature, with possible values `CreatureType::ORC` and `CreatureType::CENTAUR`. This will be used to determine the specific attributes and behaviors of a player character based on their creature.

**Data Members**:
- `CreatureType creatureType`: An enumeration to indicate the type of creature, which can be either `CreatureType::ORC` or `CreatureType::CENTAUR`.

**Member Functions**:
- `Creature(std::string name, unsigned int health, unsigned int attack, unsigned int speed, CreatureType creatureType)`: Constructor to initialize the creature's attributes, including the base character attributes by calling the `Character` constructor. (And remember to modify the `health` attribute in the constructor body if the creature type is `CreatureType::ORC`.)
- `virtual ~Creature() = default`: Virtual destructor to allow for proper cleanup of derived classes
- `CreatureType getCreatureType() const`: Returns the type of creature, which can be either `CreatureType::ORC` or `CreatureType::CENTAUR`.
- `unsigned int calculateSpeed() const override`: Overrides the `calculateSpeed` function from `Character` to provide specific speed calculations based on the creature type. For `CreatureType::ORC`, the effective speed is equal to the base speed. For `CreatureType::CENTAUR`, the effective speed is determined by the number of turns taken, as described in the rules above.
### 3.4 Player Class
**Purpose**: The `Player` class represents a player character in the game, inheriting from both `Job` and `Creature`, and containing additional attributes and methods specific to player characters.

**Data Members**:
-` Team team`: An enumeration to indicate that the player belongs to the `Team::PLAYERS` team. (So it will not be initialized by constructor parameters; instead, you need to hard-code it during the constructor initialization process.)

**Member Functions**:
- `Player(std::string name, unsigned int health, unsigned int attack, unsigned int speed, JobType jobType, CreatureType creatureType)`: Constructor to initialize the player's attributes, including the base character attributes by calling the `Character` constructor, and the job and creature attributes by calling the `Job` and `Creature` constructors. (And remember to modify the `attack` attribute in the constructor body of `Job` if the job type is `JobType::WARRIOR`, and modify the `health` attribute in the constructor body of `Creature` if the creature type is `CreatureType::ORC`.) Also, in the `Player` constructor body, you should call overried `describe()` function to print the description of the player character when a `Player` object is created.(More details about the output format of `describe()` function is provided in following `describe()` function description.)
- `virtual ~Player() = default`: Virtual destructor to allow for proper cleanup of derived classes
- `Team getTeam() const override`: Overrides the `getTeam` function from `Character` to return the `Team::PLAYERS` team.
- `void describe() const override`: Overrides the `describe` function from `Character` to provide a specific description of the player character, including its team, job, and creature. The output should be formatted as follows (The number of stars are 20 and after the print, start a new line):
```
********************
Team: PLAYERS
Job: <jobType> Creature: <creatureType> Status: <Alive/Dead>
Name: <name> Health: <health> Base Attack: <attack> Base Speed: <speed>
Real Attack: <calculated damage> Real Speed: <calculated speed>
********************
```
Where `<jobType>` is the job type of the player (either `WARRIOR`  or `ARCHER`), `<creatureType>` is the creature type of the player (either `ORC` or `CENTAUR`), `<Alive/Dead>` indicates whether the player is alive or dead based on their health, and `<calculated damage>` and `<calculated speed>` are the results of the `calculateDamage()` and `calculateSpeed()` functions, respectively.

if you create a `Player` object with the following attributes:
`Character* player1 = new Player("Player1", 100, 20, 10, JobType::WARRIOR, CreatureType::ORC);`
The output after the construction of `player1` should be:
```
********************
Team: PLAYERS
Job: WARRIOR Creature: ORC Status: Alive
Name: Player1 Health: 200 Base Attack: 40 Base Speed: 10
Real Attack: 40 Real Speed: 10
********************
```

- `void takeDamage(unsigned int damage) override`: Overrides the `takeDamage` function from `Character` to apply damage to the player character, reducing its health accordingly. The player's health should not drop below 0. So if the damage taken is greater than the player's current health, set the player's health to 0.


## 3.5 NPC Class
**Purpose**: The `NPC` class represents a non-player character in the game, inheriting from `Character`, and containing additional attributes and methods specific to NPCs.

**Data Members**:
- `Team team`: An enumeration to indicate that the NPC belongs to the `Team::NPCS` team. (So it will not be initialized by constructor parameters; instead, you need to hard-code it during the constructor initialization process.)
- `unsigned int originalHealth`: A variable to store the original health of the NPC.
- `bool inRage`: A boolean variable to indicate whether the NPC is in rage mode. An NPC enters rage mode when its first time health drops to 0 or below. More details about the rage mode are provided in the `takeDamage()` function description below.
  
**Member Functions**:
- `NPC(std::string name, unsigned int health, unsigned int attack, unsigned int speed)`: Constructor to initialize the NPC's attributes, including the base character attributes by calling the `Character` constructor. The `originalHealth` should be initialized to the value of `health`, and `inRage` should be initialized to `false`. Also, in the `NPC` constructor body, you should call overried `describe()` function to print the description of the NPC when an `NPC` object is created.(More details about the output format of `describe()` function is provided in following `describe()` function description.)
- `virtual ~NPC() = default`: Virtual destructor to allow for proper cleanup of derived classes
- `void describe() const override`: Overrides the `describe` function from `Character` to provide a specific description of the NPC, including its team and rage status. The output should be formatted as follows (The number of stars are 20 and after the print, start a new line):
```
********************
Team: NPCS
Status: <Alive/Dead> (In Rage)
Name: <name> Health: <health> Base Attack: <attack> Base Speed: <speed>
Real Attack: <calculated damage> Real Speed: <calculated speed>
*********************
```
Where `<Alive/Dead>` indicates whether the NPC is alive or dead based on their health, and `(In Rage)` is included in the status if the NPC is in rage mode, and `<calculated damage>` and `<calculated speed>` are the results of the `calculateDamage()` and `calculateSpeed()` functions, respectively.

For example, if you create an `NPC` object with the following attributes:
`Character* npc1 = new NPC("NPC1", 120, 15, 5);`
The output after the construction of `npc1` should be:
```
********************
Team: NPCS
Status: Alive
Name: NPC1 Health: 120 Base Attack: 15 Base Speed: 5
Real Attack: 15 Real Speed: 5
********************
```
- `bool isInRage() const`: A helper function to check if the NPC is currently in rage mode. It returns `true` if the NPC is in rage mode, and `false` otherwise.
- `Team getTeam() const override`: Overrides the `getTeam` function from `Character` to return the `Team::NPCS`
- `void takeDamage(unsigned int damage) override`: Overrides the `takeDamage` function from `Character` to apply damage to the NPC, reducing its health accordingly. The NPC's health should not drop below 0. So if the health first time drops to 0 or below after taking damage, set the NPC's health back to originalHealth and change its `inRage` status to `true`. If the NPC is already in rage mode and takes damage that would drop its health to 0 or below, set the NPC's health to 0 without resetting it back to originalHealth, and keep the `inRage` status as `true`.
- `unsigned int calculateDamage() const override`: Overrides the `calculateDamage` function from `Character` to provide specific damage calculations for NPCs. If the NPC is in rage mode, it will deal double damage (2 times the base attack); otherwise, it will deal damage equal to its base attack.
- `unsigned int calculateSpeed() const override`: Overrides the `calculateSpeed` function from `Character` to provide specific speed calculations for NPCs. If the NPC is in rage mode, it will have double speed (2 times the base speed); otherwise, it will have speed equal to its base speed.
**NOTE: You do not need to change the attack, speed, etc. of the NPC and Player objects when they are dead (health is 0) because they will never be invoked again in the game. So you can just leave the attack, speed, etc. unchanged when the character is dead after taking damage.**

## 3.6 GameEngine Class
**Purpose**: The `GameEngine` class is responsible for managing the game state, including the turn order, character actions, and determining the outcome of the game. In this game engine, we will use doublely linked list to manage the turn order of characters. Each node in the linked list will represent a character and its position in the turn order queue. The `GameEngine` will handle the logic for characters taking turns to attack each other, updating the game state, and determining when the game has ended.

### 3.6.1 Node class
**Purpose**: The `Node` class is a helper class used within the `GameEngine`.

**Data Members**:
- `Character* character`: A pointer to a `Character` object, representing the character associated with this node in the turn order queue.
- `int pos`: An integer representing the position of the node in the turn order queue. The smaller the `pos` value, the earlier the character takes its turn in the game. When the first node's `pos` is smaller or equal to 0, it means it's that character's turn to attack.
- `Node* prev`: A pointer to the previous node in the linked list.
- `Node* next`: A pointer to the next node in the linked list.
  
**Member Functions**:
- `Node()`: Default constructor to initialize the node's attributes. It should initialize `character` to `nullptr`, `pos` to `100`, and `prev` and `next` to `nullptr`.
- `Node(Character* character, int pos = 100, Node* prev = nullptr, Node* next = nullptr)`: Constructor to initialize the node's attributes with the provided values.
- `~Node()`: Destructor to clean up any resources used by the node. Since the `Node` class does not own the `Character` pointer (it is managed by the `GameEngine`), the default destructor is sufficient to handle the character pointer so **PLEASE REMEMBER TO MANUALLY DELETE THE CHARACTER PTR WHEN YOU TRY TO DELETE A NODE IN THE GAMEENGINE CLASS**.

**enum GameState**: The `GameState` enumeration is defined to represent the current state of the game, with possible values `GameState::ONGOING`, `GameState::PLAYERS_WIN`, and `GameState::NPCS_WIN`. This will be used to track the progress of the game and determine when it has ended.

** Data Members**:
- `Node* head`: A pointer to the head of the linked list representing the turn order queue.
- `Node* tail`: A pointer to the tail of the linked list representing the turn order queue.
- `size_t size`: A variable to track the number of nodes (characters) in the linked list.

**member functions**:
- `GameEngine()`: Constructor to initialize the game engine's attributes. It should initialize `head` and `tail` to `nullptr`, and `size` to `0`.
- `~GameEngine()`: Destructor to clean up any resources used by the game engine, including deleting all nodes in the linked list and the characters they point to.
- `void inqueue(Character* character, int pos)`: This function takes a pointer to a `Character` and an integer `pos`, creates a new `Node` with the given character and position, and adds it to the linked list. And you need to make sure the result is in a sorted order based on the `pos` value of the nodes in the linked list (from smallest to largest). If there are multiple nodes with the same `pos` value, the new node should be placed after the existing nodes with the same `pos` value. The `pos` value by default is `100` and it will be the default position for a character when it is first added to the queue.
- `Node* findTarget(Team team)`: This function takes a `Team` enumeration value as input and searches the linked list for the first node that has another type of team (i.e., if the input team is `Team::PLAYERS`, it should look for a node with a character from `Team::NPCS`, and vice versa). It returns a pointer to the first node that matches this condition. If no such node is found, it returns `nullptr`.
- `void deleteNode(Node* node)`: This function takes a pointer to a `Node` as input and removes that node from the linked list, properly updating the `prev` and `next` pointers of the neighboring nodes, as well as the values of `size`, `head`, and `tail`. It also deletes the character pointed to by the node and then deletes the node itself to avoid memory leaks.
- `Node* popFront()`: This function removes and returns the node at the front of the linked list (the node with the smallest `pos` value). Since the node at the front is about to take turns and push back to the queue after its turn, you should not delete it in this function.
- `void combat(Node* attackerNode, Node* targetNode)` (Provided): This function takes two pointers to `Node` objects as input, representing the attacker and the target in a combat scenario. The function should calculate the damage dealt by the attacker to the target using the `calculateDamage()` function of the attacker's character, and then apply that damage to the target using the `takeDamage()` function of the target's character. The function should also print out a message indicating the attacker's name, the target's name, and the amount of damage dealt in the following format:
```
<attacker name> attacks <target name> for <damage> damage!
```
If the target's health drops to 0 or below after taking damage, the target is considered defeated and should be removed from the linked list using the `deleteNode()` function. Finally, the attacker's turn counter should be incremented by 1.

- `GameState display() const`(Provided): This function displays the current state of the game by printing out the Characters name, health and position in the queue. Also, it will update the game state to check if the game is ongoing, if the players win or if the npcs win.

- `void update()`(Provided): This function updates the positions of the Characters in the queue based on their speed until the first node's position is smaller or equal to 0, which means it's that character's turn to attack. If there is any node's initial health is 0, it means that character is already dead before the game starts, so the function will automatically remove that node from the queue during the update process.

- `void run()`(Provided): This function runs the main game loop, which continues until the game state is no longer `GameState::ONGOING`. In each iteration of the loop, it will first update the queue, then display the order of characters in the queue. After that it pops the front node from the queue to get the current character taking its turn, finds a target by calling `findTarget()` for that character to attack, and then calls the `combat()` function to execute the attack. After each attack, it will put the current character back into the queue with a new position (current position + 100) and delete the old Node by calling `inquque()`.

## 4 Example Usage and output
The `hw05_main.cpp` file contains an example usage of the classes you have implemented.
The excpected output is:
```
********************
Team: PLAYERS
Job: WARRIOR Creature: ORC Status: Alive
Name: Player1 Health: 200 Base Attack: 40 Base Speed: 10
Real Attack: 40 Real Speed: 10
********************
********************
Team: PLAYERS
Job: ARCHER Creature: CENTAUR Status: Alive
Name: Player2 Health: 80 Base Attack: 25 Base Speed: 15
Real Attack: 25 Real Speed: 15
********************
********************
Team: NPCS
Status: Alive
Name: NPC1 Health: 120 Base Attack: 15 Base Speed: 5
********************
********************
Team: NPCS
Status: Alive
Name: NPC2 Health: 90 Base Attack: 30 Base Speed: 20
********************
====================
Current Game State: Ongoing...
-> NPC2(NPC) HP: 90 POS: 0-> Player2(Player) HP: 80 POS: 25-> Player1(Player) HP: 200 POS: 50-> NPC1(NPC) HP: 120 POS: 75
====================
NPC2 attacks Player2 for 30 damage!
====================
Current Game State: Ongoing...
-> Player2(Player) HP: 50 POS: -5-> Player1(Player) HP: 200 POS: 30-> NPC2(NPC) HP: 90 POS: 60-> NPC1(NPC) HP: 120 POS: 65
====================
Player2 attacks NPC2 for 25 damage!
====================
Current Game State: Ongoing...
-> Player1(Player) HP: 200 POS: 0-> NPC2(NPC) HP: 65 POS: 0-> Player2(Player) HP: 50 POS: 44-> NPC1(NPC) HP: 120 POS: 50
====================
Player1 attacks NPC2 for 40 damage!
====================
Current Game State: Ongoing...
-> NPC2(NPC) HP: 25 POS: 0-> Player2(Player) HP: 50 POS: 44-> NPC1(NPC) HP: 120 POS: 50-> Player1(Player) HP: 200 POS: 100
====================
NPC2 attacks Player2 for 30 damage!
====================
Current Game State: Ongoing...
-> Player2(Player) HP: 20 POS: -7-> NPC1(NPC) HP: 120 POS: 35-> NPC2(NPC) HP: 25 POS: 40-> Player1(Player) HP: 200 POS: 70
====================
Player2 attacks NPC1 for 25 damage!
====================
Current Game State: Ongoing...
-> NPC2(NPC) HP: 25 POS: 0-> NPC1(NPC) HP: 95 POS: 25-> Player1(Player) HP: 200 POS: 50-> Player2(Player) HP: 20 POS: 55
====================
NPC2 attacks Player1 for 30 damage!
====================
Current Game State: Ongoing...
-> Player2(Player) HP: 20 POS: -2-> NPC1(NPC) HP: 95 POS: 10-> Player1(Player) HP: 170 POS: 20-> NPC2(NPC) HP: 25 POS: 40
====================
Player2 attacks NPC1 for 100 damage!
====================
Current Game State: Ongoing...
-> NPC1(NPC) HP: 120 POS: 0-> Player1(Player) HP: 170 POS: 10-> NPC2(NPC) HP: 25 POS: 20-> Player2(Player) HP: 20 POS: 77
====================
NPC1 attacks Player1 for 30 damage!
====================
Current Game State: Ongoing...
-> Player1(Player) HP: 140 POS: 0-> NPC2(NPC) HP: 25 POS: 0-> Player2(Player) HP: 20 POS: 56-> NPC1(NPC) HP: 120 POS: 90
====================
Player1 attacks NPC2 for 40 damage!
====================
Current Game State: Ongoing...
-> NPC2(NPC) HP: 90 POS: 0-> Player2(Player) HP: 20 POS: 56-> NPC1(NPC) HP: 120 POS: 90-> Player1(Player) HP: 140 POS: 100
====================
NPC2 attacks Player2 for 60 damage!
====================
Current Game State: Ongoing...
-> NPC2(NPC) HP: 90 POS: -20-> NPC1(NPC) HP: 120 POS: 60-> Player1(Player) HP: 140 POS: 70
====================
NPC2 attacks Player1 for 60 damage!
====================
Current Game State: Ongoing...
-> NPC2(NPC) HP: 90 POS: 0-> NPC1(NPC) HP: 120 POS: 40-> Player1(Player) HP: 80 POS: 50
====================
NPC2 attacks Player1 for 60 damage!
====================
Current Game State: Ongoing...
-> NPC2(NPC) HP: 90 POS: -20-> NPC1(NPC) HP: 120 POS: 10-> Player1(Player) HP: 20 POS: 20
====================
NPC2 attacks Player1 for 60 damage!
====================
Current Game State: NPC Win!
====================
```

## NOTE
In order to receive full credit for this homework, you must complete:
- `src/Character.cpp`
- `src/Job.cpp`
- `src/Creature.cpp`
- `src/Player.cpp`
- `src/NPC.cpp`
- `src/GameEngine.cpp`

Make sure your last push is before the deadline. Your last push will be considered your final submission when uploading to Gradescope.
# Mini-Game-Engine
