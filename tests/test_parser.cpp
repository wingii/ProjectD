#include <gtest/gtest.h>
#include "tokenizer.h"
#include "parser.h"

static std::vector<std::shared_ptr<Stmt>> parseSource(const std::string& src) {
    Tokenizer t(src);
    auto tokens = t.scanTokens();
    Parser p(tokens);
    return p.parse();
}

// P1: 숫자 리터럴 → ExpressionStmt(LiteralExpr)
TEST(ParserTest, P1_NumberLiteralStmt) {
    auto stmts = parseSource("42;");
    ASSERT_EQ(stmts.size(), 1u);
    auto* es = dynamic_cast<ExpressionStmt*>(stmts[0].get());
    ASSERT_NE(es, nullptr);
    auto* lit = dynamic_cast<LiteralExpr*>(es->expr.get());
    ASSERT_NE(lit, nullptr);
    EXPECT_DOUBLE_EQ(std::get<double>(lit->value), 42.0);
}

// P2: 문자열 리터럴
TEST(ParserTest, P2_StringLiteralStmt) {
    auto stmts = parseSource("\"hello\";");
    ASSERT_EQ(stmts.size(), 1u);
    auto* es = dynamic_cast<ExpressionStmt*>(stmts[0].get());
    auto* lit = dynamic_cast<LiteralExpr*>(es->expr.get());
    ASSERT_NE(lit, nullptr);
    EXPECT_EQ(std::get<std::string>(lit->value), "hello");
}

// P3: 불리언 리터럴 2개
TEST(ParserTest, P3_BoolLiterals) {
    auto stmts = parseSource("true; false;");
    ASSERT_EQ(stmts.size(), 2u);
    auto* l1 = dynamic_cast<LiteralExpr*>(
        dynamic_cast<ExpressionStmt*>(stmts[0].get())->expr.get());
    EXPECT_TRUE(std::get<bool>(l1->value));
    auto* l2 = dynamic_cast<LiteralExpr*>(
        dynamic_cast<ExpressionStmt*>(stmts[1].get())->expr.get());
    EXPECT_FALSE(std::get<bool>(l2->value));
}

// P4: 덧셈 이항 표현식
TEST(ParserTest, P4_BinaryAddition) {
    auto stmts = parseSource("1 + 2;");
    ASSERT_EQ(stmts.size(), 1u);
    auto* es = dynamic_cast<ExpressionStmt*>(stmts[0].get());
    auto* bin = dynamic_cast<BinaryExpr*>(es->expr.get());
    ASSERT_NE(bin, nullptr);
    EXPECT_EQ(bin->op.type, TokenType::PLUS);
}

// P5: 연산자 우선순위 — 1 + 2 * 3 → +(1, *(2,3))
TEST(ParserTest, P5_OperatorPrecedence) {
    auto stmts = parseSource("1 + 2 * 3;");
    auto* es = dynamic_cast<ExpressionStmt*>(stmts[0].get());
    auto* outer = dynamic_cast<BinaryExpr*>(es->expr.get());
    ASSERT_NE(outer, nullptr);
    EXPECT_EQ(outer->op.type, TokenType::PLUS);
    auto* inner = dynamic_cast<BinaryExpr*>(outer->right.get());
    ASSERT_NE(inner, nullptr);
    EXPECT_EQ(inner->op.type, TokenType::STAR);
}

// P6: 괄호 묶음 — (1+2)*3 → *(+(1,2), 3)
TEST(ParserTest, P6_Grouping) {
    auto stmts = parseSource("(1 + 2) * 3;");
    auto* es = dynamic_cast<ExpressionStmt*>(stmts[0].get());
    auto* outer = dynamic_cast<BinaryExpr*>(es->expr.get());
    ASSERT_NE(outer, nullptr);
    EXPECT_EQ(outer->op.type, TokenType::STAR);
    auto* inner = dynamic_cast<BinaryExpr*>(outer->left.get());
    ASSERT_NE(inner, nullptr);
    EXPECT_EQ(inner->op.type, TokenType::PLUS);
}

// P7: 단항 마이너스
TEST(ParserTest, P7_UnaryMinus) {
    auto stmts = parseSource("-5;");
    auto* es = dynamic_cast<ExpressionStmt*>(stmts[0].get());
    auto* un = dynamic_cast<UnaryExpr*>(es->expr.get());
    ASSERT_NE(un, nullptr);
    EXPECT_EQ(un->op.type, TokenType::MINUS);
}

// P8: 단항 부정
TEST(ParserTest, P8_UnaryBang) {
    auto stmts = parseSource("!true;");
    auto* es = dynamic_cast<ExpressionStmt*>(stmts[0].get());
    auto* un = dynamic_cast<UnaryExpr*>(es->expr.get());
    ASSERT_NE(un, nullptr);
    EXPECT_EQ(un->op.type, TokenType::BANG);
}

// P9: 변수 선언 + 초기화
TEST(ParserTest, P9_VarDeclWithInit) {
    auto stmts = parseSource("var x = 10;");
    ASSERT_EQ(stmts.size(), 1u);
    auto* vs = dynamic_cast<VarStmt*>(stmts[0].get());
    ASSERT_NE(vs, nullptr);
    EXPECT_EQ(vs->name.origin, "x");
    EXPECT_NE(vs->init, nullptr);
}

// P10: 변수 선언 (초기값 없음)
TEST(ParserTest, P10_VarDeclNoInit) {
    auto stmts = parseSource("var y;");
    auto* vs = dynamic_cast<VarStmt*>(stmts[0].get());
    ASSERT_NE(vs, nullptr);
    EXPECT_EQ(vs->name.origin, "y");
    EXPECT_EQ(vs->init, nullptr);
}

// P11: 대입 표현식
TEST(ParserTest, P11_AssignExpr) {
    auto stmts = parseSource("x = 5;");
    auto* es = dynamic_cast<ExpressionStmt*>(stmts[0].get());
    auto* assign = dynamic_cast<AssignExpr*>(es->expr.get());
    ASSERT_NE(assign, nullptr);
    EXPECT_EQ(assign->name.origin, "x");
}

// P12: print 문
TEST(ParserTest, P12_PrintStmt) {
    auto stmts = parseSource("print 42;");
    ASSERT_EQ(stmts.size(), 1u);
    EXPECT_NE(dynamic_cast<PrintStmt*>(stmts[0].get()), nullptr);
}

// P13: if 단독 (else 없음)
TEST(ParserTest, P13_IfNoElse) {
    auto stmts = parseSource("if (x > 0) print x;");
    auto* ifs = dynamic_cast<IfStmt*>(stmts[0].get());
    ASSERT_NE(ifs, nullptr);
    EXPECT_NE(ifs->thenBranch, nullptr);
    EXPECT_EQ(ifs->elseBranch, nullptr);
}

// P14: if-else
TEST(ParserTest, P14_IfElse) {
    auto stmts = parseSource("if (x > 0) print x; else print 0;");
    auto* ifs = dynamic_cast<IfStmt*>(stmts[0].get());
    ASSERT_NE(ifs, nullptr);
    EXPECT_NE(ifs->elseBranch, nullptr);
}

// P15: for 루프
TEST(ParserTest, P15_ForLoop) {
    auto stmts = parseSource("for (var i = 0; i < 3; i = i + 1) print i;");
    ASSERT_EQ(stmts.size(), 1u);
    EXPECT_NE(dynamic_cast<ForStmt*>(stmts[0].get()), nullptr);
}

// P16: 블록 문
TEST(ParserTest, P16_BlockStmt) {
    auto stmts = parseSource("{ var x = 1; print x; }");
    ASSERT_EQ(stmts.size(), 1u);
    auto* blk = dynamic_cast<BlockStmt*>(stmts[0].get());
    ASSERT_NE(blk, nullptr);
    EXPECT_EQ(blk->stmts.size(), 2u);
}

// P17: 불완전 표현식 → throws
TEST(ParserTest, P17_IncompleteExprThrows) {
    EXPECT_THROW(parseSource("1 +"), std::runtime_error);
}

// P18: if 괄호 미닫힘 → throws
TEST(ParserTest, P18_IfMissingCloseParenThrows) {
    EXPECT_THROW(parseSource("if (x > 0 print x;"), std::runtime_error);
}

// P19: 세미콜론 누락 → throws
TEST(ParserTest, P19_MissingSemicolonThrows) {
    EXPECT_THROW(parseSource("var x = 10"), std::runtime_error);
}
