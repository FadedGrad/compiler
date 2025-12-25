#pragma once
#include <fstream>
#include <string>
#include "Token.h"

class Lexer {
private:
    std::ifstream& input;
    int currentLine;
    char currentChar;
    bool isEof;
    
    void advance();
    void skipWhitespace();
    
    Token processIdentifier();
    Token processNumber();
    Token processPossibleKeyword();

public:
    Lexer(std::ifstream& in);
    Token getNextToken();
};