// [TDD-GREEN] Prompt Shell 구현 — 통합 테스트 I1~I6 통과
#include "tokenizer.h"
#include "parser.h"
#include "checker.h"
#include "executor.h"
#include <iostream>
#include <stdexcept>

void run(const std::string& source) {
    try {
        Tokenizer tokenizer(source);
        auto tokens = tokenizer.scanTokens();

        Parser parser(tokens);
        auto stmts = parser.parse();

        CheckerUnit checker;
        checker.check(stmts);

        ExecutorUnit executor;
        executor.execute(stmts);
    } catch (const std::exception& e) {
        std::cerr << "에러: " << e.what() << "\n";
    }
}

int main() {
    std::cout << "=== CodeFab Interpreter REPL ===\n";
    std::cout << "코드를 입력하세요 (종료: 'exit')\n";

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        if (line == "exit") break;
        if (!line.empty()) run(line);
    }
    return 0;
}
