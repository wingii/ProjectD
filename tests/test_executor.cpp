#include <gtest/gtest.h>
#include "tokenizer.h"
#include "parser.h"
#include "checker.h"
#include "executor.h"
#include <sstream>
#include <stdexcept>

// 소스 → 파이프라인 실행 후 print 출력만 캡처 (디버그 로그 제거)
static std::string run(const std::string& src) {
    Tokenizer tok(src);
    auto tokens = tok.scanTokens();
    Parser p(tokens);
    auto stmts = p.parse();

    std::ostringstream null_buf;
    std::streambuf* old = std::cout.rdbuf(null_buf.rdbuf());
    CheckerUnit checker;
    try { checker.check(stmts); } catch (...) { std::cout.rdbuf(old); throw; }
    std::cout.rdbuf(old);

    std::ostringstream cap;
    old = std::cout.rdbuf(cap.rdbuf());
    ExecutorUnit exec;
    try { exec.execute(stmts); } catch (...) { std::cout.rdbuf(old); throw; }
    std::cout.rdbuf(old);

    std::string result, line;
    std::istringstream iss(cap.str());
    while (std::getline(iss, line)) {
        if (line.find("[Exec-") == std::string::npos) {
            if (!result.empty()) result += "\n";
            result += line;
        }
    }
    return result;
}

// E1: 정수 출력
TEST(ExecutorTest, E1_PrintNumber) {
    EXPECT_EQ(run("print 42;"), "42");
}

// E2: 문자열 출력
TEST(ExecutorTest, E2_PrintString) {
    EXPECT_EQ(run("print \"hi\";"), "hi");
}

// E3: 불리언 출력
TEST(ExecutorTest, E3_PrintBool) {
    EXPECT_EQ(run("print true;"), "true");
    EXPECT_EQ(run("print false;"), "false");
}

// E4: 덧셈
TEST(ExecutorTest, E4_Addition) {
    EXPECT_EQ(run("print 1 + 2;"), "3");
}

// E5: 뺄셈
TEST(ExecutorTest, E5_Subtraction) {
    EXPECT_EQ(run("print 10 - 3;"), "7");
}

// E6: 곱셈
TEST(ExecutorTest, E6_Multiplication) {
    EXPECT_EQ(run("print 2 * 3;"), "6");
}

// E7: 나눗셈
TEST(ExecutorTest, E7_Division) {
    EXPECT_EQ(run("print 9 / 3;"), "3");
}

// E8: 비교 연산 (참)
TEST(ExecutorTest, E8_ComparisonTrue) {
    EXPECT_EQ(run("print 5 > 3;"), "true");
}

// E9: 비교 연산 (거짓)
TEST(ExecutorTest, E9_ComparisonFalse) {
    EXPECT_EQ(run("print 1 < 0;"), "false");
}

// E10: 문자열 연결
TEST(ExecutorTest, E10_StringConcat) {
    EXPECT_EQ(run("print \"hello\" + \" world\";"), "hello world");
}

// E11: 단항 마이너스
TEST(ExecutorTest, E11_UnaryMinus) {
    EXPECT_EQ(run("print -5;"), "-5");
}

// E12: 논리 부정
TEST(ExecutorTest, E12_UnaryBang) {
    EXPECT_EQ(run("print !false;"), "true");
}

// E13: 변수 선언 후 참조
TEST(ExecutorTest, E13_VarDeclAndRef) {
    EXPECT_EQ(run("var x = 10; print x;"), "10");
}

// E14: 변수 재대입
TEST(ExecutorTest, E14_VarReassign) {
    EXPECT_EQ(run("var x = 5; x = 3; print x;"), "3");
}

// E15: 블록 스코프 격리
TEST(ExecutorTest, E15_BlockScope) {
    EXPECT_EQ(run("var x = 1; { var x = 2; print x; } print x;"), "2\n1");
}

// E16: if-else 참 분기
TEST(ExecutorTest, E16_IfTrue) {
    EXPECT_EQ(run("if (1 > 0) print 1; else print 0;"), "1");
}

// E17: if-else 거짓 분기
TEST(ExecutorTest, E17_IfFalse) {
    EXPECT_EQ(run("if (0 > 1) print 1; else print 0;"), "0");
}

// E18: for 루프 3회 반복
TEST(ExecutorTest, E18_ForLoop) {
    EXPECT_EQ(run("for (var i = 0; i < 3; i = i + 1) print i;"), "0\n1\n2");
}

// E19: 0으로 나누기 → 런타임 오류
TEST(ExecutorTest, E19_DivideByZeroThrows) {
    EXPECT_THROW(run("print 1 / 0;"), std::runtime_error);
}

// E20: 문자열에 단항 마이너스 → 런타임 오류
TEST(ExecutorTest, E20_UnaryMinusOnStringThrows) {
    EXPECT_THROW(run("print -\"hi\";"), std::runtime_error);
}

// E21: 숫자+문자열 혼용 → 런타임 오류
TEST(ExecutorTest, E21_MixedTypePlusThrows) {
    EXPECT_THROW(run("print 1 + \"hi\";"), std::runtime_error);
}

// E22: 미정의 변수 참조 → 런타임 오류
TEST(ExecutorTest, E22_UndefinedVarThrows) {
    EXPECT_THROW(run("print x;"), std::runtime_error);
}
