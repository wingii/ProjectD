// [TDD-GREEN] ExecutorUnit 전체 구현 — 테스트 E1~E22 통과
#include "executor.h"
#include <iostream>
#include <stdexcept>

// ── Environment ──────────────────────────────────────────
Environment::Environment(std::shared_ptr<Environment> enc) : enclosing(enc) {}

void Environment::define(const std::string& name, Value value) {
    values[name] = value;
}

Value Environment::get(const std::string& name) {
    auto it = values.find(name);
    if (it != values.end()) return it->second;
    if (enclosing) return enclosing->get(name);
    throw std::runtime_error("Undefined variable '" + name + "'.");
}

void Environment::assign(const std::string& name, Value value) {
    auto it = values.find(name);
    if (it != values.end()) { it->second = value; return; }
    if (enclosing) { enclosing->assign(name, value); return; }
    throw std::runtime_error("Undefined variable '" + name + "'.");
}

// ── ExecutorUnit ─────────────────────────────────────────
ExecutorUnit::ExecutorUnit()
    : env(std::make_shared<Environment>()), evaluateResult(0.0) {}

void ExecutorUnit::debugLog(const std::string& msg) {
    std::cout << "    [Exec-" << stepCount++ << "] " << msg << "\n";
}

void ExecutorUnit::evaluate(std::shared_ptr<Expr> expr) { expr->accept(*this); }

void ExecutorUnit::execute(const std::vector<std::shared_ptr<Stmt>>& stmts) {
    stepCount = 1;
    for (const auto& s : stmts) s->accept(*this);
}

void ExecutorUnit::visit(LiteralExpr& expr) {
    evaluateResult = expr.value;
    debugLog("Literal(" + valueToString(expr.value) + ") 반환");
}

void ExecutorUnit::visit(VariableExpr& expr) {
    try {
        evaluateResult = env->get(expr.name.origin);
        debugLog("Variable(" + expr.name.origin + ") -> " + valueToString(evaluateResult));
    } catch (const std::exception&) {
        debugLog("런타임 오류: 미정의 변수 (" + expr.name.origin + ")");
        throw;
    }
}

void ExecutorUnit::visit(UnaryExpr& expr) {
    evaluate(expr.right);
    Value right = evaluateResult;
    if (expr.op.type == TokenType::MINUS) {
        if (!std::holds_alternative<double>(right)) {
            debugLog("런타임 오류: 단항 -의 피연산자가 숫자 아님");
            throw std::runtime_error("Operand must be a number.");
        }
        evaluateResult = -std::get<double>(right);
    } else if (expr.op.type == TokenType::BANG) {
        evaluateResult = !isTruthy(right);
    }
    debugLog("Unary(" + expr.op.origin + ") -> " + valueToString(evaluateResult));
}

void ExecutorUnit::visit(BinaryExpr& expr) {
    evaluate(expr.left);  Value left = evaluateResult;
    evaluate(expr.right); Value right = evaluateResult;

    switch (expr.op.type) {
    case TokenType::PLUS:
        if (std::holds_alternative<double>(left) && std::holds_alternative<double>(right))
            evaluateResult = std::get<double>(left) + std::get<double>(right);
        else if (std::holds_alternative<std::string>(left) && std::holds_alternative<std::string>(right))
            evaluateResult = std::get<std::string>(left) + std::get<std::string>(right);
        else {
            debugLog("런타임 오류: + 연산자 타입 불일치");
            throw std::runtime_error("Operands must be two numbers or two strings.");
        }
        break;
    case TokenType::MINUS:
    case TokenType::STAR:
    case TokenType::GREATER:
    case TokenType::LESS:
        if (!std::holds_alternative<double>(left) || !std::holds_alternative<double>(right)) {
            debugLog("런타임 오류: 산술/비교 피연산자가 숫자 아님");
            throw std::runtime_error("Operands must be numbers.");
        }
        if (expr.op.type == TokenType::MINUS)
            evaluateResult = std::get<double>(left) - std::get<double>(right);
        else if (expr.op.type == TokenType::STAR)
            evaluateResult = std::get<double>(left) * std::get<double>(right);
        else if (expr.op.type == TokenType::GREATER)
            evaluateResult = std::get<double>(left) > std::get<double>(right);
        else
            evaluateResult = std::get<double>(left) < std::get<double>(right);
        break;
    case TokenType::SLASH:
        if (!std::holds_alternative<double>(left) || !std::holds_alternative<double>(right)) {
            debugLog("런타임 오류: 나눗셈 피연산자가 숫자 아님");
            throw std::runtime_error("Operands must be numbers.");
        }
        if (std::get<double>(right) == 0.0) {
            debugLog("런타임 오류: 0으로 나누기");
            throw std::runtime_error("Divide by zero error.");
        }
        evaluateResult = std::get<double>(left) / std::get<double>(right);
        break;
    default: break;
    }
    debugLog("Binary(" + expr.op.origin + ") -> " + valueToString(evaluateResult));
}

void ExecutorUnit::visit(AssignExpr& expr) {
    evaluate(expr.value);
    env->assign(expr.name.origin, evaluateResult);
    debugLog("Assign: " + expr.name.origin + " = " + valueToString(evaluateResult));
}

void ExecutorUnit::visit(ExpressionStmt& stmt) {
    evaluate(stmt.expr);
    debugLog("ExpressionStmt 완료");
}

void ExecutorUnit::visit(PrintStmt& stmt) {
    debugLog("PrintStmt 평가 시작");
    evaluate(stmt.expr);
    std::cout << valueToString(evaluateResult) << "\n";
    debugLog("PrintStmt 완료");
}

void ExecutorUnit::visit(VarStmt& stmt) {
    Value value = 0.0;
    if (stmt.init) { evaluate(stmt.init); value = evaluateResult; }
    env->define(stmt.name.origin, value);
    debugLog("VarStmt: " + stmt.name.origin + " = " + valueToString(value));
}

void ExecutorUnit::visit(BlockStmt& stmt) {
    debugLog("BlockStmt 시작");
    auto prev = env;
    try {
        env = std::make_shared<Environment>(prev);
        for (auto& s : stmt.stmts) s->accept(*this);
    } catch (...) { env = prev; throw; }
    env = prev;
    debugLog("BlockStmt 완료");
}

void ExecutorUnit::visit(IfStmt& stmt) {
    debugLog("IfStmt condition 평가");
    evaluate(stmt.condition);
    if (isTruthy(evaluateResult)) {
        debugLog("IfStmt: true → then 진입");
        stmt.thenBranch->accept(*this);
    } else if (stmt.elseBranch) {
        debugLog("IfStmt: false → else 진입");
        stmt.elseBranch->accept(*this);
    }
}

void ExecutorUnit::visit(ForStmt& stmt) {
    debugLog("ForStmt 초기화");
    auto prev = env;
    try {
        env = std::make_shared<Environment>(prev);
        if (stmt.init) stmt.init->accept(*this);
        while (true) {
            if (stmt.condition) {
                evaluate(stmt.condition);
                if (!isTruthy(evaluateResult)) break;
            }
            stmt.body->accept(*this);
            if (stmt.increment) evaluate(stmt.increment);
        }
    } catch (...) { env = prev; throw; }
    env = prev;
    debugLog("ForStmt 완료");
}
