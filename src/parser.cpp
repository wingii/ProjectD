// [TDD-RED] 스텁: 인터페이스만 존재, 구현 없음 → 테스트 실패 예정
#include "parser.h"

Parser::Parser(const std::vector<Token>& toks) : tokens(toks) {}

bool Parser::isAtEnd() const { return false; }
Token Parser::peek() const { return tokens.empty() ? Token(TokenType::EOF_TOK,"") : tokens[current]; }
Token Parser::previous() const { return tokens[0]; }
Token Parser::advance() { return tokens[0]; }
bool Parser::check(TokenType) const { return false; }
bool Parser::match(std::initializer_list<TokenType>) { return false; }
Token Parser::consume(TokenType, const std::string& msg) { throw std::runtime_error(msg); }

std::shared_ptr<Expr> Parser::expression() { return nullptr; }
std::shared_ptr<Expr> Parser::assignment() { return nullptr; }
std::shared_ptr<Expr> Parser::equality() { return nullptr; }
std::shared_ptr<Expr> Parser::term() { return nullptr; }
std::shared_ptr<Expr> Parser::factor() { return nullptr; }
std::shared_ptr<Expr> Parser::unary() { return nullptr; }
std::shared_ptr<Expr> Parser::primary() { return nullptr; }
std::shared_ptr<Stmt> Parser::statement() { return nullptr; }
std::shared_ptr<Stmt> Parser::ifStatement() { return nullptr; }
std::shared_ptr<Stmt> Parser::forStatement() { return nullptr; }
std::shared_ptr<Stmt> Parser::printStatement() { return nullptr; }
std::shared_ptr<Stmt> Parser::expressionStatement() { return nullptr; }
std::vector<std::shared_ptr<Stmt>> Parser::block() { return {}; }
std::shared_ptr<Stmt> Parser::declaration() { return nullptr; }
std::shared_ptr<Stmt> Parser::varDeclaration() { return nullptr; }

std::vector<std::shared_ptr<Stmt>> Parser::parse() {
    return {};
}
