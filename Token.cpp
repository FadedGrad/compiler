#include "Token.h"

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::T_INT:         return "KEYWORD_INT";
        case TokenType::T_FLOAT:       return "KEYWORD_FLOAT";
        case TokenType::T_RETURN:      return "KEYWORD_RETURN";
        case TokenType::T_ITOF:        return "KEYWORD_ITOF";
        case TokenType::T_FTOI:        return "KEYWORD_FTOI";
        case TokenType::T_ID:          return "IDENTIFIER";
        case TokenType::T_INT_CONST:   return "CONST_INT";
        case TokenType::T_FLOAT_CONST: return "CONST_FLOAT";
        case TokenType::T_LPAREN:      return "L_PAREN";
        case TokenType::T_RPAREN:      return "R_PAREN";
        case TokenType::T_LBRACE:      return "L_BRACE";
        case TokenType::T_RBRACE:      return "R_BRACE";
        case TokenType::T_SEMICOLON:   return "SEMICOLON";
        case TokenType::T_COMMA:       return "COMMA";
        case TokenType::T_ASSIGN:      return "ASSIGN";
        case TokenType::T_PLUS:        return "PLUS";
        case TokenType::T_MINUS:       return "MINUS";
        case TokenType::T_EOF:         return "EOF";
        case TokenType::T_ERROR:       return "ERROR";
        default:                       return "UNKNOWN";
    }
}