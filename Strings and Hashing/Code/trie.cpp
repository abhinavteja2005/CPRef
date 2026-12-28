#include <bits/stdc++.h>
using namespace std;

struct Trie {
    struct Node {
        int children[26];
        int cnt_end;    // words ending here
        int cnt_prefix; // words passing through here

        Node() {
            memset(children, -1, sizeof(children));
            cnt_end = 0;
            cnt_prefix = 0;
        }
    };

    vector<Node> nodes;

    Trie() {
        nodes.emplace_back(); // root is node 0
    }

    void insert(const string& s) {
        int cur = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (nodes[cur].children[c] == -1) {
                nodes[cur].children[c] = nodes.size();
                nodes.emplace_back();
            }
            cur = nodes[cur].children[c];
            nodes[cur].cnt_prefix++;
        }
        nodes[cur].cnt_end++;
    }

    // Is this exact word in the trie?
    bool search(const string& s) {
        int cur = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (nodes[cur].children[c] == -1) return false;
            cur = nodes[cur].children[c];
        }
        return nodes[cur].cnt_end > 0;
    }

    // How many words have this prefix?
    int count_prefix(const string& s) {
        int cur = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (nodes[cur].children[c] == -1) return 0;
            cur = nodes[cur].children[c];
        }
        return nodes[cur].cnt_prefix;
    }

    // How many times was this exact word inserted?
    int count_word(const string& s) {
        int cur = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (nodes[cur].children[c] == -1) return 0;
            cur = nodes[cur].children[c];
        }
        return nodes[cur].cnt_end;
    }

    // Delete one occurrence of word (assumes word exists)
    void erase(const string& s) {
        int cur = 0;
        for (char ch : s) {
            int c = ch - 'a';
            cur = nodes[cur].children[c];
            nodes[cur].cnt_prefix--;
        }
        nodes[cur].cnt_end--;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Trie trie;
    trie.insert("cat");
    trie.insert("car");
    trie.insert("card");
    trie.insert("do");
    trie.insert("dog");

    cout << trie.search("car") << "\n";        // 1 (found)
    cout << trie.search("ca") << "\n";         // 0 (prefix, not a word)
    cout << trie.count_prefix("ca") << "\n";   // 3 (cat, car, card)
    cout << trie.count_prefix("do") << "\n";   // 2 (do, dog)
    cout << trie.count_word("car") << "\n";    // 1

    return 0;
}