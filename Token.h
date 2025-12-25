#pragma once

#include <string>

enum class TokenType {
    
    T_INT,        
    T_FLOAT,     
    T_RETURN,     
    T_ITOF,      
    T_FTOI,       

    T_ID,         
    T_INT_CONST, 
    T_FLOAT_CONST,

    T_LPAREN,     
    T_RPAREN,     
    T_LBRACE,     
    T_RBRACE,     
    T_SEMICOLON,  
    T_COMMA,      
    T_ASSIGN,     
    T_PLUS,       
    T_MINUS,      

    T_EOF,        
    T_ERROR     
};

std::string tokenTypeToString(TokenType type);


struct Token {
    TokenType type;
    std::string lexeme;
    int line; 

    Token(TokenType t = TokenType::T_ERROR, std::string l = "", int ln = 1)
        : type(t), lexeme(l), line(ln) {}
};