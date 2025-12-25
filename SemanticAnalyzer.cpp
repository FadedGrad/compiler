#include "SemanticAnalyzer.h"
#include <iostream>
#include <algorithm>
#include <sstream>

SemanticAnalyzer::SemanticAnalyzer(ParseNode* rootNode) 
    : root(rootNode), functionReturnType(TokenType::T_ERROR), symbolTable(100) {}

void SemanticAnalyzer::addError(const std::string& message) {
    errors.push_back("Semantic Error: " + message);
}

TokenType SemanticAnalyzer::getTypeFromNode(ParseNode* node) {
    if (node->nodeName != "Type" || node->children.empty()) 
        return TokenType::T_ERROR;
    
    ParseNode* termNode = node->children[0];
    if (termNode->nodeName == "TERM") {
        if (termNode->tokenValue == "int") return TokenType::T_INT;
        if (termNode->tokenValue == "float") return TokenType::T_FLOAT;
    }
    return TokenType::T_ERROR;
}

void SemanticAnalyzer::checkTypeCompatibility(TokenType lhs, TokenType rhs, const std::string& context) {
    if (lhs == TokenType::T_ERROR || rhs == TokenType::T_ERROR) 
        return;
    
    if (lhs != rhs) {
        addError(context + ": Type mismatch. Expected " + tokenTypeToString(lhs) + 
                 " but found " + tokenTypeToString(rhs));
    }
}

void SemanticAnalyzer::analyzeFunction(ParseNode* node) {
    if (node->nodeName != "Function" || node->children.size() < 4) return;
    
    analyzeBegin(node->children[0]);
    analyzeDescriptions(node->children[1]);
    analyzeOperators(node->children[2]);
    analyzeEnd(node->children[3]);
}

void SemanticAnalyzer::analyzeBegin(ParseNode* node) {
    if (node->nodeName != "Begin" || node->children.size() < 3) return;
    
    functionReturnType = getTypeFromNode(node->children[0]);
    if (functionReturnType == TokenType::T_ERROR) {
        addError("Invalid function return type");
    }
}

void SemanticAnalyzer::analyzeDescriptions(ParseNode* node) {
    if (node->nodeName != "Descriptions") return;
    
    for (ParseNode* child : node->children) {
        if (child->nodeName == "Descr") {
            analyzeDescr(child);
        }
    }
}

void SemanticAnalyzer::analyzeDescr(ParseNode* node) {
    if (node->nodeName != "Descr" || node->children.size() < 2) return;
    
    TokenType varType = getTypeFromNode(node->children[0]);
    if (varType == TokenType::T_ERROR) {
        addError("Invalid variable type in declaration");
        return;
    }
    
    ParseNode* varListNode = node->children[1];
    if (varListNode->nodeName != "VarList") return;
    
    std::vector<std::string> varNames;
    for (size_t i = 0; i < varListNode->children.size(); i++) {
        ParseNode* child = varListNode->children[i];
        if (child->nodeName == "Id" && !child->children.empty()) {
            ParseNode* termNode = child->children[0];
            if (termNode->nodeName == "TERM") {
                varNames.push_back(termNode->tokenValue);
            }
        }
    }
    
    for (const std::string& varName : varNames) {
        if (symbolTable.contains(varName)) {
            addError("Redeclaration of variable '" + varName + "'");
        } else {
            Token t;
            t.lexeme = varName;
            t.type = varType;
            symbolTable.insert(t);
        }
    }
    
    for (const std::string& varName : varNames) {
        postfixTokens.push_back(varName);
    }
    postfixTokens.push_back(std::to_string(varNames.size()));
    
    if (varType == TokenType::T_INT) {
        postfixTokens.push_back("DECL");
    } else if (varType == TokenType::T_FLOAT) {
        postfixTokens.push_back("FDECL");
    } else {
        postfixTokens.push_back("DECL");
    }
}

void SemanticAnalyzer::analyzeOperators(ParseNode* node) {
    if (node->nodeName != "Operators") return;
    
    for (ParseNode* child : node->children) {
        if (child->nodeName == "Op") {
            analyzeOp(child);
        }
    }
}

void SemanticAnalyzer::analyzeOp(ParseNode* node) {
    if (node->nodeName != "Op" || node->children.size() < 3) return;
    
    ParseNode* idNode = node->children[0];
    if (idNode->nodeName != "Id" || idNode->children.empty()) return;
    
    ParseNode* termNode = idNode->children[0];
    if (termNode->nodeName != "TERM") return;
    
    std::string varName = termNode->tokenValue;
    
    TokenType lhsType = symbolTable.get(varName);
    
    if (lhsType == TokenType::T_ERROR) {
        addError("Undeclared variable '" + varName + "' in assignment");
    }

    ParseNode* exprNode = node->children[2]; 
    auto [rhsType, exprTokens] = analyzeExpr(exprNode);
    
    checkTypeCompatibility(lhsType, rhsType, "Assignment to '" + varName + "'");
    
    postfixTokens.insert(postfixTokens.end(), exprTokens.begin(), exprTokens.end());
    postfixTokens.push_back(varName);
    postfixTokens.push_back("ASSIGN");
}

std::pair<TokenType, std::vector<std::string>> SemanticAnalyzer::analyzeExpr(ParseNode* node) {
    if (node->nodeName != "Expr" || node->children.empty()) 
        return {TokenType::T_ERROR, {}};
    
    if (node->children.size() == 1) {
        return analyzeSimpleExpr(node->children[0]);
    }
    
    auto [currentType, currentTokens] = analyzeSimpleExpr(node->children[0]);
    std::vector<std::string> allTokens = currentTokens;
    
    for (size_t i = 1; i < node->children.size(); i += 2) {
        if (i + 1 >= node->children.size()) break;
        
        ParseNode* opNode = node->children[i];
        ParseNode* nextNode = node->children[i + 1];
        
        if (opNode->nodeName != "TERM") continue;
        std::string op = opNode->tokenValue;
        
        auto [nextType, nextTokens] = analyzeSimpleExpr(nextNode);
        
        if (currentType != TokenType::T_ERROR && nextType != TokenType::T_ERROR) {
            if (currentType != nextType) {
                addError("Binary operation '" + op + "' requires operands of same type");
                currentType = TokenType::T_ERROR;
            }
        } else {
            currentType = TokenType::T_ERROR;
        }
        
        allTokens.insert(allTokens.end(), nextTokens.begin(), nextTokens.end());
        allTokens.push_back(op);
    }
    
    return {currentType, allTokens};
}

std::pair<TokenType, std::vector<std::string>> SemanticAnalyzer::analyzeSimpleExpr(ParseNode* node) {
    if (node->nodeName != "SimpleExpr" || node->children.empty()) 
        return {TokenType::T_ERROR, {}};
    
    ParseNode* firstChild = node->children[0];
    
    if (firstChild->nodeName == "Id") {
        if (firstChild->children.empty()) 
            return {TokenType::T_ERROR, {}};
        
        ParseNode* termNode = firstChild->children[0];
        if (termNode->nodeName != "TERM") 
            return {TokenType::T_ERROR, {}};
        
        std::string varName = termNode->tokenValue;
        std::vector<std::string> tokens = {varName};
        
        TokenType varType = symbolTable.get(varName);
        if (varType == TokenType::T_ERROR) {
            addError("Undeclared variable '" + varName + "' in expression");
            return {TokenType::T_ERROR, tokens};
        }
        
        return {varType, tokens};
    }
    
    if (firstChild->nodeName == "Const") {
        if (firstChild->children.empty()) 
            return {TokenType::T_ERROR, {}};
        
        ParseNode* termNode = firstChild->children[0];
        if (termNode->nodeName != "TERM") 
            return {TokenType::T_ERROR, {}};
        
        std::string value = termNode->tokenValue;
        std::vector<std::string> tokens = {value};
        
        if (value.find('.') != std::string::npos) {
            return {TokenType::T_FLOAT, tokens};
        } else {
            return {TokenType::T_INT, tokens};
        }
    }

    if (firstChild->nodeName == "TERM" && firstChild->tokenValue == "(") {
        if (node->children.size() < 3) 
            return {TokenType::T_ERROR, {}};
        
        return analyzeExpr(node->children[1]);
    }

    if (firstChild->nodeName == "TERM") {
        std::string funcName = firstChild->tokenValue;
        if (funcName == "itof" || funcName == "ftoi") {
            if (node->children.size() < 4) 
                return {TokenType::T_ERROR, {}};
            
            auto [argType, argTokens] = analyzeExpr(node->children[2]); 
            std::vector<std::string> tokens = argTokens;
            
            if (funcName == "itof") {
                tokens.push_back("ITOF");
                if (argType != TokenType::T_INT && argType != TokenType::T_ERROR) {
                    addError("itof requires integer argument");
                }
                return {TokenType::T_FLOAT, tokens};
            } else { 
                tokens.push_back("FTOI");
                if (argType != TokenType::T_FLOAT && argType != TokenType::T_ERROR) {
                    addError("ftoi requires float argument");
                }
                return {TokenType::T_INT, tokens};
            }
        }
    }
    
    return {TokenType::T_ERROR, {}};
}

void SemanticAnalyzer::analyzeEnd(ParseNode* node) {
    if (node->nodeName != "End" || node->children.size() < 2) return;
    
    ParseNode* idNode = node->children[1]; 
    if (idNode->nodeName != "Id" || idNode->children.empty()) return;
    
    ParseNode* termNode = idNode->children[0];
    if (termNode->nodeName != "TERM") return;
    
    std::string varName = termNode->tokenValue;
    
    TokenType returnType = symbolTable.get(varName);
    
    if (returnType == TokenType::T_ERROR) {
        addError("Undeclared variable '" + varName + "' in return statement");
    }
    
    checkTypeCompatibility(functionReturnType, returnType, "Return statement");
    
    postfixTokens.push_back(varName);
    postfixTokens.push_back("RETURN");
}

void SemanticAnalyzer::analyze() {
    if (root && root->nodeName == "Function") {
        analyzeFunction(root);
    } else {
        addError("Invalid parse tree root");
    }
}

void SemanticAnalyzer::outputToFile(const std::string& filename) {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cerr << "Failed to open output file: " << filename << std::endl;
        return;
    }
    
    for (const std::string& error : errors) {
        outFile << error << std::endl;
    }
    
    if (!postfixTokens.empty()) {
        if (!errors.empty()) outFile << "---" << std::endl;
        for (size_t i = 0; i < postfixTokens.size(); ++i) {
            if (i > 0) outFile << " ";
            outFile << postfixTokens[i];
        }
        outFile << std::endl;
    }
    
    outFile.close();
}