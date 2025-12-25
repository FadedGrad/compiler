#include "HashTable.h"

unsigned long HashTable::hashFunction(const std::string& str) {
    std::hash<std::string> hasher;
    return hasher(str) % capacity;
}

HashTable::HashTable(int capacity) : capacity(capacity), size(0) {
    table = new HashNode*[capacity];
    for (int i = 0; i < capacity; ++i) {
        table[i] = nullptr;
    }
}

HashTable::~HashTable() {
    for (int i = 0; i < capacity; ++i) {
        HashNode* current = table[i];
        while (current != nullptr) {
            HashNode* toDelete = current;
            current = current->next;
            delete toDelete;
        }
    }
    delete[] table;
}

bool HashTable::insert(Token token) {
    if (token.type == TokenType::T_EOF || token.type == TokenType::T_ERROR) {
        return false;
    }

    unsigned long index = hashFunction(token.lexeme);
    HashNode* current = table[index];
    HashNode* prev = nullptr;

    while (current != nullptr) {
        if (current->token.lexeme == token.lexeme) {
            return false; 
        }
        prev = current;
        current = current->next;
    }

    HashNode* newNode = new HashNode(token);
    if (table[index] == nullptr) {
        table[index] = newNode;
    } else {
        prev->next = newNode;
    }
    size++;
    return true;
}

TokenType HashTable::get(const std::string& lexeme) {
    unsigned long index = hashFunction(lexeme);
    HashNode* current = table[index];

    
    while (current != nullptr) {
        if (current->token.lexeme == lexeme) {
            return current->token.type;
        }
        current = current->next;
    }

    return TokenType::T_ERROR; 
}

bool HashTable::contains(const std::string& lexeme) {
    return get(lexeme) != TokenType::T_ERROR;
}

void HashTable::print(std::ofstream& outFile) {
    for (int i = 0; i < capacity; ++i) {
        HashNode* current = table[i];
        while (current != nullptr) {
            outFile << tokenTypeToString(current->token.type) << " | "
                    << current->token.lexeme << " | "
                    << i << std::endl;
            current = current->next;
        }
    }
}