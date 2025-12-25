#pragma once

#include "Parser.h"
#include "HashTable.h" 
#include <vector>
#include <string>
#include <fstream>

class SemanticAnalyzer {
private:
    ParseNode* root;
    HashTable symbolTable; 
    TokenType functionReturnType;
    std::vector<std::string> errors;
    std::vector<std::string> postfixTokens;

    void analyzeFunction(ParseNode* node);
    void analyzeBegin(ParseNode* node);
    void analyzeDescriptions(ParseNode* node);
    void analyzeOperators(ParseNode* node);
    void analyzeEnd(ParseNode* node);
    void analyzeDescr(ParseNode* node);
    void analyzeOp(ParseNode* node);
    std::pair<TokenType, std::vector<std::string>> analyzeExpr(ParseNode* node);
    std::pair<TokenType, std::vector<std::string>> analyzeSimpleExpr(ParseNode* node);
    TokenType getTypeFromNode(ParseNode* node);
    void addError(const std::string& message);
    void checkTypeCompatibility(TokenType lhs, TokenType rhs, const std::string& context);

public:
    SemanticAnalyzer(ParseNode* rootNode);
    void analyze();
    void outputToFile(const std::string& filename);
};