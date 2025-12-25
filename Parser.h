#pragma once

#include "Lexer.h"
#include "Token.h"
#include <vector>
#include <string>
#include <fstream>
#include <stdexcept>

struct ParseNode {
    std::string nodeName;       
    std::string tokenValue;     
    std::vector<ParseNode*> children;

    ParseNode(std::string name, std::string val = "") 
        : nodeName(name), tokenValue(val) {}

    ~ParseNode() {
        for (auto child : children) {
            delete child;
        }
    }
    
    void addChild(ParseNode* child) {
        if (child) children.push_back(child);
    }
};


struct TreeBlock {
    std::vector<std::string> lines;
    int width;                     
    int rootCenter;                 
};

class Parser {
private:
    Lexer& lexer;
    Token currentToken;

    
    void advance();
    void eat(TokenType type);
    void error(std::string message);
    
    
    ParseNode* parseFunction();
    ParseNode* parseBegin();
    ParseNode* parseEnd();
    ParseNode* parseFunctionName();
    ParseNode* parseDescriptions();
    ParseNode* parseOperators();
    ParseNode* parseDescr();
    ParseNode* parseVarList();
    ParseNode* parseType();
    ParseNode* parseOp();
    ParseNode* parseSimpleExpr();
    ParseNode* parseExpr();
    ParseNode* parseId();
    ParseNode* parseConst();


    TreeBlock buildTreeBlock(ParseNode* node);

public:
    Parser(Lexer& lexer);
    ParseNode* parse(); 
    ~Parser() = default;
    
    
    void printVerticalTree(std::ofstream& outFile, ParseNode* root);
};