#include <gtest/gtest.h>
#include "tokenizer.h"
#include "parser.h"
#include "checker.h"
#include <sstream>

static void checkSource(const std::string& src) {
    Tokenizer t(src);
    auto tokens = t.scanTokens();
    Parser p(tokens);
    auto stmts = p.parse();

    std::ostringstream devNull;
    std::streambuf* old = std::cout.rdbuf(devNull.rdbuf());
    CheckerUnit checker;
    try {
        checker.check(stmts);
        std::cout.rdbuf(old);
    } catch (...) {
        std::cout.rdbuf(old);
        throw;
    }
}

// C1: 로컬 스코프에서 자기 자신 초기화 참조 → 오류
TEST(CheckerTest, C1_SelfReferenceInLocalScope) {
    EXPECT_THROW(checkSource("{ var x = x; }"), std::runtime_error);
}

// C2: 같은 로컬 스코프 내 중복 선언 → 오류
TEST(CheckerTest, C2_DuplicateDeclInScope) {
    EXPECT_THROW(checkSource("{ var x = 1; var x = 2; }"), std::runtime_error);
}

// C3: 유효한 변수 선언 후 참조 → 정상
TEST(CheckerTest, C3_ValidVariableUsage) {
    EXPECT_NO_THROW(checkSource("{ var x = 1; print x; }"));
}

// C4: 중첩 스코프에서 동명 변수 섀도잉 허용
TEST(CheckerTest, C4_NestedScopeShadowingAllowed) {
    EXPECT_NO_THROW(checkSource("{ var x = 1; { var x = 2; } }"));
}

// C5: 글로벌 스코프는 스택이 비어 자기참조 체크 생략 → 정상
TEST(CheckerTest, C5_GlobalScopeNoStackCheck) {
    EXPECT_NO_THROW(checkSource("var x = 1; var y = x;"));
}

// C6: for 루프 변수 선언 + 참조 → 정상
TEST(CheckerTest, C6_ForLoopScope) {
    EXPECT_NO_THROW(checkSource("for (var i = 0; i < 3; i = i + 1) print i;"));
}

// C7: if 분기 내 블록 변수 → 정상
TEST(CheckerTest, C7_IfBranchBlock) {
    EXPECT_NO_THROW(checkSource("if (true) { var x = 1; }"));
}

// C8: 블록 내 선행 변수를 후속 변수 초기화에 사용 → 정상
TEST(CheckerTest, C8_PriorVarReferenceInSameScope) {
    EXPECT_NO_THROW(checkSource("{ var a = 1; var b = a; }"));
}
