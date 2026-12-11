// Approach 1: Time: O(N) | Space: O(1)
// Let n be the number of strings, m the maximum string length, and N the total number of original characters.
// Encode — O(n × m): Iterates over n strings, each requiring up to O(m) time for concatenation.
// Decode — O(n × m): Extracts n substrings of maximum length m, skipping already processed characters using i += length.
// O(N + n) is a tighter bound accounting for all characters and encoding metadata.
// O(n + m) is incorrect because every string may contain m characters.

class Solution {
public:
string encode(vector<string>& strs) {
        // Time: O(N) | Space: O(1)
        string encoded = "";
        for(auto &x: strs)
            encoded += to_string(x.length()) + "#" + x;
        return encoded;
    }
    // Time: O(N) | Space: O(N)
    vector<string> decode(string &s) {
        int n = s.length(); string len="";
        vector<string> ans;
        for(int i=0; i<n; ++i){
            if(s[i] != '#') len += s[i];
            else{
                ans.emplace_back(s.substr(i+1, stoi(len)));
                i += stoi(len);
                len.clear();
            }
        }
        return ans;
    }
};
