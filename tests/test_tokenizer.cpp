#include <gtest/gtest.h>
#include "tokenizer.h"
#include <stdexcept>

static std::vector<TokenType> getTypes(const std::string& src) {
    Tokenizer t(src);
    auto tokens = t.scanTokens();
    std::vector<TokenType> types;
    for (auto& tok : tokens) types.push_back(tok.type);
    return types;
}

// T1: 단일 문자 토큰 ( ) { }
TEST(TokenizerTest, T1_SingleCharTokens) {
    auto types = getTypes("(){}");
    ASSERT_GE(types.size(), 5u);
    EXPECT_EQ(types[0], TokenType::LEFT_PAREN);
    EXPECT_EQ(types[1], TokenType::RIGHT_PAREN);
    EXPECT_EQ(types[2], TokenType::LEFT_BRACE);
    EXPECT_EQ(types[3], TokenType::RIGHT_BRACE);
    EXPECT_EQ(types[4], TokenType::EOF_TOK);
}

// T2: 연산자 전체
TEST(TokenizerTest, T2_Operators) {
    auto types = getTypes("+ - * / = > < !");
    ASSERT_GE(types.size(), 9u);
    EXPECT_EQ(types[0], TokenType::PLUS);
    EXPECT_EQ(types[1], TokenType::MINUS);
    EXPECT_EQ(types[2], TokenType::STAR);
    EXPECT_EQ(types[3], TokenType::SLASH);
    EXPECT_EQ(types[4], TokenType::EQUAL);
    EXPECT_EQ(types[5], TokenType::GREATER);
    EXPECT_EQ(types[6], TokenType::LESS);
    EXPECT_EQ(types[7], TokenType::BANG);
}

// T3: 정수 리터럴
TEST(TokenizerTest, T3_IntegerLiteral) {
    Tokenizer t("42");
    auto tokens = t.scanTokens();
    ASSERT_GE(tokens.size(), 1u);
    EXPECT_EQ(tokens[0].type, TokenType::NUMBER);
    EXPECT_DOUBLE_EQ(tokens[0].numericValue, 42.0);
}

// T4: 소수 리터럴
TEST(TokenizerTest, T4_FloatLiteral) {
    Tokenizer t("3.14");
    auto tokens = t.scanTokens();
    ASSERT_GE(tokens.size(), 1u);
    EXPECT_EQ(tokens[0].type, TokenType::NUMBER);
    EXPECT_DOUBLE_EQ(tokens[0].numericValue, 3.14);
}

// T5: 문자열 리터럴 (따옴표 제거된 값)
TEST(TokenizerTest, T5_StringLiteral) {
    Tokenizer t("\"hello\"");
    auto tokens = t.scanTokens();
    ASSERT_GE(tokens.size(), 1u);
    EXPECT_EQ(tokens[0].type, TokenType::STRING);
    EXPECT_EQ(tokens[0].origin, "hello");
}

// T6: 키워드 전체 7개
TEST(TokenizerTest, T6_Keywords) {
    auto types = getTypes("var if else for true false print");
    ASSERT_GE(types.size(), 8u);
    EXPECT_EQ(types[0], TokenType::VAR);
    EXPECT_EQ(types[1], TokenType::IF);
    EXPECT_EQ(types[2], TokenType::ELSE);
    EXPECT_EQ(types[3], TokenType::FOR);
    EXPECT_EQ(types[4], TokenType::TRUE_TOK);
    EXPECT_EQ(types[5], TokenType::FALSE_TOK);
    EXPECT_EQ(types[6], TokenType::PRINT);
    EXPECT_EQ(types[7], TokenType::EOF_TOK);
}

// T7: 식별자
TEST(TokenizerTest, T7_Identifier) {
    Tokenizer t("myVar");
    auto tokens = t.scanTokens();
    ASSERT_GE(tokens.size(), 1u);
    EXPECT_EQ(tokens[0].type, TokenType::IDENTIFIER);
    EXPECT_EQ(tokens[0].origin, "myVar");
}

// T8: 공백/탭/개행 무시
TEST(TokenizerTest, T8_SkipsWhitespace) {
    auto types = getTypes("  \t\n  42");
    ASSERT_GE(types.size(), 2u);
    EXPECT_EQ(types[0], TokenType::NUMBER);
    EXPECT_EQ(types[1], TokenType::EOF_TOK);
}

// T9: 복합 표현식 토큰 분리
TEST(TokenizerTest, T9_CompoundExpression) {
    auto types = getTypes("123 + 456");
    ASSERT_GE(types.size(), 4u);
    EXPECT_EQ(types[0], TokenType::NUMBER);
    EXPECT_EQ(types[1], TokenType::PLUS);
    EXPECT_EQ(types[2], TokenType::NUMBER);
    EXPECT_EQ(types[3], TokenType::EOF_TOK);
}

// T10: 미종료 문자열 → 런타임 오류
TEST(TokenizerTest, T10_UnterminatedStringThrows) {
    Tokenizer t("\"unterminated");
    EXPECT_THROW(t.scanTokens(), std::runtime_error);
}

// T11: 알 수 없는 문자 → 런타임 오류
TEST(TokenizerTest, T11_UnknownCharThrows) {
    Tokenizer t("@");
    EXPECT_THROW(t.scanTokens(), std::runtime_error);
}

// T12: 빈 입력 → EOF_TOK 하나만
TEST(TokenizerTest, T12_EmptyInput) {
    auto types = getTypes("");
    ASSERT_EQ(types.size(), 1u);
    EXPECT_EQ(types[0], TokenType::EOF_TOK);
}
