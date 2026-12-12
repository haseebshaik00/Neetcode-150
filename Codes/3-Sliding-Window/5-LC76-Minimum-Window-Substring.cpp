// Final Approach: Neetcode Solution: Time: O(n + m) | Space: O(1)
// A[]  = Required character frequencies from t.
// B[]  = Current window character frequencies from s.
// need = Number of distinct characters required.
// have = Number of distinct characters whose required
//        frequencies are fully satisfied.

// Count distinct requirements when A[x-'A'] becomes 1.

// Expand until have == need.
// Shrink while have == need.
// Record the minimum valid window before each removal.

// Increment have when B[in] == A[in] (requirement satisfied).
// Decrement have when B[out] < A[out] (requirement unsatisfied).
// Surplus character occurrences do not affect have.

// Time Complexity: O(n + m) — deterministic worst case.
// Auxiliary Space Complexity: O(1) — two fixed-size arrays of 64 integers.

// n = s.length(), m = t.length().
// Initializing required frequencies takes O(m).
// Both pointers i and j move forward at most n times.
// Frequency array operations take deterministic O(1) time.
// Unlike unordered_map, there is no hashing or collision overhead.

// A[64] and B[64] are sufficient for uppercase and lowercase
// English letters under ASCII encoding:
// 'A'-'A' = 0,  'Z'-'A' = 25
// 'a'-'A' = 32, 'z'-'A' = 57

// Auxiliary space excludes input string copies and output substring.
// Passing strings by value may incur O(n + m) additional copy space.

    string minWindow(string s, string t) {
        int n=s.length(), m=t.length(), need=0, have=0, i=0, left=-1, right=-1, bestLen=INT_MAX, A[64]={0}, B[64]={0};
        if(n < m) return "";
        for(auto &x:t) 
        // Count distinct requirements
            if(++A[x-'A'] == 1) ++need;
        for(int j=0; j<n; ++j){
            int in = s[j]-'A'; ++B[in];
            // Expansion: requirement becomes satisfied
            if(A[in] && B[in] == A[in]) ++have;
            while(have == need){
                if(j-i+1 < bestLen){
                    left = i; right=j;
                    bestLen = right-left+1;
                }
                int out = s[i]-'A'; --B[out];
                // Shrinking: requirement becomes unsatisfied
                if(A[out] && B[out] < A[out]) --have;
                ++i;
            }
        }
        return bestLen == INT_MAX ? "" : s.substr(left, bestLen);
    }


// Apporach 1 : Time: O(64m)
class Solution {
public:
    bool checkEqual(int A[], int B[]){
        for(int i=0; i<64; ++i)
            if(A[i] < B[i]) return false;
        return true;
    }
    // Time: O(m) | Space: O(1)
    string minWindow(string s, string t) {
        int m=s.length(), n=t.length(), A[64]={0}, B[64]={0}, i=0, ans=1e9, start=0;
        if(n>m) return "";
        for(auto &x: t) B[x-'A']++;
        for(int j=0; j<m; ++j){
            A[s[j]-'A']++;
            while(checkEqual(A, B)){
                if(ans > j-i+1){
                    start = i;
                    ans = j-i+1;
                }
                --A[s[i]-'A']; ++i;
            }
        }
        return ((ans == 1e9) ? "" : s.substr(start, ans));
    }
};

// Apporach 1 : Time: O(m)
class Solution {
public:
    string minWindow(string s, string t) {
        int n=s.length(), m=t.length(), A[128]={0}, B[128]={0};
        if(m>n) return "";
        for(auto &c: t) B[c]++;
        int start=0, minLen=INT_MAX, left=0, count=0;
        for(int right=0; right<n; right++){
            char c = s[right];
            A[c]++;
            // A[c]<=B[c] -- increase count only when the window has all the 
            // chars are available!
            if(B[c]>0 && A[c]<=B[c]) count++;
            while(count == m){
                char d = s[left];
                if(right-left+1 < minLen){
                    minLen = right-left+1;
                    start = left;
                }
                // A[d]<=B[d] -- remove redundant chars from left of the window but 
                // dont decrease the count as they are extra!
                if(B[d]>0 && A[d]<=B[d]) count--;
                A[d]--;
                left++;
            }
        }
        return (minLen==INT_MAX) ? "" : s.substr(start, minLen);
    }
};

//Final 2: O(M+N)
string minWindow(string s, string t) {
    int n=s.length(), missing = t.length(), start=0, bestLen=INT_MAX, need[128]={0}, l=0;
    for(auto &x: t) ++need[x];
    for(int r=0; r<n; ++r){
        if(need[s[r]] > 0) --missing;
        --need[s[r]];
        while(!missing){
            if((r-l+1) < bestLen){
                start = l;
                bestLen = r-l+1;
            }
            if(need[s[l]] >= 0) ++missing;
            ++need[s[l]];
            ++l;
        }
    }
    return bestLen == INT_MAX ? "" : s.substr(start, bestLen);
}