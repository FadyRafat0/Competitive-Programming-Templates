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

void print(const vector<int>& v) {
    for (int i = 0; i < (int)v.size(); ++i)
        cout << v[i] << (i + 1 == (int)v.size() ? "" : " ");
    cout << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n))
        return 0;

    vector<int> arr(n);
    for (int i = 0; i < n; ++i)
        cin >> arr[i];

    print(nxtGreater(arr));
    print(prvGreater(arr));
    print(nxtSmaller(arr));
    print(prvSmaller(arr));

    return 0;
}