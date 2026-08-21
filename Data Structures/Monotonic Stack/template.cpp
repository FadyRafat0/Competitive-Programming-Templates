#include <bits/stdc++.h>
using namespace std;

// 0->Based
// Default: n
// Returns: nearest element to the RIGHT strictly GREATER than me (arr[j] > arr[i])
// For (>=): change `>` to `>=`
vector<int> nxtGreater(vector<int>& arr) {
    int n = arr.size();
    vector<int> res(n, n);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && arr[i] > arr[st.top()])
            res[st.top()] = i, st.pop();
        st.push(i);
    }
    return res;
}

// 0->Based
// Default: -1
// Returns: nearest element to the LEFT strictly GREATER than me (arr[j] > arr[i])
// For (>=): change `<=` to `<`
vector<int> prvGreater(vector<int>& arr) {
    int n = arr.size();
    vector<int> res(n, -1);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && arr[st.top()] <= arr[i])
            st.pop();
        if (!st.empty())
            res[i] = st.top();
        st.push(i);
    }
    return res;
}

// 0->Based
// Default: n
// Returns: nearest element to the RIGHT strictly LESS than me (arr[j] < arr[i])
// For (<=): change `<` to `<=`
vector<int> nxtSmaller(vector<int>& arr) {
    int n = arr.size();
    vector<int> res(n, n);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && arr[i] < arr[st.top()])
            res[st.top()] = i, st.pop();
        st.push(i);
    }
    return res;
}

// 0->Based
// Default: -1
// Returns: nearest element to the LEFT strictly LESS than me (arr[j] < arr[i])
// For (<=): change `>=` to `>`
vector<int> prvSmaller(vector<int>& arr) {
    int n = arr.size();
    vector<int> res(n, -1);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && arr[st.top()] >= arr[i])
            st.pop();
        if (!st.empty())
            res[i] = st.top();
        st.push(i);
    }
    return res;
}