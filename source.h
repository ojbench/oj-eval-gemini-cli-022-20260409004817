#include <bits/stdc++.h>

using namespace std;

const int N = 1e4 + 10;
const int mul = 233, Mod = 998244353;

int query(int x, int y, int z);

int A[N];

int guess(int n, int Taskid) {
    memset(A, 0, sizeof A);

    vector<int> p(n);
    for (int i = 0; i < n; i++) p[i] = i + 1;
    
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    shuffle(p.begin(), p.end(), rng);

    auto get_q = [&](int a, int b, int c) {
        return query(a, b, c);
    };

    map<vector<int>, int> memo;
    auto ask = [&](int a, int b, int c) {
        vector<int> v = {a, b, c};
        sort(v.begin(), v.end());
        if (memo.count(v)) return memo[v];
        return memo[v] = get_q(v[0], v[1], v[2]);
    };

    if (n == 5) {
        vector<int> s = {1, 2, 3, 4, 5};
        do {
            long long sum1 = ask(s[0], s[1], s[2]);
            long long sum2 = ask(s[0], s[2], s[4]);
            long long sum3 = ask(s[2], s[3], s[4]);
            if ((sum1 + sum2 - sum3) % 2 != 0) continue;
            long long a1 = (sum1 + sum2 - sum3) / 2;
            if (a1 <= 0) continue;
            long long a3 = ask(s[0], s[1], s[2]) - a1;
            long long a4 = ask(s[0], s[1], s[3]) - a1;
            long long a5 = ask(s[0], s[1], s[4]) - a1;
            long long a2 = ask(s[1], s[2], s[3]) - a4;
            
            if (!(a1 < a2 && a2 < a3 && a3 < a4 && a4 < a5)) continue;
            
            A[s[0]] = a1; A[s[1]] = a2; A[s[2]] = a3; A[s[3]] = a4; A[s[4]] = a5;
            
            bool ok = true;
            for (int i=0; i<5 && ok; ++i) {
                for (int j=i+1; j<5 && ok; ++j) {
                    for (int k=j+1; k<5 && ok; ++k) {
                        long long mx = max({A[s[i]], A[s[j]], A[s[k]]});
                        long long mn = min({A[s[i]], A[s[j]], A[s[k]]});
                        if (ask(s[i], s[j], s[k]) != mx + mn) ok = false;
                    }
                }
            }
            if (ok) break;
        } while (next_permutation(s.begin(), s.end()));
        
        int ret = 0;
        for (int i = n; i; i--) ret = 1ll * (ret + A[i]) * mul % Mod;
        return ret;
    }

    vector<int> first5;
    for (int i = 0; i < 5; i++) first5.push_back(p[i]);
    
    vector<int> s = {0, 1, 2, 3, 4};
    do {
        long long sum1 = ask(first5[s[0]], first5[s[1]], first5[s[2]]);
        long long sum2 = ask(first5[s[0]], first5[s[2]], first5[s[4]]);
        long long sum3 = ask(first5[s[2]], first5[s[3]], first5[s[4]]);
        if ((sum1 + sum2 - sum3) % 2 != 0) continue;
        long long a1 = (sum1 + sum2 - sum3) / 2;
        if (a1 <= 0) continue;
        long long a3 = ask(first5[s[0]], first5[s[1]], first5[s[2]]) - a1;
        long long a4 = ask(first5[s[0]], first5[s[1]], first5[s[3]]) - a1;
        long long a5 = ask(first5[s[0]], first5[s[1]], first5[s[4]]) - a1;
        long long a2 = ask(first5[s[1]], first5[s[2]], first5[s[3]]) - a4;
        
        if (!(a1 < a2 && a2 < a3 && a3 < a4 && a4 < a5)) continue;
        
        A[first5[s[0]]] = a1; 
        A[first5[s[1]]] = a2; 
        A[first5[s[2]]] = a3; 
        A[first5[s[3]]] = a4; 
        A[first5[s[4]]] = a5;
        
        bool ok = true;
        for (int i=0; i<5 && ok; ++i) {
            for (int j=i+1; j<5 && ok; ++j) {
                for (int k=j+1; k<5 && ok; ++k) {
                    long long mx = max({A[first5[s[i]]], A[first5[s[j]]], A[first5[s[k]]]});
                    long long mn = min({A[first5[s[i]]], A[first5[s[j]]], A[first5[s[k]]]});
                    if (ask(first5[s[i]], first5[s[j]], first5[s[k]]) != mx + mn) ok = false;
                }
            }
        }
        if (ok) break;
    } while (next_permutation(s.begin(), s.end()));

    int m1 = first5[s[0]];
    int m2 = first5[s[1]];
    int M = first5[s[4]];

    for (int k = 5; k < n; k++) {
        int i = p[k];
        long long q = ask(m1, m2, i);
        if (q > A[m1] + A[m2]) {
            A[i] = q - A[m1];
            if (A[i] > A[M]) {
                M = i;
            }
        } else {
            long long q2 = ask(i, m2, M);
            A[i] = q2 - A[M];
            if (A[i] < A[m1]) {
                m2 = m1;
                m1 = i;
            } else {
                m2 = i;
            }
        }
    }

    int ret = 0;
    for (int i = n; i; i--) ret = 1ll * (ret + A[i]) * mul % Mod;
    return ret;
}
