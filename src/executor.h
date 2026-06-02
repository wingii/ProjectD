#pragma once
#include "ast.h"
#include <unordered_map>
#include <memory>

class Environment {
    std::unordered_map<std::string, Value> values;
    std::shared_ptr<Environment> enclosing;
public:
    explicit Environment(std::shared_ptr<Environment> enclosing = nullptr);
    void define(const std::string& name, Value value);
    Value get(const std::string& name);
    void assign(const std::string& name, Value value);
};

class ExecutorUnit : public ExprVisitor, public StmtVisitor {
private:
    std::shared_ptr<Environment> env;
    Value evaluateResult;
    int stepCount = 1;

    void debugLog(const std::string& msg);
    void evaluate(std::shared_ptr<Expr> expr);

public:
    ExecutorUnit();
    void execute(const std::vector<std::shared_ptr<Stmt>>& stmts);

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
