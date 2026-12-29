#include <catch2/catch_test_macros.hpp>
#include <psl/string/suffix_automaton.hpp>
#include <random>
#include <set>
#include <string>
#include <vector>

TEST_CASE("Suffix automaton known cases", "[string][suffix_automaton]") {
    psl::SuffixAutomaton aaa("aaa");
    REQUIRE(aaa.contains("a"));
    REQUIRE(aaa.contains("aa"));
    REQUIRE(aaa.contains("aaa"));
    REQUIRE_FALSE(aaa.contains("aaaa"));
    REQUIRE_FALSE(aaa.contains("b"));
    REQUIRE(aaa.count_occurrences("aa") == 2);
    REQUIRE(aaa.count_occurrences("a") == 3);
    REQUIRE(aaa.count_occurrences("aaaa") == 0);
    REQUIRE(aaa.count_distinct_substrings() == 3);
    REQUIRE(aaa.contains(""));
    REQUIRE(aaa.count_occurrences("") == 4);

    psl::SuffixAutomaton ababa("ababa");
    REQUIRE(ababa.contains("baba"));
    REQUIRE_FALSE(ababa.contains("ababab"));
    REQUIRE(ababa.count_occurrences("aba") == 2);
    REQUIRE(ababa.count_distinct_substrings() == 9);
    REQUIRE(ababa.longest_common_substring("baba") == 4);
    REQUIRE(ababa.longest_common_substring("xyz") == 0);

    psl::SuffixAutomaton empty("");
    REQUIRE(empty.contains(""));
    REQUIRE_FALSE(empty.contains("a"));
    REQUIRE(empty.count_distinct_substrings() == 0);
    REQUIRE(empty.count_occurrences("") == 1);
    REQUIRE(empty.longest_common_substring("abc") == 0);

    psl::SuffixAutomaton abc("abc");
    REQUIRE(abc.longest_common_substring("xbc") == 2);
    REQUIRE(abc.longest_common_substring("") == 0);
}

TEST_CASE("Suffix automaton matches brute force counts", "[string][suffix_automaton][property]") {
    std::mt19937 rng(778899U);
    for (int iter = 0; iter < 40; ++iter) {
        const int n = iter % 14;
        std::string s;
        for (int i = 0; i < n; ++i)
            s.push_back(static_cast<char>('a' + (rng() % 2)));
        psl::SuffixAutomaton sam(s);
        std::set<std::string> distinct;
        for (int i = 0; i < n; ++i) {
            for (int len = 1; i + len <= n; ++len) {
                distinct.insert(
                    s.substr(static_cast<std::size_t>(i), static_cast<std::size_t>(len)));
            }
        }
        REQUIRE(sam.count_distinct_substrings() == static_cast<long long>(distinct.size()));
        for (const std::string& pattern : distinct) {
            int expected = 0;
            for (int i = 0; i + static_cast<int>(pattern.size()) <= n; ++i) {
                if (s.compare(static_cast<std::size_t>(i), pattern.size(), pattern) == 0)
                    ++expected;
            }
            REQUIRE(sam.count_occurrences(pattern) == expected);
            REQUIRE(sam.contains(pattern));
        }
        std::string other;
        for (int i = 0; i < 8; ++i)
            other.push_back(static_cast<char>('a' + (rng() % 2)));
        int best = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < static_cast<int>(other.size()); ++j) {
                int len = 0;
                while (i + len < n && j + len < static_cast<int>(other.size()) &&
                       s[static_cast<std::size_t>(i + len)] ==
                           other[static_cast<std::size_t>(j + len)]) {
                    ++len;
                }
                best = std::max(best, len);
            }
        }
        REQUIRE(sam.longest_common_substring(other) == best);
    }
}
