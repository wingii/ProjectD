// [TDD-RED] 스텁: 아무 검사도 수행하지 않음 → 오류 검출 테스트 실패 예정
#include "checker.h"
#include <iostream>

void CheckerUnit::debugLog(const std::string&) {}
void CheckerUnit::declare(const Token&) {}
void CheckerUnit::define(const Token&) {}

void CheckerUnit::check(const std::vector<std::shared_ptr<Stmt>>&) {}

void CheckerUnit::visit(LiteralExpr&) {}
void CheckerUnit::visit(VariableExpr&) {}
void CheckerUnit::visit(UnaryExpr&) {}
void CheckerUnit::visit(BinaryExpr&) {}
void CheckerUnit::visit(AssignExpr&) {}
void CheckerUnit::visit(ExpressionStmt&) {}
void CheckerUnit::visit(PrintStmt&) {}
void CheckerUnit::visit(VarStmt&) {}
void CheckerUnit::visit(BlockStmt&) {}
void CheckerUnit::visit(IfStmt&) {}
void CheckerUnit::visit(ForStmt&) {}
