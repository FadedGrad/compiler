#include "Lexer.h"
#include <cctype>
#include <sstream>

Lexer::Lexer(std::ifstream& in) : input(in), currentLine(1), isEof(false) {
    advance();
}

void Lexer::advance() {
    if (input.get(currentChar)) { 
    } else {
        isEof = true;
        currentChar = '\0';
    }
}

void Lexer::skipWhitespace() {
    while (!isEof && (currentChar == ' ' || currentChar == '\t' || currentChar == '\n')) {
        if (currentChar == '\n') {
            currentLine++;
        }
        advance();
    }
}

Token Lexer::processIdentifier() {
    std::string lexeme;
    
    enum State { START, IN_IDENTIFIER, ERROR };
    State state = START;
    
    while (!isEof) {
        switch (state) {
            case START:
                lexeme += currentChar;
                advance();
                state = IN_IDENTIFIER;
                break;
                
            case IN_IDENTIFIER:
                if (isalpha(currentChar)) {
                    lexeme += currentChar;
                    advance();
                } else if (isdigit(currentChar)) {
                    lexeme += currentChar;
                    advance();
                    state = ERROR;
                } else {
                    break;
                }
                break;
                
            case ERROR:
                if (!isspace(currentChar) && 
                    currentChar != '(' && currentChar != ')' && 
                    currentChar != '{' && currentChar != '}' && 
                    currentChar != ';' && currentChar != ',' && 
                    currentChar != '=' && currentChar != '+' && currentChar != '-') {
                    lexeme += currentChar;
                    advance();
                } else {
                    break;
                }
                break;
        }
        
        
        if (state == IN_IDENTIFIER && !isalpha(currentChar) && !isdigit(currentChar)) {
            break;
        }
        if (state == ERROR && 
            (isspace(currentChar) || 
             currentChar == '(' || currentChar == ')' || 
             currentChar == '{' || currentChar == '}' || 
             currentChar == ';' || currentChar == ',' || 
             currentChar == '=' || currentChar == '+' || currentChar == '-')) {
            break;
        }
    }
    
    
    if (state == ERROR) {
        return Token(TokenType::T_ERROR, lexeme, currentLine);
    }
    
    if (lexeme == "int") return Token(TokenType::T_INT, lexeme, currentLine);
    if (lexeme == "float") return Token(TokenType::T_FLOAT, lexeme, currentLine);
    if (lexeme == "return") return Token(TokenType::T_RETURN, lexeme, currentLine);
    if (lexeme == "itof") return Token(TokenType::T_ITOF, lexeme, currentLine);
    if (lexeme == "ftoi") return Token(TokenType::T_FTOI, lexeme, currentLine);
    
    return Token(TokenType::T_ID, lexeme, currentLine);
}

Token Lexer::processNumber() {
    std::string lexeme;
    
    enum State { START, INTEGER, DOT, FRACTION, ERROR };
    State state = START;
    
    while (!isEof) {
        switch (state) {
            case START:
                lexeme += currentChar;
                if (currentChar == '0') {
                    advance();
                    if (!isspace(currentChar) && 
                    currentChar != '(' && currentChar != ')' && 
                    currentChar != '{' && currentChar != '}' && 
                    currentChar != ';' && currentChar != ',' && 
                    currentChar != '=' && currentChar != '+' && currentChar != '-' && currentChar != '.') {
                        state = ERROR;
                        break;
                    }
                    else if (currentChar == '.') {
                        state = DOT;
                        lexeme += currentChar;
                        advance();
                        break;
                    }
                    else {
                        state = INTEGER;
                        break;
                    }
                }
                advance();
                state = INTEGER;
                break;
                
            case INTEGER:
                if (isdigit(currentChar)) {
                    lexeme += currentChar;
                    advance();
                } else if (currentChar == '.') {
                    lexeme += currentChar;
                    advance();
                    state = DOT;
                } else if (isalpha(currentChar)) {
                    lexeme += currentChar;
                    advance();
                    state = ERROR;
                } else {
                    break;
                }
                break;
                
            case DOT:
                if (isdigit(currentChar)) {
                    lexeme += currentChar;
                    advance();
                    state = FRACTION;
                } else {
                    state = ERROR;
                }
                break;
                
            case FRACTION:
                if (isdigit(currentChar)) {
                    lexeme += currentChar;
                    advance();
                } else if (currentChar == '.') {
                    lexeme += currentChar;
                    advance();
                    state = ERROR;
                } else if (isalpha(currentChar)) {
                    lexeme += currentChar;
                    advance();
                    state = ERROR;
                } else {
                    break;
                }
                break;
                
            case ERROR:
                if (!isspace(currentChar) && 
                    currentChar != '(' && currentChar != ')' && 
                    currentChar != '{' && currentChar != '}' && 
                    currentChar != ';' && currentChar != ',' && 
                    currentChar != '=' && currentChar != '+' && currentChar != '-') {
                    lexeme += currentChar;
                    advance();
                } else {
                    break;
                }
                break;
        }
        
        
        if ((state == INTEGER && !isdigit(currentChar) && currentChar != '.' && !isalpha(currentChar)) ||
            (state == FRACTION && !isdigit(currentChar) && currentChar != '.' && !isalpha(currentChar)) ||
            (state == ERROR && 
             (isspace(currentChar) || 
              currentChar == '(' || currentChar == ')' || 
              currentChar == '{' || currentChar == '}' || 
              currentChar == ';' || currentChar == ',' || 
              currentChar == '=' || currentChar == '+' || currentChar == '-'))) {
            break;
        }
    }
    

    if (state == ERROR || state == DOT) {
        return Token(TokenType::T_ERROR, lexeme, currentLine);
    } else if (state == FRACTION) {
        return Token(TokenType::T_FLOAT_CONST, lexeme, currentLine);
    } else {
        return Token(TokenType::T_INT_CONST, lexeme, currentLine);
    }
}

Token Lexer::getNextToken() {

    skipWhitespace();
    
    if (isEof) {
        return Token(TokenType::T_EOF, "", currentLine);
    }
    
    if (isalpha(currentChar)) {
        return processIdentifier();
    }
    else if (isdigit(currentChar)) {
        return processNumber();
    }
    else {

        std::string lexeme(1, currentChar);
        TokenType type = TokenType::T_ERROR;
        
        switch (currentChar) {
            case '(': type = TokenType::T_LPAREN; break;
            case ')': type = TokenType::T_RPAREN; break;
            case '{': type = TokenType::T_LBRACE; break;
            case '}': type = TokenType::T_RBRACE; break;
            case ';': type = TokenType::T_SEMICOLON; break;
            case ',': type = TokenType::T_COMMA; break;
            case '=': type = TokenType::T_ASSIGN; break;
            case '+': type = TokenType::T_PLUS; break;
            case '-': type = TokenType::T_MINUS; break;
            default: 
                
                type = TokenType::T_ERROR;
                advance();
                
                while (!isEof && !isspace(currentChar) && 
                       currentChar != '(' && currentChar != ')' && 
                       currentChar != '{' && currentChar != '}' && 
                       currentChar != ';' && currentChar != ',' && 
                       currentChar != '=' && currentChar != '+' && currentChar != '-') {
                    lexeme += currentChar;
                    advance();
                }
                break;
        }
        
        if (type != TokenType::T_ERROR) {
            advance();
        }
        
        return Token(type, lexeme, currentLine);
    }
}