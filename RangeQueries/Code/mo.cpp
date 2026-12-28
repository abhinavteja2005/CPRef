#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const int MAXVAL = 200005;

int a[MAXN];
int freq[MAXVAL];
int distinct;
int ans_arr[MAXN];

void add(int idx) {
    freq[a[idx]]++;
    if (freq[a[idx]] == 1) distinct++;
}

void remove(int idx) {
    freq[a[idx]]--;
    if (freq[a[idx]] == 0) distinct--;
}

struct Query {
    int l, r, idx;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    for (int i = 1; i <= n; i++) cin >> a[i];

    // Coordinate compress if values are large
    // (skipping here — assume values fit in MAXVAL)

    int block = max(1, (int)sqrt(n));

    vector<Query> queries(q);
    for (int i = 0; i < q; i++) {
        cin >> queries[i].l >> queries[i].r;
        queries[i].idx = i;
    }

    // Mo's sorting: by block of l, then zigzag on r
    sort(queries.begin(), queries.end(), [&](const Query& a, const Query& b) {
        int ba = a.l / block, bb = b.l / block;
        if (ba != bb) return ba < bb;
        return (ba & 1) ? (a.r > b.r) : (a.r < b.r); // zigzag
    });

    int curL = 1, curR = 0;
    distinct = 0;
    memset(freq, 0, sizeof(freq));

    for (auto& q : queries) {
        // Expand before shrinking
        while (curR < q.r) add(++curR);
        while (curL > q.l) add(--curL);
        while (curR > q.r) remove(curR--);
        while (curL < q.l) remove(curL++);

        ans_arr[q.idx] = distinct;
    }

    for (int i = 0; i < (int)queries.size(); i++)
        cout << ans_arr[i] << "\n";

    return 0;
}