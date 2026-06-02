// [TDD-REFACTOR] Parser — 반복 패턴 일관성 정리, 로직 동일
#include "parser.h"
#include <stdexcept>

Parser::Parser(const std::vector<Token>& toks) : tokens(toks) {}

bool Parser::isAtEnd() const { return peek().type == TokenType::EOF_TOK; }
Token Parser::peek() const { return tokens[current]; }
Token Parser::previous() const { return tokens[current - 1]; }
Token Parser::advance() { if (!isAtEnd()) current++; return previous(); }
bool Parser::check(TokenType type) const { return !isAtEnd() && peek().type == type; }

bool Parser::match(std::initializer_list<TokenType> types) {
    for (TokenType t : types) {
        if (check(t)) { advance(); return true; }
    }
    return false;
}

Token Parser::consume(TokenType type, const std::string& msg) {
    if (check(type)) return advance();
    throw std::runtime_error("Syntax Error: " + msg);
}

std::shared_ptr<Expr> Parser::expression() { return assignment(); }

std::shared_ptr<Expr> Parser::assignment() {
    auto expr = equality();
    if (match({TokenType::EQUAL})) {
        auto value = assignment();
        if (auto varExpr = std::dynamic_pointer_cast<VariableExpr>(expr))
            return std::make_shared<AssignExpr>(varExpr->name, value);
        throw std::runtime_error("Invalid assignment target.");
    }
    return expr;
}

// equality/term/factor: 좌결합 이항 연산자를 동일 패턴으로 처리
std::shared_ptr<Expr> Parser::equality() {
    auto expr = term();
    while (match({TokenType::GREATER, TokenType::LESS})) {
        auto op = previous(); expr = std::make_shared<BinaryExpr>(expr, op, term());
    }
    return expr;
}

std::shared_ptr<Expr> Parser::term() {
    auto expr = factor();
    while (match({TokenType::PLUS, TokenType::MINUS})) {
        auto op = previous(); expr = std::make_shared<BinaryExpr>(expr, op, factor());
    }
    return expr;
}

std::shared_ptr<Expr> Parser::factor() {
    auto expr = unary();
    while (match({TokenType::STAR, TokenType::SLASH})) {
        auto op = previous(); expr = std::make_shared<BinaryExpr>(expr, op, unary());
    }
    return expr;
}

std::shared_ptr<Expr> Parser::unary() {
    if (match({TokenType::MINUS, TokenType::BANG})) {
        Token op = previous();
        return std::make_shared<UnaryExpr>(op, unary());
    }
    return primary();
}

std::shared_ptr<Expr> Parser::primary() {
    if (match({TokenType::FALSE_TOK})) return std::make_shared<LiteralExpr>(false);
    if (match({TokenType::TRUE_TOK}))  return std::make_shared<LiteralExpr>(true);
    if (match({TokenType::NUMBER}))    return std::make_shared<LiteralExpr>(previous().numericValue);
    if (match({TokenType::STRING}))    return std::make_shared<LiteralExpr>(previous().origin);
    if (match({TokenType::IDENTIFIER})) return std::make_shared<VariableExpr>(previous());
    if (match({TokenType::LEFT_PAREN})) {
        auto expr = expression();
        consume(TokenType::RIGHT_PAREN, "Expect ')' after expression.");
        return expr;
    }
    throw std::runtime_error("Expect expression.");
}

std::shared_ptr<Stmt> Parser::statement() {
    if (match({TokenType::IF}))         return ifStatement();
    if (match({TokenType::FOR}))        return forStatement();
    if (match({TokenType::PRINT}))      return printStatement();
    if (match({TokenType::LEFT_BRACE})) return std::make_shared<BlockStmt>(block());
    return expressionStatement();
}

std::shared_ptr<Stmt> Parser::ifStatement() {
    consume(TokenType::LEFT_PAREN, "Expect '(' after 'if'.");
    auto condition = expression();
    consume(TokenType::RIGHT_PAREN, "Expect ')' after if condition.");
    auto thenBranch = statement();
    std::shared_ptr<Stmt> elseBranch = nullptr;
    if (match({TokenType::ELSE})) elseBranch = statement();
    return std::make_shared<IfStmt>(condition, thenBranch, elseBranch);
}

std::shared_ptr<Stmt> Parser::forStatement() {
    consume(TokenType::LEFT_PAREN, "Expect '(' after 'for'.");
    std::shared_ptr<Stmt> initializer;
    if (match({TokenType::SEMICOLON}))     initializer = nullptr;
    else if (match({TokenType::VAR}))      initializer = varDeclaration();
    else                                   initializer = expressionStatement();

    std::shared_ptr<Expr> condition;
    if (!check(TokenType::SEMICOLON)) condition = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after loop condition.");

    std::shared_ptr<Expr> increment;
    if (!check(TokenType::RIGHT_PAREN)) increment = expression();
    consume(TokenType::RIGHT_PAREN, "Expect ')' after for clauses.");

    return std::make_shared<ForStmt>(initializer, condition, increment, statement());
}

std::shared_ptr<Stmt> Parser::printStatement() {
    auto value = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after value.");
    return std::make_shared<PrintStmt>(value);
}

std::shared_ptr<Stmt> Parser::expressionStatement() {
    auto expr = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after expression.");
    return std::make_shared<ExpressionStmt>(expr);
}

std::vector<std::shared_ptr<Stmt>> Parser::block() {
    std::vector<std::shared_ptr<Stmt>> stmts;
    while (!check(TokenType::RIGHT_BRACE) && !isAtEnd())
        stmts.push_back(declaration());
    consume(TokenType::RIGHT_BRACE, "Expect '}' after block.");
    return stmts;
}

std::shared_ptr<Stmt> Parser::declaration() {
    if (match({TokenType::VAR})) return varDeclaration();
    return statement();
}

std::shared_ptr<Stmt> Parser::varDeclaration() {
    Token name = consume(TokenType::IDENTIFIER, "Expect variable name.");
    std::shared_ptr<Expr> initializer;
    if (match({TokenType::EQUAL})) initializer = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after variable declaration.");
    return std::make_shared<VarStmt>(name, initializer);
}

std::vector<std::shared_ptr<Stmt>> Parser::parse() {
    std::vector<std::shared_ptr<Stmt>> statements;
    while (!isAtEnd()) statements.push_back(declaration());
    return statements;
}
