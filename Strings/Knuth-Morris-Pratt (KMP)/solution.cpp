#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Alphabet: Lowercase English ('a' - 'z'). Adjust 26 and 'a' offsets in compute_automaton for
  other alphabets.
  - Indexing: kmp(s, t) returns 0-based starting indices where pattern t occurs in text s.
  - Complexity:
      * pi_function: O(|s|)
      * kmp: O(|s| + |t|)
      * freq_prefix: O(|pi|)
      * compute_automaton: O(|s| * 26)
*/

// Computes the prefix function (pi-table) for string s
vector<int> pi_function(string s) {
    int n = s.size();
    vector<int> pi(n);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j])
            j = pi[j - 1];
        if (s[i] == s[j])
            ++j;
        pi[i] = j;
    }
    return pi;
}

// Finds all 0-based starting indices of pattern t in text s
vector<int> kmp(string s, string t) {
    auto pi = pi_function(t);
    int j = 0, n = s.size();
    vector<int> match;
    for (int i = 0; i < n; ++i) {
        while (j > 0 && s[i] != t[j])
            j = pi[j - 1];
        if (s[i] == t[j])
            ++j;
        if (j == (int)t.size()) {
            match.push_back(i - t.size() + 1);
            j = pi[j - 1];
        }
    }
    return match;
}

// Returns frequency of each prefix of length i (1-based) in s
vector<int> freq_prefix(vector<int>& pi) {
    int n = pi.size();
    vector<int> ans(n + 1);
    for (int i = 0; i < n; ++i)
        ++ans[pi[i]];
    for (int i = n - 1; i > 0; --i)
        ans[pi[i - 1]] += ans[i];
    for (int i = 0; i <= n; ++i)
        ++ans[i];
    return ans;
}

// Builds the KMP DFA state transition table for string s
vector<vector<int>> compute_automaton(string s) {
    s += '$';
    int n = (int)s.size();
    vector<vector<int>> aut(n + 1, vector<int>(26));
    auto pi = pi_function(s);
    for (int i = 0; i < n; ++i) {
        for (int c = 0; c < 26; ++c) {
            if (i > 0 && 'a' + c != s[i])
                aut[i][c] = aut[pi[i - 1]][c];
            else
                aut[i][c] = i + ('a' + c == s[i]);
        }
    }
    return aut;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string s, t;
    cin >> s >> t;

    vector<int> matches = kmp(s, t);

    cout << matches.size() << "\n";
    for (int i = 0; i < (int)matches.size(); ++i) {
        cout << matches[i] << (i + 1 == (int)matches.size() ? "" : " ");
    }
    cout << "\n";

    return 0;
}