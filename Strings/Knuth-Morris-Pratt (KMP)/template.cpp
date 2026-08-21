#include <bits/stdc++.h>
using namespace std;

/*
  Knuth-Morris-Pratt (KMP) & Prefix Function
  -----------------------------------------
  - pi_function(s): Computes pi[i] = longest proper prefix of s[0..i] that is also a suffix of
  s[0..i].
  - kmp(s, t): Returns all 0-based starting positions of pattern t inside text s in O(|s| + |t|).
  - freq_prefix(pi): Computes the number of occurrences of each prefix of string s within s.
  - compute_automaton(s): Precomputes state transitions on character insertions in O(|s| *
  alphabet_size).
*/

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