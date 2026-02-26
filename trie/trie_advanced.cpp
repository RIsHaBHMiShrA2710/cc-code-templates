#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* children[26];
    int endWith;
    int countPrefix;

    TrieNode() {
        endWith = 0;
        countPrefix = 0;
        for (int i = 0; i < 26; i++) children[i] = nullptr;
    }
};

class Trie {
    TrieNode* root;

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(string word) {
        TrieNode* node = root;
        for (int i = 0; i < word.size(); i++) {
            if (!node->children[word[i] - 'a']) {
                node->children[word[i] - 'a'] = new TrieNode();
            }
            node = node->children[word[i] - 'a'];
            node->countPrefix++;
        }
        node->endWith++;
    }

    int countWordsEqualTo(string word) {
        TrieNode* node = root;
        for (int i = 0; i < word.size(); i++) {
            if (!node->children[word[i] - 'a']) return 0;
            node = node->children[word[i] - 'a'];
        }
        return node->endWith;
    }

    int countWordsStartingWith(string prefix) {
        TrieNode* node = root;
        for (int i = 0; i < prefix.size(); i++) {
            if (!node->children[prefix[i] - 'a']) return 0;
            node = node->children[prefix[i] - 'a'];
        }
        return node->countPrefix;
    }

    void erase(string word) {
        TrieNode* node = root;
        for (int i = 0; i < word.size(); i++) {
            if (!node->children[word[i] - 'a']) return;
            node = node->children[word[i] - 'a'];
            node->countPrefix--;
        }
        node->endWith--;
    }
};

int main() {
    Trie trie;
    trie.insert("apple");
    trie.insert("apple");
    trie.insert("apps");
    cout << trie.countWordsEqualTo("apple") << endl;
    cout << trie.countWordsStartingWith("app") << endl;
    trie.erase("apple");
    cout << trie.countWordsEqualTo("apple") << endl;
    cout << trie.countWordsStartingWith("app") << endl;
    return 0;
}
