/*
 * Trie (Prefix Tree) — Advanced Implementation (Trie-2)
 * Based on Striver's (takeUforward) Trie-2 teaching.
 *
 * This is an enhanced version of the simple Trie that supports:
 *   - Counting exact word occurrences (not just checking existence)
 *   - Counting how many words share a given prefix
 *   - Erasing/removing a word from the trie
 *
 * Key differences from Trie-1:
 *   Instead of a boolean 'flag', each node has two integer counters:
 *   - endWith:     Number of complete words that end at this node.
 *   - countPrefix: Number of words that pass through this node (i.e., share
 *                  the path from root to this node as a prefix).
 *
 * Operations:
 *   insert()                 — O(len) — Inserts a word, incrementing counters along the path.
 *   countWordsEqualTo()      — O(len) — Returns how many times an exact word was inserted.
 *   countWordsStartingWith() — O(len) — Returns how many words have the given prefix.
 *   erase()                  — O(len) — Removes one occurrence of a word, decrementing counters.
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * TrieNode:
 *   - children[26]:  Pointers to child nodes (one per lowercase letter).
 *   - endWith:       How many complete words end at this node.
 *   - countPrefix:   How many words pass through this node.
 */
struct TrieNode {
    TrieNode* children[26];
    int endWith;      // Count of words ending at this node
    int countPrefix;  // Count of words whose prefix passes through this node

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

    /*
     * insert(word):
     *   Traverse each character of the word.
     *   - Create new nodes as needed.
     *   - Increment countPrefix at every node along the path
     *     (every node on the path is a prefix of this word).
     *   - Increment endWith at the last node (this word ends here).
     */
    void insert(string word) {
        TrieNode* node = root;
        for (int i = 0; i < word.size(); i++) {
            if (!node->children[word[i] - 'a']) {
                node->children[word[i] - 'a'] = new TrieNode();
            }
            node = node->children[word[i] - 'a'];
            node->countPrefix++;  // One more word passes through this node
        }
        node->endWith++;  // One more word ends at this node
    }

    /*
     * countWordsEqualTo(word):
     *   Traverse the word. If at any point the node doesn't exist, return 0.
     *   Otherwise, return endWith at the final node — this tells us
     *   exactly how many times this word was inserted.
     */
    int countWordsEqualTo(string word) {
        TrieNode* node = root;
        for (int i = 0; i < word.size(); i++) {
            if (!node->children[word[i] - 'a']) return 0;
            node = node->children[word[i] - 'a'];
        }
        return node->endWith;
    }

    /*
     * countWordsStartingWith(prefix):
     *   Traverse the prefix. If at any point the node doesn't exist, return 0.
     *   Otherwise, return countPrefix at the final node — this tells us
     *   how many words in the trie have this prefix.
     */
    int countWordsStartingWith(string prefix) {
        TrieNode* node = root;
        for (int i = 0; i < prefix.size(); i++) {
            if (!node->children[prefix[i] - 'a']) return 0;
            node = node->children[prefix[i] - 'a'];
        }
        return node->countPrefix;
    }

    /*
     * erase(word):
     *   Removes ONE occurrence of the word from the trie.
     *   Traverse each character and decrement countPrefix at every node
     *   along the path. At the end, decrement endWith.
     *
     *   IMPORTANT: Only call erase if the word actually exists in the trie.
     *   (You can check with countWordsEqualTo first.)
     *   The nodes themselves are NOT deleted — only the counters are decremented.
     */
    void erase(string word) {
        TrieNode* node = root;
        for (int i = 0; i < word.size(); i++) {
            if (!node->children[word[i] - 'a']) return;  // Word doesn't exist
            node = node->children[word[i] - 'a'];
            node->countPrefix--;  // One fewer word passes through
        }
        node->endWith--;  // One fewer word ends here
    }
};

int main() {
    Trie trie;

    trie.insert("apple");
    trie.insert("apple");
    trie.insert("apps");

    // "apple" was inserted 2 times
    cout << trie.countWordsEqualTo("apple") << endl;        // 2

    // 3 words start with "app": "apple" (x2) + "apps" (x1)
    cout << trie.countWordsStartingWith("app") << endl;     // 3

    // Erase one "apple"
    trie.erase("apple");

    // Now "apple" exists only once
    cout << trie.countWordsEqualTo("apple") << endl;        // 1

    // 2 words start with "app": "apple" (x1) + "apps" (x1)
    cout << trie.countWordsStartingWith("app") << endl;     // 2

    return 0;
}
