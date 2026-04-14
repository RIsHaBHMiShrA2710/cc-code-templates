# CP Code Templates

Competitive programming code templates for commonly used data structures, based on [Striver's (takeUforward)](https://takeuforward.org/) teaching style.

Each data structure has two versions:
- **Clean version** — ready to copy-paste into contests
- **Commented version** — with detailed explanations for learning

## 📁 Folder Structure

```
├── segment-tree/
│   ├── segment_tree.cpp                    # Simple: build, point update, range sum query
│   ├── segment_tree_commented.cpp
│   ├── segment_tree_advanced.cpp           # Advanced: lazy propagation (range update + range query)
│   └── segment_tree_advanced_commented.cpp
├── trie/
│   ├── trie.cpp                            # Simple: insert, search, startsWith
│   ├── trie_commented.cpp
│   ├── trie_advanced.cpp                   # Advanced: countWordsEqualTo, countWordsStartingWith, erase
│   └── trie_advanced_commented.cpp
└── union-find/
    ├── union_find.cpp                      # DisjointSet: unionByRank, unionBySize, path compression
    └── union_find_commented.cpp
└── Important to revise algorithms/
    └── Difference_Array.md                 # Detailed guide on Standard and Multiplicative Difference Arrays (LC 3655)
```

## 📝 Templates

### Segment Tree
| File | Description | Time Complexity |
|------|-------------|-----------------|
| `segment_tree.cpp` | Point update + Range sum query | Build: O(n), Query/Update: O(log n) |
| `segment_tree_advanced.cpp` | Lazy propagation — range update + range query | Build: O(n), Query/Update: O(log n) |

### Trie
| File | Description | Time Complexity |
|------|-------------|-----------------|
| `trie.cpp` | Insert, search, startsWith | O(word length) per operation |
| `trie_advanced.cpp` | countWordsEqualTo, countWordsStartingWith, erase | O(word length) per operation |

### Union Find (Disjoint Set)
| File | Description | Time Complexity |
|------|-------------|-----------------|
| `union_find.cpp` | Union by Rank, Union by Size, Path Compression | Nearly O(1) amortized (inverse Ackermann) |

### Important to Revise Algorithms
| File | Description | Applications |
|------|-------------|--------------|
| `Difference_Array.md` | Additive & Multiplicative Difference Array | Range updates, LC 3655 (XOR After Range Multiplication Queries II) |

## 🙏 Credits

All implementations follow the teaching style of **Striver (Raj Vikramaditya)** from [takeUforward](https://takeuforward.org/).
