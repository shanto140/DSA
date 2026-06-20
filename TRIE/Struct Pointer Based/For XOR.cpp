#include <bits/stdc++.h>
using namespace std;

const int B = 31;

struct XorNode {
    XorNode* child[2];

    XorNode() {
        child[0] = child[1] = nullptr;
    }
};

class XorTrie {
public:
    XorNode* root;

    XorTrie() {
        root = new XorNode();
    }

    // insert number
    void insert(int num) {
        XorNode* cur = root;

        for (int i = B; i >= 0; i--) {
            int bit = (num >> i) & 1;

            if (!cur->child[bit]) {
                cur->child[bit] = new XorNode();
            }

            cur = cur->child[bit];
        }
    }

    // max xor with num
    int maxXor(int num) {
        XorNode* cur = root;
        int ans = 0;

        for (int i = B; i >= 0; i--) {
            int bit = (num >> i) & 1;
            int want = bit ^ 1;

            if (cur->child[want]) {
                ans |= (1 << i);
                cur = cur->child[want];
            } else {
                cur = cur->child[bit];
            }
        }

        return ans;
    }

    // min xor with num
    int minXor(int num) {
        XorNode* cur = root;
        int ans = 0;

        for (int i = B; i >= 0; i--) {
            int bit = (num >> i) & 1;

            if (cur->child[bit]) {
                cur = cur->child[bit];
            } else {
                ans |= (1 << i);
                cur = cur->child[bit ^ 1];
            }
        }

        return ans;
    }
};