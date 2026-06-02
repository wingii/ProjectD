// [TDD-GREEN] CheckerUnit 전체 구현 — 테스트 C1~C8 통과
#include "checker.h"
#include <iostream>
#include <stdexcept>

void CheckerUnit::debugLog(const std::string& msg) {
    std::cout << "  [Checker-" << stepCount++ << "] " << msg << "\n";
}

void CheckerUnit::declare(const Token& name) {
    if (scopes.empty()) return;
    auto& scope = scopes.back();
    if (scope.count(name.origin)) {
        debugLog("오류 발생: 스코프 내 중복 선언 ('" + name.origin + "')");
        throw std::runtime_error("Already a variable with this name in this scope.");
    }
    scope[name.origin] = false;
    debugLog("변수 선언됨 (초기화 전): " + name.origin);
}

void CheckerUnit::define(const Token& name) {
    if (!scopes.empty()) {
        scopes.back()[name.origin] = true;
        debugLog("변수 초기화 완료: " + name.origin);
    }
}

void CheckerUnit::check(const std::vector<std::shared_ptr<Stmt>>& stmts) {
    stepCount = 1;
    debugLog("정적 의미(Semantics) 검사 시작");
    for (const auto& s : stmts) s->accept(*this);
    debugLog("정적 의미 검사 완료 (오류 없음)");
}

void CheckerUnit::visit(LiteralExpr&) {}
void CheckerUnit::visit(AssignExpr& expr) { expr.value->accept(*this); }
void CheckerUnit::visit(BinaryExpr& expr) { expr.left->accept(*this); expr.right->accept(*this); }
void CheckerUnit::visit(UnaryExpr& expr)  { expr.right->accept(*this); }

void CheckerUnit::visit(VariableExpr& expr) {
    if (!scopes.empty()) {
        auto& scope = scopes.back();
        auto it = scope.find(expr.name.origin);
        // 선언됐지만 아직 초기화 전(false) → 자기 참조 오류
        if (it != scope.end() && !it->second) {
            debugLog("오류 발생: 자기 초기화식에서 변수 참조 ('" + expr.name.origin + "')");
            throw std::runtime_error("Can't read local variable in initializer.");
        }
    }
}

void CheckerUnit::visit(ExpressionStmt& stmt) { stmt.expr->accept(*this); }
void CheckerUnit::visit(PrintStmt& stmt)       { stmt.expr->accept(*this); }

void CheckerUnit::visit(VarStmt& stmt) {
    debugLog("Var Stmt 검사 시작: " + stmt.name.origin);
    declare(stmt.name);
    if (stmt.init) stmt.init->accept(*this);
    define(stmt.name);
}

void CheckerUnit::visit(BlockStmt& stmt) {
    debugLog("새로운 블록 스코프 생성 {");
    scopes.push_back({});
    for (auto& s : stmt.stmts) s->accept(*this);
    scopes.pop_back();
    debugLog("블록 스코프 종료 }");
}

void CheckerUnit::visit(IfStmt& stmt) {
    stmt.condition->accept(*this);
    stmt.thenBranch->accept(*this);
    if (stmt.elseBranch) stmt.elseBranch->accept(*this);
}

void CheckerUnit::visit(ForStmt& stmt) {
    // for(;;) 는 자체 스코프를 가짐 (변수 i가 루프 밖으로 유출 안 됨)
    scopes.push_back({});
    if (stmt.init)      stmt.init->accept(*this);
    if (stmt.condition) stmt.condition->accept(*this);
    if (stmt.increment) stmt.increment->accept(*this);
    stmt.body->accept(*this);
    scopes.pop_back();
}
