// [TDD-RED] 스텁: 실행 로직 없음 → 출력 및 예외 테스트 실패 예정
#include "executor.h"

Environment::Environment(std::shared_ptr<Environment> enc) : enclosing(enc) {}
void Environment::define(const std::string& n, Value v) { values[n] = v; }
Value Environment::get(const std::string&) { return 0.0; }
void Environment::assign(const std::string&, Value) {}

ExecutorUnit::ExecutorUnit()
    : env(std::make_shared<Environment>()), evaluateResult(0.0) {}

void ExecutorUnit::debugLog(const std::string&) {}
void ExecutorUnit::evaluate(std::shared_ptr<Expr>) {}

void ExecutorUnit::execute(const std::vector<std::shared_ptr<Stmt>>&) {}

void ExecutorUnit::visit(LiteralExpr&) {}
void ExecutorUnit::visit(VariableExpr&) {}
void ExecutorUnit::visit(UnaryExpr&) {}
void ExecutorUnit::visit(BinaryExpr&) {}
void ExecutorUnit::visit(AssignExpr&) {}
void ExecutorUnit::visit(ExpressionStmt&) {}
void ExecutorUnit::visit(PrintStmt&) {}
void ExecutorUnit::visit(VarStmt&) {}
void ExecutorUnit::visit(BlockStmt&) {}
void ExecutorUnit::visit(IfStmt&) {}
void ExecutorUnit::visit(ForStmt&) {}
