#ifndef GAMEENGINE_HPP
#define GAMEENGINE_HPP
#include <iostream>
#include <queue>
#include "Character.hpp"

class Node{
    public:
    Character* character;
    int pos;
    Node* prev;
    Node* next;
    Node() : character(nullptr), pos(100), prev(nullptr), next(nullptr) {}
    Node(Character* character, int pos = 100, Node* prev = nullptr, Node* next = nullptr) : character(character), pos(pos), prev(prev), next(next) {}
    ~Node() = default;
};

enum GameState {
    ONGOING,
    PLAYER_WIN,
    NPC_WIN
};

class GameEngine{
    private:
    Node* head;
    Node* tail;
    size_t size;

    public:
    GameEngine();
    ~GameEngine();
    void inqueue(Character* character, int pos = 100);
    Node* findTarget(Team team);
    void deleteNode(Node* node);
    Node* popFront();
    void combat(Node* attackerNode, Node* targetNode);
    GameState display() const;
    void update();
    void run();
};

#endif