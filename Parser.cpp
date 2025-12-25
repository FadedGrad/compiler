#include "Parser.h"
#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <sstream>

Parser::Parser(Lexer& lexerRef) : lexer(lexerRef) {
    advance(); 
}

void Parser::advance() {
    currentToken = lexer.getNextToken();
    if (currentToken.type == TokenType::T_ERROR) {
        error("Lexical error: Invalid token '" + currentToken.lexeme + "'");
    }
}

void Parser::eat(TokenType type) {
    if (currentToken.type == type) {
        advance();
    } else {
        std::string expected = tokenTypeToString(type);
        std::string found = tokenTypeToString(currentToken.type);
        std::string foundLexeme = currentToken.lexeme.empty() ? "" : " ('" + currentToken.lexeme + "')";
        error("Expected " + expected + ", but found " + found + foundLexeme);
    }
}

void Parser::error(std::string message) {
    throw std::runtime_error("Syntax Error at line " + std::to_string(currentToken.line) + ": " + message);
}


ParseNode* Parser::parse() {
    ParseNode* node = parseFunction();
    
    if (currentToken.type != TokenType::T_EOF) {
        error("Unexpected token after function end: " + tokenTypeToString(currentToken.type) + 
              " ('" + currentToken.lexeme + "')");
    }
    
    return node;
}

ParseNode* Parser::parseFunction() {
    ParseNode* node = new ParseNode("Function");
    node->addChild(parseBegin());
    node->addChild(parseDescriptions());
    node->addChild(parseOperators());
    node->addChild(parseEnd());
    return node;
}


ParseNode* Parser::parseBegin() {
    ParseNode* node = new ParseNode("Begin");
    node->addChild(parseType());
    node->addChild(parseFunctionName());
    
    eat(TokenType::T_LPAREN);
    node->addChild(new ParseNode("TERM", "("));
    
    eat(TokenType::T_RPAREN);
    node->addChild(new ParseNode("TERM", ")"));
    
    eat(TokenType::T_LBRACE);
    node->addChild(new ParseNode("TERM", "{"));
    
    return node;
}


ParseNode* Parser::parseEnd() {
    ParseNode* node = new ParseNode("End");
    
    eat(TokenType::T_RETURN);
    node->addChild(new ParseNode("TERM", "return"));

    node->addChild(parseId());

    eat(TokenType::T_SEMICOLON);
    node->addChild(new ParseNode("TERM", ";"));

    eat(TokenType::T_RBRACE);
    node->addChild(new ParseNode("TERM", "}"));
    
    return node;
}

ParseNode* Parser::parseFunctionName() {
    ParseNode* node = new ParseNode("FunctionName");
    node->addChild(parseId());
    return node;
}


ParseNode* Parser::parseDescriptions() {
    ParseNode* node = new ParseNode("Descriptions");
    
    while (currentToken.type == TokenType::T_INT || currentToken.type == TokenType::T_FLOAT) {
        node->addChild(parseDescr());
    }
    
    return node;
}


ParseNode* Parser::parseOperators() {
    ParseNode* node = new ParseNode("Operators");
    
    while (currentToken.type == TokenType::T_ID && currentToken.lexeme != "return") {  
        node->addChild(parseOp());
    }
    
    return node;
}


ParseNode* Parser::parseDescr() {
    ParseNode* node = new ParseNode("Descr");
    node->addChild(parseType());
    node->addChild(parseVarList());
    
    if (currentToken.type != TokenType::T_SEMICOLON) {
        if (currentToken.type == TokenType::T_ID) {
            error("Missing semicolon after variable declaration");
        } else {
            eat(TokenType::T_SEMICOLON);
        }
    } else {
        eat(TokenType::T_SEMICOLON);
        node->addChild(new ParseNode("TERM", ";"));
    }
    
    return node;
}


ParseNode* Parser::parseVarList() {
    ParseNode* node = new ParseNode("VarList");
    node->addChild(parseId());
    
    if (currentToken.type == TokenType::T_ID) {
        error("Missing comma between variables in declaration");
    }
    
    while (currentToken.type == TokenType::T_COMMA) {
        eat(TokenType::T_COMMA);
        node->addChild(new ParseNode("TERM", ","));
        
        node->addChild(parseId());
        
        if (currentToken.type == TokenType::T_ID) {
            error("Missing comma between variables in declaration");
        }
    }
    
    return node;
}

ParseNode* Parser::parseType() {
    ParseNode* node = new ParseNode("Type");
    if (currentToken.type == TokenType::T_INT) {
        node->addChild(new ParseNode("TERM", "int"));
        eat(TokenType::T_INT);
    } else if (currentToken.type == TokenType::T_FLOAT) {
        node->addChild(new ParseNode("TERM", "float"));
        eat(TokenType::T_FLOAT);
    } else {
        error("Expected type (int or float)");
    }
    return node;
}


ParseNode* Parser::parseOp() {
    ParseNode* node = new ParseNode("Op");
    node->addChild(parseId());
    
    eat(TokenType::T_ASSIGN);
    node->addChild(new ParseNode("TERM", "="));
    
    node->addChild(parseExpr());
    
    if (currentToken.type != TokenType::T_SEMICOLON) {
        if (currentToken.type == TokenType::T_ID) {
            error("Missing semicolon after expression");
        } else if (currentToken.type == TokenType::T_RETURN) {
            error("Missing semicolon after expression before return statement");
        } else if (currentToken.type == TokenType::T_RBRACE) {
            error("Missing semicolon after expression before closing brace");
        } else {
            eat(TokenType::T_SEMICOLON); 
        }
    } else {
        eat(TokenType::T_SEMICOLON);
        node->addChild(new ParseNode("TERM", ";"));
    }
    
    return node;
}

ParseNode* Parser::parseSimpleExpr() {
    ParseNode* node = new ParseNode("SimpleExpr");
    
    if (currentToken.type == TokenType::T_ID) {
        node->addChild(parseId());
    } else if (currentToken.type == TokenType::T_INT_CONST || currentToken.type == TokenType::T_FLOAT_CONST) {
        node->addChild(parseConst());
    } else if (currentToken.type == TokenType::T_LPAREN) {
        eat(TokenType::T_LPAREN);
        node->addChild(new ParseNode("TERM", "("));
        
        node->addChild(parseExpr());
        
        eat(TokenType::T_RPAREN);
        node->addChild(new ParseNode("TERM", ")"));
    } else if (currentToken.type == TokenType::T_ITOF) {
        eat(TokenType::T_ITOF);
        node->addChild(new ParseNode("TERM", "itof"));
        
        eat(TokenType::T_LPAREN);
        node->addChild(new ParseNode("TERM", "("));
        
        node->addChild(parseExpr());
        
        eat(TokenType::T_RPAREN);
        node->addChild(new ParseNode("TERM", ")"));
    } else if (currentToken.type == TokenType::T_FTOI) {
        eat(TokenType::T_FTOI);
        node->addChild(new ParseNode("TERM", "ftoi"));
        
        eat(TokenType::T_LPAREN);
        node->addChild(new ParseNode("TERM", "("));
        
        node->addChild(parseExpr());
        
        eat(TokenType::T_RPAREN);
        node->addChild(new ParseNode("TERM", ")"));
    } else {
        error("Expected identifier, constant, parentheses, itof, or ftoi in SimpleExpr");
    }
    
    return node;
}


ParseNode* Parser::parseExpr() {
    ParseNode* node = new ParseNode("Expr");
    node->addChild(parseSimpleExpr());
    
    while (currentToken.type == TokenType::T_PLUS || currentToken.type == TokenType::T_MINUS) {
        std::string op = (currentToken.type == TokenType::T_PLUS) ? "+" : "-";
        node->addChild(new ParseNode("TERM", op));
        eat(currentToken.type);
        
        node->addChild(parseSimpleExpr());
    }
    
    return node;
}

ParseNode* Parser::parseId() {
    ParseNode* node = new ParseNode("Id");
    if (currentToken.type == TokenType::T_ID) {
        node->addChild(new ParseNode("TERM", currentToken.lexeme));
        eat(TokenType::T_ID);
    } else {
        error("Expected Identifier");
    }
    return node;
}

ParseNode* Parser::parseConst() {
    ParseNode* node = new ParseNode("Const");
    if (currentToken.type == TokenType::T_INT_CONST) {
        node->addChild(new ParseNode("TERM", currentToken.lexeme));
        eat(TokenType::T_INT_CONST);
    } else if (currentToken.type == TokenType::T_FLOAT_CONST) {
        node->addChild(new ParseNode("TERM", currentToken.lexeme));
        eat(TokenType::T_FLOAT_CONST);
    } else {
        error("Expected Constant");
    }
    return node;
}



void Parser::printVerticalTree(std::ofstream& outFile, ParseNode* root) {
    if (!root) return;
    TreeBlock result = buildTreeBlock(root);
    for (const auto& line : result.lines) {
        outFile << line << std::endl;
    }
}

TreeBlock Parser::buildTreeBlock(ParseNode* node) {
    
    std::string nodeText;
    if (node->nodeName == "TERM") {
        nodeText = "[" + node->tokenValue + "]"; 
    } else {
        nodeText = "<" + node->nodeName + ">"; 
        if (!node->tokenValue.empty()) {
            nodeText += " " + node->tokenValue;
        }
    }

    
    if (node->children.empty()) {
        return { {nodeText}, (int)nodeText.length(), (int)nodeText.length() / 2 };
    }

    
    std::vector<TreeBlock> childBlocks;
    int totalChildrenWidth = 0;
    for (auto child : node->children) {
        TreeBlock b = buildTreeBlock(child);
        childBlocks.push_back(b);
        totalChildrenWidth += b.width;
    }
    
    int spacing = 2;
    totalChildrenWidth += spacing * (childBlocks.size() - 1);

    
    std::vector<std::string> combinedChildLines;
    int maxChildHeight = 0;
    for (const auto& b : childBlocks) {
        if ((int)b.lines.size() > maxChildHeight) maxChildHeight = b.lines.size();
    }

    for (int i = 0; i < maxChildHeight; ++i) {
        std::string line = "";
        for (size_t j = 0; j < childBlocks.size(); ++j) {
            const auto& block = childBlocks[j];
            std::string part = "";
            if (i < (int)block.lines.size()) {
                part = block.lines[i];
            }
            
            part += std::string(block.width - part.length(), ' ');
            line += part;
            
            if (j < childBlocks.size() - 1) {
                line += std::string(spacing, ' ');
            }
        }
        combinedChildLines.push_back(line);
    }

    
    std::vector<int> childCenters;
    int currentOffset = 0;
    for (size_t i = 0; i < childBlocks.size(); ++i) {
        childCenters.push_back(currentOffset + childBlocks[i].rootCenter);
        currentOffset += childBlocks[i].width + spacing;
    }

    int firstCenter = childCenters.front();
    int lastCenter = childCenters.back();
    int childrenCenterPoint = (firstCenter + lastCenter) / 2;

    int parentWidth = nodeText.length();
    int parentCenter = parentWidth / 2;

    int shiftParent = 0;
    int shiftChildren = 0;

    if (childrenCenterPoint > parentCenter) {
        shiftParent = childrenCenterPoint - parentCenter;
    } else {
        shiftChildren = parentCenter - childrenCenterPoint;
        for (auto& c : childCenters) c += shiftChildren;
        childrenCenterPoint += shiftChildren; 
    }

    int totalWidth = std::max(parentWidth + shiftParent, totalChildrenWidth + shiftChildren);

    TreeBlock result;
    result.width = totalWidth;
    result.rootCenter = parentCenter + shiftParent; 

    std::string line1 = std::string(shiftParent, ' ') + nodeText;
    line1 += std::string(totalWidth - line1.length(), ' ');
    result.lines.push_back(line1);

    std::string line2 = std::string(totalWidth, ' ');
    line2[result.rootCenter] = '|';
    result.lines.push_back(line2);

    std::string line3 = std::string(totalWidth, ' ');
    if (childBlocks.size() == 1) {
        line3[result.rootCenter] = '|';
    } else {
        
        for (int k = childCenters.front() + 1; k < childCenters.back(); ++k) {
            line3[k] = '-';
        }
        line3[result.rootCenter] = '^'; 
        
        
        for (int c : childCenters) {
             
             if (line3[c] == ' ') line3[c] = '+'; 
             else if (line3[c] == '-') line3[c] = '+';
        }
        
        line3[childCenters.front()] = '/';
        line3[childCenters.back()] = '\\';
    }
    result.lines.push_back(line3);

    
    std::string line4 = std::string(totalWidth, ' ');
    for (int c : childCenters) {
        line4[c] = '|';
    }
    result.lines.push_back(line4);

    
    for (const auto& l : combinedChildLines) {
        std::string shifted = std::string(shiftChildren, ' ') + l;
        shifted += std::string(totalWidth - shifted.length(), ' ');
        result.lines.push_back(shifted);
    }

    return result;
}
