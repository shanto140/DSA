#include <iostream>
using namespace std;

struct TrieNode {
    TrieNode* children[26]; // ২৬টা অক্ষরের জন্য পয়েন্টার
    bool isEndOfWord;

    // Constructor ব্যবহার করে ইনিশিয়ালাইজ করবো
    TrieNode() {
        isEndOfWord = false;
        for (int i = 0; i < 26; i++)
            children[i] = nullptr;
    }
};

// Insert function
void insert(TrieNode* root, string key) {
    TrieNode* curr = root;
    for (char c : key) {
        int index = c - 'a';
        if (curr->children[index] == nullptr) {
            curr->children[index] = new TrieNode();
        }
        curr = curr->children[index];
    }
    curr->isEndOfWord = true;
}

// Search function

bool search(TrieNode* root, string key) {
    TrieNode* curr = root;
    for (char c : key) {
        int index = c - 'a';
        if (curr->children[index] == nullptr)
            return false;
        curr = curr->children[index];
    }
    return curr->isEndOfWord;
}



int main() {

    TrieNode* root = new TrieNode(); // Root node তৈরি

    insert(root, "hello");
    insert(root, "world");

    cout << (search(root, "hello") ? "Found\n" : "Not Found\n");
    cout << (search(root, "world") ? "Found\n" : "Not Found\n");
    cout << (search(root, "trie") ? "Found\n" : "Not Found\n");

    return 0;
}
