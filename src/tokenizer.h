#pragma once
#include "common.h"
#include <vector>
#include <unordered_map>

class Tokenizer {
private:
    std::string source;
    std::vector<Token> tokens;
    int start = 0;
    int current = 0;
    std::unordered_map<std::string, TokenType> keywords;

    bool isAtEnd() const;
    char advance();
    char peek() const;
    void addToken(TokenType type);
    void addToken(TokenType type, double number);
    void scanString();
    void scanNumber();
    void scanIdentifier();

public:
    explicit Tokenizer(const std::string& source);
    std::vector<Token> scanTokens();
};
