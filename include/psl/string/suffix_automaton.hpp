#pragma once

/**
 * @file suffix_automaton.hpp
 * @brief Suffix Automaton for substring membership, occurrence counting and distinct substring
 * counts.
 */

#include <algorithm>
#include <cstddef>
#include <map>
#include <string>
#include <vector>

namespace psl {

/**
 * @class SuffixAutomaton
 * @brief Builds a suffix automaton for a string in O(n log |Σ|) time using ordered transitions.
 */
class SuffixAutomaton {
  public:
    /**
     * @brief Builds the suffix automaton of s.
     * @param s Input string.
     * @complexity O(n log |Σ|) time and O(n) states.
     */
    explicit SuffixAutomaton(const std::string& s) : length_(s.size()) {
        states_.reserve(2 * s.size() + 1);
        states_.push_back(State{});
        states_[0].link = -1;
        for (char c : s) {
            extend(c);
        }
        propagate_occurrences();
    }

    /**
     * @brief Checks whether pattern is a substring of the built string.
     * @complexity O(|pattern| log |Σ|)
     */
    [[nodiscard]] bool contains(const std::string& pattern) const { return walk(pattern) != -1; }

    /**
     * @brief Counts (possibly overlapping) occurrences of pattern in the built string.
     * @return Number of occurrences, or 0 if absent. For the empty pattern, returns n + 1.
     * @complexity O(|pattern| log |Σ|)
     */
    [[nodiscard]] int count_occurrences(const std::string& pattern) const {
        if (pattern.empty()) {
            return static_cast<int>(length_ + 1);
        }
        const int state = walk(pattern);
        if (state == -1) {
            return 0;
        }
        return states_[static_cast<std::size_t>(state)].occurrences;
    }

    /**
     * @brief Counts distinct non-empty substrings.
     * @complexity O(number of states)
     */
    [[nodiscard]] long long count_distinct_substrings() const {
        long long total = 0;
        for (std::size_t i = 1; i < states_.size(); ++i) {
            const int link = states_[i].link;
            total += static_cast<long long>(states_[i].len -
                                            states_[static_cast<std::size_t>(link)].len);
        }
        return total;
    }

    /**
     * @brief Returns the length of the longest common substring with other.
     * @complexity O(|other| log |Σ|)
     */
    [[nodiscard]] int longest_common_substring(const std::string& other) const {
        int state = 0;
        int current_length = 0;
        int best = 0;
        for (char c : other) {
            while (state != 0 && states_[static_cast<std::size_t>(state)].next.find(c) ==
                                     states_[static_cast<std::size_t>(state)].next.end()) {
                state = states_[static_cast<std::size_t>(state)].link;
                current_length = states_[static_cast<std::size_t>(state)].len;
            }
            const auto it = states_[static_cast<std::size_t>(state)].next.find(c);
            if (it != states_[static_cast<std::size_t>(state)].next.end()) {
                state = it->second;
                ++current_length;
            } else {
                state = 0;
                current_length = 0;
            }
            best = std::max(best, current_length);
        }
        return best;
    }

  private:
    struct State {
        int len{0};
        int link{-1};
        std::map<char, int> next;
        int occurrences{0};
    };

    void extend(char c) {
        const int cur = static_cast<int>(states_.size());
        states_.push_back(State{});
        states_[static_cast<std::size_t>(cur)].len =
            states_[static_cast<std::size_t>(last_)].len + 1;
        states_[static_cast<std::size_t>(cur)].occurrences = 1;

        int p = last_;
        while (p != -1 && states_[static_cast<std::size_t>(p)].next.find(c) ==
                              states_[static_cast<std::size_t>(p)].next.end()) {
            states_[static_cast<std::size_t>(p)].next[c] = cur;
            p = states_[static_cast<std::size_t>(p)].link;
        }
        if (p == -1) {
            states_[static_cast<std::size_t>(cur)].link = 0;
        } else {
            const int q = states_[static_cast<std::size_t>(p)].next.at(c);
            if (states_[static_cast<std::size_t>(p)].len + 1 ==
                states_[static_cast<std::size_t>(q)].len) {
                states_[static_cast<std::size_t>(cur)].link = q;
            } else {
                const int clone = static_cast<int>(states_.size());
                states_.push_back(states_[static_cast<std::size_t>(q)]);
                states_[static_cast<std::size_t>(clone)].len =
                    states_[static_cast<std::size_t>(p)].len + 1;
                states_[static_cast<std::size_t>(clone)].occurrences = 0;
                while (p != -1) {
                    auto it = states_[static_cast<std::size_t>(p)].next.find(c);
                    if (it == states_[static_cast<std::size_t>(p)].next.end() || it->second != q) {
                        break;
                    }
                    it->second = clone;
                    p = states_[static_cast<std::size_t>(p)].link;
                }
                states_[static_cast<std::size_t>(q)].link = clone;
                states_[static_cast<std::size_t>(cur)].link = clone;
            }
        }
        last_ = cur;
    }

    void propagate_occurrences() {
        const int n = static_cast<int>(length_);
        const int states_count = static_cast<int>(states_.size());
        std::vector<int> count(static_cast<std::size_t>(n + 1), 0);
        for (const State& state : states_) {
            ++count[static_cast<std::size_t>(state.len)];
        }
        for (int i = 1; i <= n; ++i) {
            count[static_cast<std::size_t>(i)] += count[static_cast<std::size_t>(i - 1)];
        }
        std::vector<int> order(static_cast<std::size_t>(states_count), 0);
        for (int i = states_count - 1; i >= 0; --i) {
            order[static_cast<std::size_t>(
                --count[static_cast<std::size_t>(states_[static_cast<std::size_t>(i)].len)])] = i;
        }
        for (int i = states_count - 1; i > 0; --i) {
            const int v = order[static_cast<std::size_t>(i)];
            const int link = states_[static_cast<std::size_t>(v)].link;
            if (link >= 0) {
                states_[static_cast<std::size_t>(link)].occurrences +=
                    states_[static_cast<std::size_t>(v)].occurrences;
            }
        }
    }

    [[nodiscard]] int walk(const std::string& pattern) const {
        int state = 0;
        for (char c : pattern) {
            const auto it = states_[static_cast<std::size_t>(state)].next.find(c);
            if (it == states_[static_cast<std::size_t>(state)].next.end()) {
                return -1;
            }
            state = it->second;
        }
        return state;
    }

    std::vector<State> states_;
    int last_{0};
    std::size_t length_{0};
};

} // namespace psl
