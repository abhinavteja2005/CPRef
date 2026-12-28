// ================================================================
//  ORDERED SET — COMPLETE QUERY REFERENCE
//  Two implementations side by side:
//    1. PBDS (GNU extension, 3-line setup, ICPC/Codeforces ready)
//    2. AVL Tree (portable, works on any compiler)
//  Both support the SAME interface. Pick one per problem.
// ================================================================

#include <bits/stdc++.h>

// ===================== PBDS INCLUDES =====================
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

// ===================== PBDS TYPEDEFS =====================

// Ordered Set (no duplicates, like std::set + superpowers)
typedef tree<int, null_type, less<int>, rb_tree_tag,
             tree_order_statistics_node_update> ordered_set;

// Ordered Multiset (allows duplicates via pair trick)
//   - Second element is a unique ID to break ties
//   - All operations work on the pair, so wrap carefully
typedef tree<pair<int,int>, null_type, less<pair<int,int>>, rb_tree_tag,
             tree_order_statistics_node_update> ordered_multiset;


// ================================================================
//                 AVL ORDER-STATISTICS TREE
//   - Portable, no GCC dependency
//   - Supports duplicates natively
//   - Extendable: add sum/min/max fields to Node + maintain in pull()
// ================================================================

struct AVL {
    struct Node {
        int key, height, size;
        int left, right;
    };

    vector<Node> nodes;
    int root;

    AVL() : root(-1) {
        nodes.reserve(200005);
    }

    int new_node(int key) {
        nodes.push_back({key, 1, 1, -1, -1});
        return (int)nodes.size() - 1;
    }

    int ht(int v) { return v == -1 ? 0 : nodes[v].height; }
    int sz(int v) { return v == -1 ? 0 : nodes[v].size; }

    void pull(int v) {
        if (v == -1) return;
        nodes[v].height = 1 + max(ht(nodes[v].left), ht(nodes[v].right));
        nodes[v].size = 1 + sz(nodes[v].left) + sz(nodes[v].right);
    }

    int bal(int v) { return v == -1 ? 0 : ht(nodes[v].left) - ht(nodes[v].right); }

    int rot_right(int y) {
        int x = nodes[y].left;
        nodes[y].left = nodes[x].right;
        nodes[x].right = y;
        pull(y); pull(x);
        return x;
    }

    int rot_left(int x) {
        int y = nodes[x].right;
        nodes[x].right = nodes[y].left;
        nodes[y].left = x;
        pull(x); pull(y);
        return y;
    }

    int fix(int v) {
        pull(v);
        int b = bal(v);
        if (b > 1) {
            if (bal(nodes[v].left) < 0)
                nodes[v].left = rot_left(nodes[v].left);
            return rot_right(v);
        }
        if (b < -1) {
            if (bal(nodes[v].right) > 0)
                nodes[v].right = rot_right(nodes[v].right);
            return rot_left(v);
        }
        return v;
    }

    int _insert(int v, int key) {
        if (v == -1) return new_node(key);
        if (key <= nodes[v].key)         // <= allows duplicates
            nodes[v].left = _insert(nodes[v].left, key);
        else
            nodes[v].right = _insert(nodes[v].right, key);
        return fix(v);
    }

    int _erase(int v, int key) {
        if (v == -1) return -1;
        if (key < nodes[v].key)
            nodes[v].left = _erase(nodes[v].left, key);
        else if (key > nodes[v].key)
            nodes[v].right = _erase(nodes[v].right, key);
        else {
            if (nodes[v].left == -1) return nodes[v].right;
            if (nodes[v].right == -1) return nodes[v].left;
            int succ = nodes[v].right;
            while (nodes[succ].left != -1) succ = nodes[succ].left;
            nodes[v].key = nodes[succ].key;
            nodes[v].right = _erase(nodes[v].right, nodes[succ].key);
        }
        return fix(v);
    }

    int _find_by_order(int v, int k) {
        int ls = sz(nodes[v].left);
        if (k < ls) return _find_by_order(nodes[v].left, k);
        if (k == ls) return nodes[v].key;
        return _find_by_order(nodes[v].right, k - ls - 1);
    }

    int _order_of_key(int v, int key) {
        if (v == -1) return 0;
        if (key <= nodes[v].key)
            return _order_of_key(nodes[v].left, key);
        return 1 + sz(nodes[v].left) + _order_of_key(nodes[v].right, key);
    }

    bool _contains(int v, int key) {
        if (v == -1) return false;
        if (key == nodes[v].key) return true;
        if (key < nodes[v].key) return _contains(nodes[v].left, key);
        return _contains(nodes[v].right, key);
    }

    // =================== PUBLIC INTERFACE ===================
    // Matches pbds ordered_set API as closely as possible

    void insert(int key)        { root = _insert(root, key); }
    void erase(int key)         { root = _erase(root, key); }         // removes one occurrence
    int find_by_order(int k)    { return _find_by_order(root, k); }   // 0-indexed kth smallest
    int order_of_key(int key)   { return _order_of_key(root, key); }  // count of elements < key
    int size()                  { return sz(root); }
    bool empty()                { return root == -1; }
    bool contains(int key)      { return _contains(root, key); }
};


// ================================================================
//     ALL QUERIES DEMONSTRATED — PBDS & AVL SIDE BY SIDE
// ================================================================

void demo_pbds() {
    cout << "========== PBDS ORDERED SET ==========\n\n";

    ordered_set os;

    // ---- INSERT ----
    os.insert(5);
    os.insert(3);
    os.insert(8);
    os.insert(1);
    os.insert(6);
    // os = {1, 3, 5, 6, 8}
    cout << "After insert 5,3,8,1,6:\n";
    cout << "Contents: "; for (auto x : os) cout << x << " "; cout << "\n";
    cout << "Size: " << os.size() << "\n\n";

    // ---- FIND (by value) ----
    cout << "find(5) exists? " << (os.find(5) != os.end()) << "\n";
    cout << "find(4) exists? " << (os.find(4) != os.end()) << "\n\n";

    // ---- SUPERPOWER 1: find_by_order(k) — kth smallest, 0-indexed ----
    //   {1, 3, 5, 6, 8}
    //    0  1  2  3  4
    cout << "find_by_order(0) = " << *os.find_by_order(0) << "  (smallest)\n";
    cout << "find_by_order(2) = " << *os.find_by_order(2) << "  (3rd smallest)\n";
    cout << "find_by_order(4) = " << *os.find_by_order(4) << "  (5th smallest = largest)\n\n";

    // ---- SUPERPOWER 2: order_of_key(x) — count of elements STRICTLY < x ----
    cout << "order_of_key(1) = " << os.order_of_key(1) << "  (nothing < 1)\n";
    cout << "order_of_key(5) = " << os.order_of_key(5) << "  (1,3 < 5)\n";
    cout << "order_of_key(4) = " << os.order_of_key(4) << "  (1,3 < 4, even though 4 not in set)\n";
    cout << "order_of_key(9) = " << os.order_of_key(9) << "  (all 5 elements < 9)\n\n";

    // ---- DERIVED: count elements <= x ----
    int x = 6;
    cout << "count <= " << x << ": " << os.order_of_key(x + 1) << "\n";

    // ---- DERIVED: count elements > x ----
    cout << "count > " << x << ": " << (int)os.size() - os.order_of_key(x + 1) << "\n";

    // ---- DERIVED: count elements in [lo, hi] ----
    int lo = 3, hi = 6;
    cout << "count in [" << lo << "," << hi << "]: "
         << os.order_of_key(hi + 1) - os.order_of_key(lo) << "\n";

    // ---- DERIVED: rank of element (1-indexed) ----
    cout << "rank of 5: " << os.order_of_key(5) + 1 << "\n";

    // ---- DERIVED: kth smallest (1-indexed) ----
    int k = 3;
    cout << k << "th smallest: " << *os.find_by_order(k - 1) << "\n";

    // ---- DERIVED: kth largest (1-indexed) ----
    cout << k << "th largest: " << *os.find_by_order(os.size() - k) << "\n\n";

    // ---- LOWER_BOUND / UPPER_BOUND ----
    cout << "lower_bound(5) = " << *os.lower_bound(5) << "  (first >= 5)\n";
    cout << "upper_bound(5) = " << *os.upper_bound(5) << "  (first > 5)\n\n";

    // ---- ERASE ----
    os.erase(5);
    cout << "After erase(5): "; for (auto x : os) cout << x << " "; cout << "\n";
    os.erase(os.find(8));  // erase by iterator
    cout << "After erase(iterator to 8): "; for (auto x : os) cout << x << " "; cout << "\n\n";

    // ---- MIN / MAX ----
    cout << "Min: " << *os.begin() << "\n";
    cout << "Max: " << *os.rbegin() << "\n\n";

    // ================================================================
    //       PBDS ORDERED MULTISET (duplicates allowed)
    // ================================================================
    cout << "---- PBDS MULTISET (duplicates) ----\n";
    ordered_multiset oms;
    int uid = 0;

    // Insert — always pair with unique ID
    oms.insert({5, uid++});   // {5,0}
    oms.insert({3, uid++});   // {3,1}
    oms.insert({5, uid++});   // {5,2} — duplicate 5 allowed!
    oms.insert({3, uid++});   // {3,3}
    oms.insert({8, uid++});   // {8,4}
    // sorted: {3,1}, {3,3}, {5,0}, {5,2}, {8,4}

    cout << "Size: " << oms.size() << "\n";

    // order_of_key — count elements with value < x
    //   use {x, 0} since {x, 0} is smallest pair with first = x
    cout << "count < 5: " << oms.order_of_key({5, 0}) << "\n";      // 2 (two 3s)

    // count elements with value <= x
    //   use {x, INT_MAX} since all {x, *} < {x, INT_MAX}
    cout << "count <= 5: " << oms.order_of_key({5, INT_MAX}) << "\n"; // 4

    // count elements with value == x
    cout << "count == 5: "
         << oms.order_of_key({5, INT_MAX}) - oms.order_of_key({5, 0}) << "\n"; // 2

    // find_by_order — still 0-indexed
    cout << "0th smallest: " << oms.find_by_order(0)->first << "\n";   // 3
    cout << "2nd smallest: " << oms.find_by_order(2)->first << "\n";   // 5

    // Erase one occurrence of value 5
    auto it = oms.lower_bound({5, 0});
    if (it != oms.end() && it->first == 5) oms.erase(it);
    cout << "After erasing one 5, size: " << oms.size() << "\n\n";
}


void demo_avl() {
    cout << "========== AVL ORDER-STATISTICS TREE ==========\n\n";

    AVL avl;

    // ---- INSERT (supports duplicates natively) ----
    avl.insert(5);
    avl.insert(3);
    avl.insert(8);
    avl.insert(1);
    avl.insert(6);
    // {1, 3, 5, 6, 8}
    cout << "After insert 5,3,8,1,6:\n";
    cout << "Size: " << avl.size() << "\n\n";

    // ---- CONTAINS ----
    cout << "contains(5)? " << avl.contains(5) << "\n";
    cout << "contains(4)? " << avl.contains(4) << "\n\n";

    // ---- find_by_order(k) — kth smallest, 0-indexed ----
    cout << "find_by_order(0) = " << avl.find_by_order(0) << "  (smallest)\n";
    cout << "find_by_order(2) = " << avl.find_by_order(2) << "  (3rd smallest)\n";
    cout << "find_by_order(4) = " << avl.find_by_order(4) << "  (5th smallest = largest)\n\n";

    // ---- order_of_key(x) — count of elements STRICTLY < x ----
    cout << "order_of_key(1) = " << avl.order_of_key(1) << "  (nothing < 1)\n";
    cout << "order_of_key(5) = " << avl.order_of_key(5) << "  (1,3 < 5)\n";
    cout << "order_of_key(4) = " << avl.order_of_key(4) << "  (1,3 < 4)\n";
    cout << "order_of_key(9) = " << avl.order_of_key(9) << "  (all 5 elements < 9)\n\n";

    // ---- DERIVED: same as pbds ----
    int x = 6;
    cout << "count <= " << x << ": " << avl.order_of_key(x + 1) << "\n";
    cout << "count > " << x << ": " << avl.size() - avl.order_of_key(x + 1) << "\n";
    int lo = 3, hi = 6;
    cout << "count in [" << lo << "," << hi << "]: "
         << avl.order_of_key(hi + 1) - avl.order_of_key(lo) << "\n";
    cout << "rank of 5: " << avl.order_of_key(5) + 1 << "\n";
    int k = 3;
    cout << k << "th smallest: " << avl.find_by_order(k - 1) << "\n";
    cout << k << "th largest: " << avl.find_by_order(avl.size() - k) << "\n\n";

    // ---- ERASE (removes one occurrence) ----
    avl.erase(5);
    cout << "After erase(5), size: " << avl.size() << "\n";
    cout << "contains(5)? " << avl.contains(5) << "\n\n";

    // ---- DUPLICATES (works naturally in AVL) ----
    cout << "---- AVL with duplicates ----\n";
    AVL avl2;
    avl2.insert(5);
    avl2.insert(3);
    avl2.insert(5);  // duplicate!
    avl2.insert(3);  // duplicate!
    avl2.insert(8);
    // {3, 3, 5, 5, 8}
    cout << "Size: " << avl2.size() << "\n";
    cout << "count < 5: " << avl2.order_of_key(5) << "\n";     // 2
    cout << "count <= 5: " << avl2.order_of_key(6) << "\n";    // 4
    cout << "count == 5: " << avl2.order_of_key(6) - avl2.order_of_key(5) << "\n";  // 2
    avl2.erase(5);  // removes ONE 5
    cout << "After erase one 5, size: " << avl2.size() << "\n";
    cout << "count == 5: " << avl2.order_of_key(6) - avl2.order_of_key(5) << "\n";  // 1
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    demo_pbds();
    cout << "\n\n";
    demo_avl();

    return 0;
}

// ================================================================
//  QUICK REFERENCE CHEAT SHEET
// ================================================================
//
//  OPERATION                      PBDS                              AVL
//  ---------                      ----                              ---
//  Insert                         os.insert(x)                      avl.insert(x)
//  Erase (by value)               os.erase(x)                       avl.erase(x)
//  Erase (by iterator)            os.erase(os.find(x))              N/A (by value only)
//  Contains                       os.find(x) != os.end()            avl.contains(x)
//  Size                           os.size()                         avl.size()
//  Kth smallest (0-indexed)       *os.find_by_order(k)              avl.find_by_order(k)
//  Count < x                      os.order_of_key(x)                avl.order_of_key(x)
//  Count <= x                     os.order_of_key(x+1)              avl.order_of_key(x+1)
//  Count > x                      size - order_of_key(x+1)          size - order_of_key(x+1)
//  Count in [lo,hi]               order_of_key(hi+1)-order_of_key(lo)   same
//  Rank (1-indexed)               order_of_key(x) + 1               same
//  Kth smallest (1-indexed)       *find_by_order(k-1)               find_by_order(k-1)
//  Kth largest (1-indexed)        *find_by_order(size-k)            find_by_order(size-k)
//  Min                            *os.begin()                       find_by_order(0)
//  Max                            *os.rbegin()                      find_by_order(size-1)
//  Lower bound (>= x)            *os.lower_bound(x)                 N/A (extend if needed)
//  Upper bound (> x)             *os.upper_bound(x)                  N/A (extend if needed)
//  Duplicates                     Use pair<int,int> trick            Natively supported
//  Compiler                       GCC only                          Any
//  Complexity per op              O(log n)                          O(log n)
//
// ================================================================