#include <bits/stdc++.h>
using namespace std;

/*
    Problem: Wildcard Pattern Matching
    Time Complexity:
        - Recursion: Exponential
        - Memoization: O(n * m)
        - Tabulation: O(n * m)
        - Space Optimization: O(m)
    
    '?' matches any single character.
    '*' matches any sequence of characters (including empty sequence).
*/

// ----------------- RECURSION -----------------
bool isMatchRec(string &s, string &p, int i, int j) {
    // Base Cases
    if (i < 0 && j < 0) return true;          // both strings exhausted
    if (j < 0 && i >= 0) return false;        // pattern exhausted but s remains
    if (i < 0 && j >= 0) {                    // string exhausted, check if remaining pattern is all '*'
        for (int k = 0; k <= j; k++)
            if (p[k] != '*') return false;
        return true;
    }

    // Match cases
    if (s[i] == p[j] || p[j] == '?')
        return isMatchRec(s, p, i - 1, j - 1);

    if (p[j] == '*')
        return isMatchRec(s, p, i - 1, j) || isMatchRec(s, p, i, j - 1);

    return false;
}

// ----------------- MEMOIZATION -----------------
bool isMatchMemo(string &s, string &p, int i, int j, vector<vector<int>> &dp) {
    if (i < 0 && j < 0) return true;
    if (j < 0 && i >= 0) return false;
    if (i < 0 && j >= 0) {
        for (int k = 0; k <= j; k++)
            if (p[k] != '*') return false;
        return true;
    }

    if (dp[i][j] != -1) return dp[i][j];

    if (s[i] == p[j] || p[j] == '?')
        return dp[i][j] = isMatchMemo(s, p, i - 1, j - 1, dp);

    if (p[j] == '*')
        return dp[i][j] = isMatchMemo(s, p, i - 1, j, dp) || isMatchMemo(s, p, i, j - 1, dp);

    return dp[i][j] = false;
}

// ----------------- TABULATION -----------------
bool isMatchDP(string &s, string &p) {
    int n = s.size(), m = p.size();
    vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));

    dp[0][0] = true;

    // If string is empty, pattern can only match if all '*' so far
    for (int j = 1; j <= m; j++)
        dp[0][j] = (p[j - 1] == '*') && dp[0][j - 1];

    // Fill table
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == p[j - 1] || p[j - 1] == '?')
                dp[i][j] = dp[i - 1][j - 1];
            else if (p[j - 1] == '*')
                dp[i][j] = dp[i - 1][j] || dp[i][j - 1];
            else
                dp[i][j] = false;
        }
    }

    return dp[n][m];
}

// ----------------- SPACE OPTIMIZATION -----------------
bool isMatchDP2(string &s, string &p) {
    int n = s.size(), m = p.size();
    vector<bool> prev(m + 1, false), curr(m + 1, false);

    prev[0] = true;

    for (int j = 1; j <= m; j++)
        prev[j] = (p[j - 1] == '*') && prev[j - 1];

    for (int i = 1; i <= n; i++) {
        curr[0] = false;
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == p[j - 1] || p[j - 1] == '?')
                curr[j] = prev[j - 1];
            else if (p[j - 1] == '*')
                curr[j] = prev[j] || curr[j - 1];
            else
                curr[j] = false;
        }
        prev = curr;
    }

    return prev[m];
}

// ----------------- MAIN -----------------
int main() {
    vector<pair<string, string>> tests = {
        {"aa", "a"},
        {"aa", "*"},
        {"cb", "?a"},
        {"adceb", "*a*b"},
        {"acdcb", "a*c?b"},
        {"", "*"},
        {"", "?"},
        {"abefcdgiescdfimde", "ab*cd?i*de"}
    };

    for (auto &test : tests) {
        string s = test.first;
        string p = test.second;

        vector<vector<int>> dp(s.size(), vector<int>(p.size(), -1));

        cout << "s = \"" << s << "\", p = \"" << p << "\" --> ";
        cout << isMatchRec(s, p, s.size() - 1, p.size() - 1) << " ";
        cout << isMatchMemo(s, p, s.size() - 1, p.size() - 1, dp) << " ";
        cout << isMatchDP(s, p) << " ";
        cout << isMatchDP2(s, p) << endl;
    }

    return 0;
}
