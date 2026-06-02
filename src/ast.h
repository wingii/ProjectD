#pragma once
#include "common.h"
#include <memory>
#include <vector>

class LiteralExpr; class VariableExpr; class UnaryExpr; class BinaryExpr; class AssignExpr;
class ExpressionStmt; class PrintStmt; class VarStmt; class BlockStmt; class IfStmt; class ForStmt;

class ExprVisitor {
public:
    virtual ~ExprVisitor() = default;
    virtual void visit(LiteralExpr& expr) = 0;
    virtual void visit(VariableExpr& expr) = 0;
    virtual void visit(UnaryExpr& expr) = 0;
    virtual void visit(BinaryExpr& expr) = 0;
    virtual void visit(AssignExpr& expr) = 0;
};

class StmtVisitor {
public:
    virtual ~StmtVisitor() = default;
    virtual void visit(ExpressionStmt& stmt) = 0;
    virtual void visit(PrintStmt& stmt) = 0;
    virtual void visit(VarStmt& stmt) = 0;
    virtual void visit(BlockStmt& stmt) = 0;
    virtual void visit(IfStmt& stmt) = 0;
    virtual void visit(ForStmt& stmt) = 0;
};

class Expr { public: virtual ~Expr() = default; virtual void accept(ExprVisitor&) = 0; };
class Stmt { public: virtual ~Stmt() = default; virtual void accept(StmtVisitor&) = 0; };

class LiteralExpr : public Expr {
public:
    Value value;
    explicit LiteralExpr(Value v) : value(std::move(v)) {}
    void accept(ExprVisitor& vis) override { vis.visit(*this); }
};

class VariableExpr : public Expr {
public:
    Token name;
    explicit VariableExpr(Token n) : name(std::move(n)) {}
    void accept(ExprVisitor& vis) override { vis.visit(*this); }
};

class UnaryExpr : public Expr {
public:
    Token op;
    std::shared_ptr<Expr> right;
    UnaryExpr(Token op, std::shared_ptr<Expr> r) : op(std::move(op)), right(std::move(r)) {}
    void accept(ExprVisitor& vis) override { vis.visit(*this); }
};

class BinaryExpr : public Expr {
public:
    std::shared_ptr<Expr> left;
    Token op;
    std::shared_ptr<Expr> right;
    BinaryExpr(std::shared_ptr<Expr> l, Token op, std::shared_ptr<Expr> r)
        : left(std::move(l)), op(std::move(op)), right(std::move(r)) {}
    void accept(ExprVisitor& vis) override { vis.visit(*this); }
};

class AssignExpr : public Expr {
public:
    Token name;
    std::shared_ptr<Expr> value;
    AssignExpr(Token n, std::shared_ptr<Expr> v) : name(std::move(n)), value(std::move(v)) {}
    void accept(ExprVisitor& vis) override { vis.visit(*this); }
};

class ExpressionStmt : public Stmt {
public:
    std::shared_ptr<Expr> expr;
    explicit ExpressionStmt(std::shared_ptr<Expr> e) : expr(std::move(e)) {}
    void accept(StmtVisitor& vis) override { vis.visit(*this); }
};

class PrintStmt : public Stmt {
public:
    std::shared_ptr<Expr> expr;
    explicit PrintStmt(std::shared_ptr<Expr> e) : expr(std::move(e)) {}
    void accept(StmtVisitor& vis) override { vis.visit(*this); }
};

class VarStmt : public Stmt {
public:
    Token name;
    std::shared_ptr<Expr> init;
    VarStmt(Token n, std::shared_ptr<Expr> i) : name(std::move(n)), init(std::move(i)) {}
    void accept(StmtVisitor& vis) override { vis.visit(*this); }
};

class BlockStmt : public Stmt {
public:
    std::vector<std::shared_ptr<Stmt>> stmts;
    explicit BlockStmt(std::vector<std::shared_ptr<Stmt>> s) : stmts(std::move(s)) {}
    void accept(StmtVisitor& vis) override { vis.visit(*this); }
};

class IfStmt : public Stmt {
public:
    std::shared_ptr<Expr> condition;
    std::shared_ptr<Stmt> thenBranch;
    std::shared_ptr<Stmt> elseBranch;
    IfStmt(std::shared_ptr<Expr> c, std::shared_ptr<Stmt> t, std::shared_ptr<Stmt> e)
        : condition(std::move(c)), thenBranch(std::move(t)), elseBranch(std::move(e)) {}
    void accept(StmtVisitor& vis) override { vis.visit(*this); }
};

class ForStmt : public Stmt {
public:
    std::shared_ptr<Stmt> init;
    std::shared_ptr<Expr> condition;
    std::shared_ptr<Expr> increment;
    std::shared_ptr<Stmt> body;
    ForStmt(std::shared_ptr<Stmt> i, std::shared_ptr<Expr> c,
            std::shared_ptr<Expr> inc, std::shared_ptr<Stmt> b)
        : init(std::move(i)), condition(std::move(c)), increment(std::move(inc)), body(std::move(b)) {}
    void accept(StmtVisitor& vis) override { vis.visit(*this); }
};
