// [TDD-GREEN] 통합 테스트 — Tokenizer→Parser→Checker→Executor 전체 파이프라인
#include <gtest/gtest.h>
#include "tokenizer.h"
#include "parser.h"
#include "checker.h"
#include "executor.h"
#include <sstream>
#include <stdexcept>

// 전체 파이프라인 실행 후 print 출력만 캡처
static std::string pipeline(const std::string& src) {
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

// I1: 변수 두 개 선언 + 덧셈 출력
TEST(IntegrationTest, I1_VarAdditionPrint) {
    EXPECT_EQ(pipeline("var x = 5; var y = 3; print x + y;"), "8");
}

// I2: for 루프 + 제곱 출력
TEST(IntegrationTest, I2_ForLoopSquares) {
    EXPECT_EQ(pipeline("for (var i = 1; i < 4; i = i + 1) { print i * i; }"), "1\n4\n9");
}

// I3: if-else 분기 (참)
TEST(IntegrationTest, I3_IfElseBranchTrue) {
    EXPECT_EQ(pipeline("var n = 10; if (n > 5) { print \"big\"; } else { print \"small\"; }"), "big");
}

// I4: 중첩 블록 스코프 격리 확인
TEST(IntegrationTest, I4_NestedBlockScopes) {
    EXPECT_EQ(pipeline("{ var x = 1; { var x = 2; print x; } print x; }"), "2\n1");
}

// I5: 런타임 오류 — 0으로 나누기 → 예외
TEST(IntegrationTest, I5_DivideByZeroThrows) {
    EXPECT_THROW(pipeline("print 1 / 0;"), std::runtime_error);
}

// I6: 정적 오류 — 로컬 자기 초기화 참조 → 예외 (Checker 단계)
TEST(IntegrationTest, I6_CheckerSelfRefThrows) {
    EXPECT_THROW(pipeline("{ var a = a; }"), std::runtime_error);
}
