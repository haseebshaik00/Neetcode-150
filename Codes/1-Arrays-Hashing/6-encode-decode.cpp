#include <string>
#include <vector>
#include <cstddef>

using namespace std;

/* Concept 2: Encode and Decode Strings
 * ENCODE AND DECODE STRINGS — REVISION NOTES
 *
 * n = number of strings
 * k = length of the current string
 * m = maximum length of any individual string
 * N = total number of payload characters (sum of all string lengths)
 * L = encoded string length, including prefixes and delimiters
 *
 * Example: {"hello", "world", "", "abc"}
 * Encoded: "5#hello5#world0#3#abc"
 * N = 13, n = 4, L = 21.
 * L = Theta(N + n), because each prefix and delimiter has at least
 * constant length and the digit count is O(k + 1).
 *
 * All implementations assume valid encoded input. The int/stoi versions
 * also assume lengths and indices fit in int. Space analysis excludes
 * input and output storage, including conventional output-buffer growth,
 * but includes an extra input copy when an lvalue is passed by value.
 */

// ================================================================
// 1. ORIGINAL SOLUTION
// ================================================================

class OriginalSolution {
public:
    // Time: O(N + n) amortized | Auxiliary space: O(m + 1)
    string encode(vector<string>& strs) {
        string encoded;
        for (auto &x : strs)
            encoded += to_string(x.length()) + '#' + x;
        return encoded;
    }

    // Time: O(N + n) amortized | Auxiliary space: O(N + n)
    // The space bound assumes an lvalue input is copied into s.
    vector<string> decode(string s) {
        vector<string> ans;
        string len;
        for (int i = 0; i < s.length(); ++i) {
            if (s[i] == '#') {
                int length = stoi(len);
                ans.push_back(s.substr(i + 1, length));
                i += length;
                len = "";
            } else {
                len += s[i];
            }
        }
        return ans;
    }
};

/*
 * ENCODE — OPERATION-BY-OPERATION TIME COMPLEXITY
 *
 * encoded += to_string(x.length()) + '#' + x;
 *
 * x.length()               : O(1) — length is stored internally.
 * to_string(x.length())    : O(log(k + 1) + 1) — converts length to digits.
 * Concatenating '#'        : O(log(k + 1) + 1) worst case for this append;
 *                            O(1) if no reallocation is needed.
 * Concatenating x          : O(k + log(k + 1) + 1) worst case — copies
 *                            k new characters and potentially the prefix.
 * Appending to encoded     : O(k + 1) amortized contribution across all
 *                            appends, assuming geometric capacity growth.
 *
 * WHY IS to_string() LOGARITHMIC?
 * A positive integer k has floor(log10(k)) + 1 decimal digits.
 * Examples: 0 -> "0", 9 -> "9", 99 -> "99", 999 -> "999".
 * Conceptually, conversion can repeatedly extract the last digit using
 * k % 10, then divide k by 10 until zero. Each step removes one digit.
 * O(log(k + 1) + 1) also handles k = 0, which needs one digit.
 * Fixed-width C++ integers have bounded digit counts (at most 20 for
 * a 64-bit unsigned integer), so this can also be modeled as O(1).
 *
 * WHAT DOES AMORTIZED O(1) MEAN?
 * Amortized cost spreads occasional expensive operations across an
 * entire sequence; it does not assume a probability distribution.
 * Suppose a string/vector doubles its capacity whenever it is full:
 *
 * Insertion:  1  2  3  4  5  6  7  8
 * Capacity:   1  2  4  4  8  8  8  8
 * Cost:       1  2  3  1  5  1  1  1
 * Total cost = 15; average across these 8 operations = 15/8 = 1.875.
 * For q appends, geometric growth costs O(q) in total, so amortized
 * cost per append = O(q)/q = O(1).
 * A single append may still cost O(current length) on reallocation.
 * In the original encode expression, '#' is appended to a NEW temporary
 * string each iteration. Do not assume each such append is amortized
 * O(1) in isolation; the prefix-copy worst case above is sufficient.
 *
 * WHY DOES CONCATENATING x COST O(k + log(k + 1) + 1)?
 * For k = 100, the temporary prefix is "100#" (4 characters).
 * Appending x adds 100 characters. If reallocation occurs, the four
 * existing characters may also be copied; otherwise only x is copied.
 * Result length = 104. In general, the prefix and delimiter are
 * O(log(k + 1) + 1), so the bound simplifies to O(k + 1).
 *
 * DERIVING THE OVERALL TIME COMPLEXITY
 * Per string, including the amortized output-append contribution:
 * T(k) = O(1) + O(log(k + 1) + 1) + O(log(k + 1) + 1)
 *        + O(k + log(k + 1) + 1) + O(k + 1)
 *      = O(2k + 3log(k + 1) + 5)
 *      = O(k + 1).
 * Across all strings:
 * T = O((k1 + 1) + (k2 + 1) + ... + (kn + 1))
 *   = O((k1 + k2 + ... + kn) + n)
 *   = O(N + n).
 * Example lengths 5, 5, 0, 3: N = 13 and n = 4; N + n = 17
 * illustrates the scaling, not an exact count of operations.
 * Why not just O(N)? {"", "", "", ""} has N = 0 but the encoder
 * still visits four strings and produces "0#0#0#0#".
 *
 * ENCODE — SPACE COMPLEXITY
 * encoded is the output, requiring O(N + n) space.
 * auto &x is a reference, so it does not copy the current string.
 * The chained concatenation creates an intermediate string containing
 * the entire payload plus prefix and delimiter: O(m + 1) auxiliary.
 *
 * DECODE — TIME COMPLEXITY