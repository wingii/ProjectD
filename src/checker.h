#pragma once
#include "ast.h"
#include <vector>
#include <unordered_map>

class CheckerUnit : public ExprVisitor, public StmtVisitor {
private:
    std::vector<std::unordered_map<std::string, bool>> scopes;
    int stepCount = 1;

    void debugLog(const std::string& msg);
    void declare(const Token& name);
    void define(const Token& name);

public:
    void check(const std::vector<std::shared_ptr<Stmt>>& stmts);

    void visit(LiteralExpr& expr) override;
    void visit(VariableExpr& expr) override;
    void visit(UnaryExpr& expr) override;
    void visit(BinaryExpr& expr) override;
    void visit(AssignExpr& expr) override;

    void visit(ExpressionStmt& stmt) override;
    void visit(PrintStmt& stmt) override;
    void visit(VarStmt& stmt) override;
    void visit(BlockStmt& stmt) override;
    void visit(IfStmt& stmt) override;
    void visit(ForStmt& stmt) override;
};
