#include "GameEngine.hpp"
#include "Player.hpp"
#include "NPC.hpp"


GameEngine::GameEngine() : head(nullptr), tail(nullptr), size(0) {}

GameEngine::~GameEngine() {
    Node* current = this->head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current->character;
        delete current;
        current = nextNode;
    }
    this->head = nullptr;
    this->tail = nullptr;
    this->size = 0;
}

void GameEngine::inqueue(Character* character, int pos) {
    Node* newNode = new Node(character, pos);
    if (this->head == nullptr) {
        this->head = this->tail = newNode;
        this->size++;
        return;
    }

    Node* current = this->head;
    while (current != nullptr && current->pos <= pos) {
        current = current->next;
    }

    if (current == nullptr) {
        newNode->prev = this->tail;
        this->tail->next = newNode;
        this->tail = newNode;
    } else if (current == this->head) {
        newNode->next = this->head;
        this->head->prev = newNode;
        this->head = newNode;
    } else {
        newNode->next = current;
        newNode->prev = current->prev;
        current->prev->next = newNode;
        current->prev = newNode;
    }
    this->size++;
}

Node* GameEngine::findTarget(Team team) {
    Node* current = this->head;
    while (current != nullptr) {
        if (current->character != nullptr && current->character->getTeam() != team) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void GameEngine::deleteNode(Node* node) {
    if (node == nullptr) {
        return;
    }

    if (node->prev != nullptr) {
        node->prev->next = node->next;
    } else {
        this->head = node->next;
    }

    if (node->next != nullptr) {
        node->next->prev = node->prev;
    } else {
        this->tail = node->prev;
    }

    delete node->character;
    node->character = nullptr;
    delete node;
    this->size--;
}

Node* GameEngine::popFront() {
    if (this->head == nullptr) {
        return nullptr;
    }

    Node* front = this->head;
    this->head = front->next;

    if (this->head != nullptr) {
        this->head->prev = nullptr;
    } else {
        this->tail = nullptr;
    }

    front->next = nullptr;
    front->prev = nullptr;
    this->size--;
    return front;
}

// The following functions are already implemented for you. Please do not modify.
GameState GameEngine::display() const {
    // Display the current game state, including the status of all characters and the overall game state (ongoing, player win, or NPC win)
    size_t playerCount = 0;     // Count the number of alive players and NPCs to determine the game state
    size_t npcCount = 0;
    Node* temp = this->head;
    std::string actionList;
    while (temp != nullptr) {
        if (temp->character->isAlive()) {
            if (temp->character->getTeam() == Team::PLAYERS) {
                playerCount++;
            } else {
                npcCount++;
            }
            actionList += "-> " + temp->character->getName() + "(" + (temp->character->getTeam() == Team::PLAYERS ? "Player" : "NPC") + ")";
            actionList += " HP: " + std::to_string(temp->character->getHealth());
            actionList += " POS: " + std::to_string(temp->pos);
        }
        temp = temp->next;
    }
    std::string gameStateStr;
    GameState state;
    if (playerCount == 0) {
        gameStateStr = "NPC Win!";
        state = GameState::NPC_WIN;

    } else if (npcCount == 0) {
        gameStateStr = "Player Win!";
        state = GameState::PLAYER_WIN;
    } else {
        gameStateStr = "Ongoing...";
        state = GameState::ONGOING;
    }
    std::string displayString(20, '=');
    displayString += "\nCurrent Game State: " + gameStateStr + "\n";
    if (gameStateStr == "Ongoing...") {
        displayString += actionList + "\n";
    }
    displayString += std::string(20, '=');
    std::cout << displayString << std::endl;
    return state;
}

void GameEngine::update() {
    // Move characters based on their speed and update the queue
    // NOTE: This implementation is not the most efficient way to update positions in either time complexity or memory efficiency,
    // but it is used to test the implementation of the inqueue and popFront functions.
    while(this->head != nullptr && this->head->pos >0){
        // A temporary queue to store the updated nodes before re-inserting them into the main queue
        std::queue<Node*> tempQueue;
        while(this->size > 0){
            // Pop the front node, update its position, and push it to the temporary queue
            Node* temp = popFront();
            if (!temp->character->isAlive()) {
                // If the character is not alive, we can skip updating its position and directly delete the node
                delete temp->character;
                delete temp;
                continue;
            }
            temp->pos -= temp->character->calculateSpeed();
            tempQueue.push(temp);
        }
        // Clear the main queue and re-insert the updated nodes from the temporary queue
        this->head = this->tail = nullptr;
        this->size = 0;
        while(!tempQueue.empty()){
            // Pop the node from the temporary queue and re-insert it into the main queue while keeping nodes in correct order based on their updated positions
            Node* temp = tempQueue.front();
            tempQueue.pop();
            inqueue(temp->character, temp->pos);
            // After re-inserting the node into the main queue, we can safely delete the temporary node as it is no longer needed
            temp->character = nullptr;
            delete temp;
        }
    }
}

void GameEngine::combat(Node* attackerNode, Node* targetNode) {
    // Check if either node is null before proceeding with combat
    if (attackerNode == nullptr || targetNode == nullptr) {
        return;
    }
    // Get the characters from the nodes and perform combat logic
    Character* attacker = attackerNode->character;
    Character* target = targetNode->character;
    // Ensure both characters are alive before performing combat
    if (attacker->isAlive() && target->isAlive()) {
        // Calculate damage based on the attacker's attributes and apply it to the target
        unsigned int damage = attacker->calculateDamage();
        target->takeDamage(damage);
        // Print combat details to the console
        std::cout << attacker->getName() << " attacks " << target->getName() << " for " << damage << " damage!" << std::endl;
        if(!targetNode->character->isAlive()){
            // If the target is defeated, remove it from the game engine's queue
            deleteNode(targetNode);
        }
        // Increment the attacker's turn counter after combat is completed
        attacker->setTurnsCounter(attacker->getTurnsCounter() + 1);
    }
}

void GameEngine::run() {
    while (true) {
        // Update the queue based on the characters' speeds and positions
        update();
        // then display the current game state and check for win conditions
        GameState state = display();
        if (state != GameState::ONGOING) {
            break;
        }
        // Pop the front node from the queue to get the current character's turn, and if the character is alive, find a target and perform combat
        Node* currentNode = popFront();
        if (currentNode == nullptr) {
            continue;
        }
        Character* currentCharacter = currentNode->character;
        if (!currentCharacter->isAlive()) {
            delete currentNode->character;
            delete currentNode;
            continue;
        }
        // Find a target for the current character based on their team and perform combat if a valid target is found
        Node* targetNode = findTarget(currentCharacter->getTeam());
        if (targetNode != nullptr) {
            combat(currentNode, targetNode);
        }
        // After combat, re-insert the current character back into the queue with an updated position based on their speed for the next turn
        inqueue(currentCharacter, currentNode->pos + 100);
        // Clean up the current node as it has been re-inserted into the queue and is no longer needed
        currentNode->character = nullptr;
        delete currentNode;
    }
}