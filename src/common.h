#pragma once
#include <string>
#include <variant>
#include <cmath>

enum class TokenType {
    LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE,
    SEMICOLON, PLUS, MINUS, STAR, SLASH, EQUAL, GREATER, LESS, BANG,
    IDENTIFIER, STRING, NUMBER,
    VAR, IF, ELSE, FOR, TRUE_TOK, FALSE_TOK, AND, OR, PRINT, EOF_TOK
};

struct Token {
    TokenType type;
    std::string origin;
    double numericValue = 0.0;
    Token(TokenType t, std::string o) : type(t), origin(std::move(o)) {}
    Token(TokenType t, std::string o, double v) : type(t), origin(std::move(o)), numericValue(v) {}
};

using Value = std::variant<double, bool, std::string>;

inline std::string valueToString(const Value& val) {
    if (std::holds_alternative<double>(val)) {
        double d = std::get<double>(val);
        if (std::floor(d) == d) return std::to_string((long long)d);
        return std::to_string(d);
    }
    if (std::holds_alternative<bool>(val)) return std::get<bool>(val) ? "true" : "false";
    return std::get<std::string>(val);
}

inline bool isTruthy(const Value& val) {
    if (std::holds_alternative<bool>(val)) return std::get<bool>(val);
    if (std::holds_alternative<double>(val)) return std::get<double>(val) != 0.0;
    return true;
}
