#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* child[26];
    bool isEnd;

    TrieNode() {
        isEnd = false;
        for (int i = 0; i < 26; i++)
            child[i] = nullptr;
    }
};

class Trie {
public:
    TrieNode* root;

    Trie() {
        root = new TrieNode();
    }

   
    void insert(string s) {
        TrieNode* cur = root;

        for (char c : s) {
            int id = c - 'a';

            if (!cur->child[id]) {
                cur->child[id] = new TrieNode();
            }

            cur = cur->child[id];
        }

        cur->isEnd = true;
    }

    // search exact word
    bool search(string s) {
        TrieNode* cur = root;

        for (char c : s) {
            int id = c - 'a';

            if (!cur->child[id]) return false;

            cur = cur->child[id];
        }

        return cur->isEnd;
    }

    // prefix check
    bool startsWith(string s) {
        TrieNode* cur = root;

        for (char c : s) {
            int id = c - 'a';

            if (!cur->child[id]) return false;

            cur = cur->child[id];
        }

        return true;
    }
};