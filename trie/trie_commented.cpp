/*
 * Trie (Prefix Tree) — Simple Implementation
 * Based on Striver's (takeUforward) Trie-1 teaching.
 *
 * A Trie is a tree-like data structure used to efficiently store and
 * retrieve strings. Each node has up to 26 children (for lowercase English
 * letters), and a flag to mark whether a complete word ends at that node.
 *
 * Operations:
 *   insert()     — O(len) — Inserts a word into the trie.
 *   search()     — O(len) — Returns true if the exact word exists in the trie.
 *   startsWith() — O(len) — Returns true if any word in the trie starts with the given prefix.
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * TrieNode:
 *   - children[26]: Array of pointers to child nodes.
 *                    children[0] = 'a', children[1] = 'b', ..., children[25] = 'z'
 *   - flag:         True if a complete word ends at this node.
 */
struct TrieNode {
    TrieNode* children[26];
    bool flag;  // Marks end of a complete word

    TrieNode() {
        flag = false;
        for (int i = 0; i < 26; i++) children[i] = nullptr;
    }
};

class Trie {
    TrieNode* root;  // The root node of the trie (represents empty string)

public:
    Trie() {
        root = new TrieNode();
    }

    /*
     * insert(word):
     *   Traverse character by character. For each character:
     *   - If the child node doesn't exist, create a new TrieNode.
     *   - Move to the child node.
     *   After processing all characters, mark the last node's flag as true
     *   to indicate a complete word ends here.
     */
    void insert(string word) {
        TrieNode* node = root;
        for (int i = 0; i < word.size(); i++) {
            if (!node->children[word[i] - 'a']) {
                node->children[word[i] - 'a'] = new TrieNode();
            }
            node = node->children[word[i] - 'a'];
        }
        node->flag = true;  // Mark end of word
    }

    /*
     * search(word):
     *   Traverse character by character. If at any point the child node
     *   doesn't exist, the word is not in the trie — return false.
     *   After traversing all characters, return the flag of the last node:
     *   - true  = exact word exists
     *   - false = the path exists but it's only a prefix, not a complete word
     */
    bool search(string word) {
        TrieNode* node = root;
        for (int i = 0; i < word.size(); i++) {
            if (!node->children[word[i] - 'a']) return false;
            node = node->children[word[i] - 'a'];
        }
        return node->flag;  // True only if a complete word ends here
    }

    /*
     * startsWith(prefix):
     *   Same traversal as search, but we don't care about the flag.
     *   If we can traverse all characters of the prefix without hitting
     *   a null pointer, then some word in the trie starts with this prefix.
     */
    bool startsWith(string prefix) {
        TrieNode* node = root;
        for (int i = 0; i < prefix.size(); i++) {
            if (!node->children[prefix[i] - 'a']) return false;
            node = node->children[prefix[i] - 'a'];
        }
        return true;  // Prefix path exists
    }
};

int main() {
    Trie trie;

    trie.insert("apple");
    cout << trie.search("apple") << endl;     // 1 (true — "apple" exists)
    cout << trie.search("app") << endl;       // 0 (false — "app" not inserted as complete word)
    cout << trie.startsWith("app") << endl;   // 1 (true — "apple" starts with "app")

    trie.insert("app");
    cout << trie.search("app") << endl;       // 1 (true — "app" now exists as complete word)

    return 0;
}
