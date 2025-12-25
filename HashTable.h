#pragma once

#include "Token.h"
#include <string>
#include <fstream>

struct HashNode {
    Token token;
    HashNode* next;

    HashNode(Token t) : token(t), next(nullptr) {}
};

class HashTable {
private:
    HashNode** table; 
    int capacity;     
    int size;        

    unsigned long hashFunction(const std::string& str);

public:
    HashTable(int capacity = 100);
    ~HashTable();

    bool insert(Token token);

    TokenType get(const std::string& lexeme);

    bool contains(const std::string& lexeme);

    void print(std::ofstream& outFile);
};