// [TDD-RED] 스텁: 인터페이스만 존재, 구현 없음 → 테스트 실패 예정
#include "tokenizer.h"

Tokenizer::Tokenizer(const std::string& src) : source(src) {
    keywords = {
        {"var", TokenType::VAR}, {"if", TokenType::IF}, {"else", TokenType::ELSE},
        {"for", TokenType::FOR}, {"true", TokenType::TRUE_TOK}, {"false", TokenType::FALSE_TOK},
        {"print", TokenType::PRINT}
    };
}

bool Tokenizer::isAtEnd() const { return false; }
char Tokenizer::advance() { return '\0'; }
char Tokenizer::peek() const { return '\0'; }
void Tokenizer::addToken(TokenType) {}
void Tokenizer::addToken(TokenType, double) {}
void Tokenizer::scanString() {}
void Tokenizer::scanNumber() {}
void Tokenizer::scanIdentifier() {}

std::vector<Token> Tokenizer::scanTokens() {
    tokens.push_back(Token(TokenType::EOF_TOK, ""));
    return tokens;
}
