class Solution {
public:
  // Approach 1: Time: O(26*n) | Space: O(1)
  int characterReplacement(string s, int k) {
    int freq[26] = {0}, i = 0, j = 0, n = s.length(), ans = 0;
    for (; j < n; ++j) {
      ++freq[s[j] - 'A'];
      while ((j - i + 1) - (*max_element(freq, freq + 26)) > k)
        --freq[s[i++] - 'A'];
      ans = max(ans, j - i + 1);
    }
    return ans;
  }

  // Approach 2: Time: O(n) | Space: O(1)
  // here maxF being stale is a controlled optimization: maxF can be stale
  // because it may keep an invalid window temporarily, but it will not allow a
  // larger wrong answer. But freq[] being wrong/outdates breaks the logic. maxF
  // being stale is a controlled optimization:
  // It may retain an invalid window, but once stale, it cannot
  // produce a larger answer until a genuinely higher character
  // frequency is discovered.
  //
  // freq[] must always represent the actual frequencies in the
  // current window. Otherwise, maxF can increase artificially,
  // allowing an incorrect larger window to be recorded.
  //
  // maxF can be historically accurate, but freq[] must be
  // currently accurate.
  //
  // Time Complexity: O(n)
  // Auxiliary Space Complexity: O(1) -- fixed 26-character array.
  int characterReplacement(string s, int k) {
    int freq[26] = {0}, i = 0, ans = 0, maxF = 0;
    for (int j = 0; j < s.length(); ++j) {
      maxF = max(maxF, ++freq[s[j] - 'A']);
      while ((j - i + 1) - maxF > k)
        --freq[s[i++] - 'A'];
      ans = max(ans, j - i + 1);
    }
    return ans;
  }
};