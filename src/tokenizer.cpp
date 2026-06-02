// [TDD-REFACTOR] Tokenizer — 가독성 개선, 로직 동일
#include "tokenizer.h"
#include <stdexcept>
#include <cctype>

Tokenizer::Tokenizer(const std::string& src) : source(src) {
    keywords = {
        {"var", TokenType::VAR}, {"if", TokenType::IF}, {"else", TokenType::ELSE},
        {"for", TokenType::FOR}, {"true", TokenType::TRUE_TOK}, {"false", TokenType::FALSE_TOK},
        {"print", TokenType::PRINT}
    };
}

bool Tokenizer::isAtEnd() const { return current >= (int)source.length(); }
char Tokenizer::advance() { return source[current++]; }
char Tokenizer::peek() const { return isAtEnd() ? '\0' : source[current]; }

void Tokenizer::addToken(TokenType type) {
    tokens.push_back(Token(type, source.substr(start, current - start)));
}

void Tokenizer::addToken(TokenType type, double number) {
    tokens.push_back(Token(type, source.substr(start, current - start), number));
}

void Tokenizer::scanString() {
    while (peek() != '"' && !isAtEnd()) advance();
    if (isAtEnd()) throw std::runtime_error("Syntax Error: 종료되지 않은 문자열.");
    advance();
    std::string value = source.substr(start + 1, current - start - 2);
    tokens.push_back(Token(TokenType::STRING, value));
}

void Tokenizer::scanNumber() {
    while (std::isdigit((unsigned char)peek())) advance();
    bool hasFraction = peek() == '.' && current + 1 < (int)source.length()
                       && std::isdigit((unsigned char)source[current + 1]);
    if (hasFraction) { advance(); while (std::isdigit((unsigned char)peek())) advance(); }
    addToken(TokenType::NUMBER, std::stod(source.substr(start, current - start)));
}

void Tokenizer::scanIdentifier() {
    while (std::isalnum((unsigned char)peek())) advance();
    std::string text = source.substr(start, current - start);
    auto it = keywords.find(text);
    if (it != keywords.end()) addToken(it->second);
    else addToken(TokenType::IDENTIFIER);
}

std::vector<Token> Tokenizer::scanTokens() {
    while (!isAtEnd()) {
        start = current;
        char c = advance();
        switch (c) {
        case '(': addToken(TokenType::LEFT_PAREN);  break;
        case ')': addToken(TokenType::RIGHT_PAREN); break;
        case '{': addToken(TokenType::LEFT_BRACE);  break;
        case '}': addToken(TokenType::RIGHT_BRACE); break;
        case ';': addToken(TokenType::SEMICOLON);   break;
        case '+': addToken(TokenType::PLUS);        break;
        case '-': addToken(TokenType::MINUS);       break;
        case '*': addToken(TokenType::STAR);        break;
        case '/': addToken(TokenType::SLASH);       break;
        case '=': addToken(TokenType::EQUAL);       break;
        case '>': addToken(TokenType::GREATER);     break;
        case '<': addToken(TokenType::LESS);        break;
        case '!': addToken(TokenType::BANG);        break;
        case ' ': case '\r': case '\t': case '\n': break;
        case '"': scanString(); break;
        default:
            if (std::isdigit((unsigned char)c)) scanNumber();
            else if (std::isalpha((unsigned char)c)) scanIdentifier();
            else throw std::runtime_error("Syntax Error: 알 수 없는 문자입니다.");
        }
    }
    tokens.push_back(Token(TokenType::EOF_TOK, ""));
    return tokens;
}
