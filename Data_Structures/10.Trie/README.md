# 🔤 Implementing a Trie (Prefix Tree)

> **"A trie stores words one letter at a time along the branches of a tree, so every word that starts the same way shares the same path."**

A **Trie** (pronounced "try", from re*trie*val) is a tree built for **strings**. Instead of storing each word whole, it stores one **character per node**, and a word is the path from the root down to a node marked as an **end of word**. Words with a common beginning, like `app` and `apple`, share their first three nodes.

This chapter builds a `Trie` from scratch that supports three operations: *insert a word*, *is this exact word stored?*, and *does any stored word start with this prefix?*

- Every node has an **array of 26 child pointers**, one for each letter `a` to `z`.
- Input is **case-insensitive**: `"Apple"`, `"APPLE"` and `"apple"` are the same word.
- A word that contains anything other than letters is **rejected**, and the trie is left untouched.
- The trie owns heap memory, so it frees every node in its destructor and **cannot be copied**.

---

# 📖 Prerequisites

Before studying this implementation, you should understand:

- Pointers
- Dynamic Memory Allocation (`new` / `delete`)
- Arrays
- Strings and `char` arithmetic (`'c' - 'a'`)
- Classes & Objects
- Constructors & Destructors
- Recursion (the destructor is recursive)
- Binary Trees (helpful, a trie is a tree too)

---

# 🎯 Learning Objectives

After completing this chapter, you should be able to:

- Explain how a trie stores words and why words with a common prefix share nodes.
- Map a character to a child slot using `ch - 'a'`.
- Explain the difference between **`search`** (whole word) and **`startsWith`** (prefix only), and why the `isEnd` flag is needed.
- Implement `insert`, `search` and `startsWith` by walking one node per character.
- **Validate and normalize** input before touching the tree, so bad input never leaves a half-built path behind.
- Explain why a recursive destructor frees the whole tree.
- Explain why a class that owns raw pointers deletes its copy operations.
- Analyze the time and memory cost of a trie.
- Mark every method that only reads the trie as `const`.

---

# 📂 Directory Structure

```text
10.Trie/
├── main.cpp
├── README.md
└── trie.h
```

| File        | Purpose                                                                 |
| ----------- | ----------------------------------------------------------------------- |
| `trie.h`    | The `Trie` class                                                        |
| `main.cpp`  | Driver that calls every operation, including invalid input, and prints each result |
| `README.md` | This document                                                           |

---

# 🧠 The Core Idea

A normal collection of words, like a `vector<string>`, has to compare whole words to find one. A trie spreads each word across a path of nodes, so a lookup just **follows the letters**.

After inserting `app`, `apple`, `bat` and `bad`, the trie looks like this (`*` marks a node where a word **ends**):

```text
root
├── a
│   └── p
│       └── p*          ← "app"
│           └── l
│               └── e*  ← "apple"
└── b
    └── a
        ├── d*          ← "bad"
        └── t*          ← "bat"
```

- To find `apple`, start at the root and follow `a → p → p → l → e`. The last node is marked, so the word is stored.
- To find `appl`, follow `a → p → p → l`. The path exists, but the last node is **not** marked, so `appl` is only a **prefix**, not a stored word.
- To find `cat`, the root has no `c` child, so the search stops immediately.

The root represents the **empty string** and holds no character of its own. Every other node stands for the character on the edge leading into it.

---

# 🧱 Node Representation

```cpp
struct Node {
    Node* next[26]={nullptr};
    bool isEnd=false;
    ~Node() { for(auto child:next) delete child; }
};
```

| Member       | Meaning                                                              |
| ------------ | -------------------------------------------------------------------- |
| `next[26]`   | Child pointers. `next[0]` is the `a` child, `next[1]` is `b`, … `next[25]` is `z`. `nullptr` means "no such child" |
| `isEnd`      | `true` if a stored word **ends** at this node                        |

The slot for a character is found with arithmetic instead of a search:

| Character | `ch - 'a'` | Slot       |
| :-------: | :--------: | ---------- |
| `'a'`     | `0`        | `next[0]`  |
| `'e'`     | `4`        | `next[4]`  |
| `'z'`     | `25`       | `next[25]` |

This is why the input has to be validated: any character outside `a-z` would produce an index outside `[0, 25]`, which is an out-of-bounds access (undefined behavior).

> 💡 **The cost of speed:** every node holds 26 pointers whether it has 1 child or 26. On a typical 64-bit machine, one `Node` is **216 bytes** (26 pointers × 8 bytes, plus the `bool` and padding). A trie with a million nodes takes roughly 216 MB. This trade (memory for O(1) child lookup) is the main reason tries are bigger than hash sets of the same words.

---

# ⚙️ Supported Operations

| Operation          | Description                                                                                  |
| ------------------ | -------------------------------------------------------------------------------------------- |
| `Trie()`           | Create an empty trie (just a root node)                                                      |
| `insert(word)`     | Store a word. Returns `true` on success, or `false` (and stores nothing) if `word` contains a non-letter |
| `search(word)`     | Whether exactly this word was inserted. Returns `false` for invalid input                    |
| `startsWith(prefix)` | Whether any stored word begins with `prefix`. Returns `false` for invalid input            |
| `~Trie()`          | Free every node                                                                              |
| Copy constructor / `operator=` | **Deleted**. A trie cannot be copied                                             |

A few behaviors worth remembering:

- **Case does not matter.** Every method lowercases its argument first.
- **Duplicates are harmless.** Inserting the same word twice just sets `isEnd` to `true` again, and still returns `true`.
- **`search` and `startsWith` never modify the trie**, so they are `const` and work on a `const Trie&`.
- **The empty string is valid.** `insert("")` marks the root itself as an end, after which `search("")` is `true`. `startsWith("")` is always `true`, because every word begins with the empty prefix.
- **Rejected input never changes the trie.** `insert("hello world")` returns `false`, and afterwards `startsWith("h")` is still `false`.

---

# 🧹 Input Rules (`normalize`)

```cpp
bool normalize(std::string& s) const {
    for(char& ch:s) {
        ch=static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        if(ch<'a' || ch>'z') return false;
    }
    return true;
}
```

`normalize` does two jobs in one pass: it **lowercases** each character, then checks that the result is a letter `a-z`. If it finds anything else (a digit, a space, an apostrophe, a hyphen, a non-ASCII byte), it returns `false`.

| Input         | After `normalize` | Result       |
| ------------- | ----------------- | ------------ |
| `"Apple"`     | `"apple"`         | accepted     |
| `"APPLE"`     | `"apple"`         | accepted     |
| `"don't"`     | stops at `'`      | **rejected** |
| `"abc123"`    | stops at `1`      | **rejected** |
| `"hello world"` | stops at the space | **rejected** |
| `"café"`      | stops at the `é` bytes | **rejected** |

Two details matter here:

- **`static_cast<unsigned char>(ch)` before `tolower`.** `char` may be signed, so a non-ASCII byte can be negative, and passing a negative value to `std::tolower` is undefined behavior. Casting to `unsigned char` first makes it safe. The outer `static_cast<char>` converts the `int` result back for storing.
- **Every public method takes its argument by value** (`std::string word`). That gives each call its own copy that `normalize` can lowercase in place, without changing the caller's string.

`insert` calls `normalize` **before** creating any node. If it validated while inserting, a word like `"hel1o"` would leave the path `h → e → l` behind in the trie, with no word to justify it. Validating first means a rejected word costs nothing and changes nothing.

---

# 🏗️ The Implementation

`trie.h`:

```cpp
#pragma once
#include<cctype>
#include<string>

// Trie Class
class Trie {
    struct Node {
        Node* next[26]={nullptr};
        bool isEnd=false;
        ~Node() { for(auto child:next) delete child; }
    };
    Node* root;
    const Node* walk(const std::string& word) const {
        const Node* curr=root;
        for(char ch:word) {
            curr=curr->next[ch-'a'];
            if(!curr) return nullptr;
        }
        return curr;
    }
    bool normalize(std::string& s) const {
        for(char& ch:s) {
            ch=static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            if(ch<'a' || ch>'z') return false;
        }
        return true;
    }
public:
    Trie(): root(new Node) {}
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;
    bool insert(std::string word) {
        if(!normalize(word)) return false;
        Node* curr=root;
        for(char ch:word) {
            if(!curr->next[ch-'a']) curr->next[ch-'a']=new Node;
            curr=curr->next[ch-'a'];
        }
        curr->isEnd=true;
        return true;
    }
    bool search(std::string word) const {
        if(!normalize(word)) return false;
        const Node* node=walk(word);
        return node?node->isEnd:false;
    }
    bool startsWith(std::string prefix) const {
        if(!normalize(prefix)) return false;
        return walk(prefix)!=nullptr;
    }
    ~Trie() { delete root; }
};
```

**Requirements on the input:** words are made of English letters only. Everything else is rejected by `normalize`.

---

# 🔍 How It Works

### `walk`

```cpp
const Node* walk(const std::string& word) const {
    const Node* curr=root;
    for(char ch:word) {
        curr=curr->next[ch-'a'];
        if(!curr) return nullptr;
    }
    return curr;
}
```

`walk` is the helper that both `search` and `startsWith` are built on. It starts at the root and follows one child per character. If a child is missing, the word (or prefix) is not in the trie, so it returns `nullptr`. Otherwise it returns the node where the path **ends**.

- It expects an **already-normalized** string. It does no validation of its own, which is why it is `private` and every public method calls `normalize` first.
- It returns `const Node*` and uses a `const Node*` internally, which matches its `const` qualifier: walking the trie never modifies it.

### `insert`

```cpp
bool insert(std::string word) {
    if(!normalize(word)) return false;
    Node* curr=root;
    for(char ch:word) {
        if(!curr->next[ch-'a']) curr->next[ch-'a']=new Node;
        curr=curr->next[ch-'a'];
    }
    curr->isEnd=true;
    return true;
}
```

1. Normalize the word. If it is invalid, stop and return `false`.
2. Start at the root. For each character, **create the child only if it does not exist yet**, then step into it. Existing nodes are reused, which is how common prefixes get shared.
3. After the last character, mark the node with `isEnd=true`.

Inserting `app` and then `apple` creates 3 nodes for `app`, then only **2 new nodes** (`l`, `e`) for `apple`.

### `search` vs `startsWith`

```cpp
bool search(std::string word) const {
    if(!normalize(word)) return false;
    const Node* node=walk(word);
    return node?node->isEnd:false;
}

bool startsWith(std::string prefix) const {
    if(!normalize(prefix)) return false;
    return walk(prefix)!=nullptr;
}
```

Both walk the same path. The **only difference** is what they ask about the node they land on:

| Method        | Question asked                          | Returns `true` when…                  |
| ------------- | --------------------------------------- | ------------------------------------- |
| `search`      | Does a word end exactly here?           | the path exists **and** `isEnd` is set |
| `startsWith`  | Does this path exist at all?            | the path exists                       |

After inserting only `apple`:

| Call                  | Path exists? | `isEnd`? | Result  |
| --------------------- | :----------: | :------: | :-----: |
| `search("apple")`     | yes          | yes      | `true`  |
| `search("app")`       | yes          | no       | `false` |
| `startsWith("app")`   | yes          | (ignored) | `true` |
| `startsWith("b")`     | no           | -        | `false` |

This is exactly why the `isEnd` flag exists. Without it, a trie could not tell `app` (a stored word) from `app` (just the beginning of `apple`).

### Destruction

```cpp
~Node() { for(auto child:next) delete child; }
~Trie() { delete root; }
```

`~Trie` deletes the root. Deleting a `Node` runs its destructor, which deletes each of its children, which run their destructors, and so on. The whole tree is freed with **no explicit recursion** written by you. Deleting a `nullptr` child is safe and does nothing.

The recursion goes as deep as the **longest stored word**. That is tiny for real words, but a single word with hundreds of thousands of letters could overflow the call stack while being destroyed.

### Why the copy operations are deleted

```cpp
Trie(const Trie&) = delete;
Trie& operator=(const Trie&) = delete;
```

`Trie` owns raw heap memory (`root`). If the compiler were allowed to generate a copy, it would copy only the **`root` pointer**, so two tries would share one tree and both would `delete` it, a **double free**. Deleting the copy operations turns that bug into a compile error:

```cpp
Trie a;
Trie b=a;   // error: use of deleted function 'Trie::Trie(const Trie&)'
```

Because the copy operations are user-declared, the compiler does not generate move operations either, so a `Trie` is neither copyable nor movable. Pass it by reference (`Trie&` or `const Trie&`) when a function needs it.

> 💡 Making the trie copyable means writing a **deep copy**: a `Node` copy constructor that clones every child recursively, and a `Trie` copy constructor and copy assignment that use it (see the exercises).

---

# 🧪 Example Usage

`main.cpp` calls every method and prints each result as `true` or `false`.

```cpp
int main() {
    Trie t;
    int ch;
    string word;
    while(true) {
        cout<<"Select Option:\n";
        cout<<"1. Insert Word\n";
        cout<<"2. Search Word\n";
        cout<<"3. Starts With\n";
        cout<<"4. Exit\n";
        cout<<"Your Choice: ";
        cin>>ch;
        switch(ch) {
            case 1:
                cout<<"Enter Word: "; cin>>word;
                cout<<word<<" inserted: "<<(t.insert(word)?"true":"false")<<'\n';
                break;
            case 2:
                cout<<"Enter Word: "; cin>>word;
                cout<<word<<" exists: "<<(t.search(word)?"true":"false")<<'\n';
                break;
            case 3:
                cout<<"Enter Prefix: "; cin>>word;
                cout<<word<<" exists: "<<(t.startsWith(word)?"true":"false")<<'\n';
                break;
            case 4:
                cout<<"Exiting ...";
                return 0;
            default:
                cout<<"Invalid Choice!\n";
        }
        cout<<"Press Any Key To Continue ...";
        cin.ignore();
        cin.get();
        system("clear");
    }
    return 0;
}
```

Things to notice:

- `Apple` was inserted once, but `apple` and `APPLE` both find it. Case is normalized away.
- `search("app")` is `false` the first time, because only `apple` was inserted and `app` is just a prefix. After `insert("app")` it becomes `true`. That pair of lines shows the difference between `search` and `startsWith`.
- `startsWith("")` is `true`: every word begins with the empty prefix.
- `don't` and `abc123` are rejected by `insert`, and the invalid queries return `false` instead of crashing.

---

# ⚡ Complexity Analysis

Let `l` be the length of the word or prefix passed to the method.

| Operation       | Time   | Extra space | Notes                                                    |
| --------------- | :----: | :---------: | -------------------------------------------------------- |
| `insert`        | O(l)   | O(l)        | At most `l` new nodes are created                        |
| `search`        | O(l)   | O(l)        | One step per character (the by-value string copy is also O(l)) |
| `startsWith`    | O(l)   | O(l)        | Same walk as `search`                                    |
| `~Trie`         | O(N)   | O(l)        | `N` = number of nodes. The recursion depth is the longest word |

**The key property:** the time depends on the **length of the word**, not on **how many words** are stored. Looking up a word in a trie holding ten words or ten million words takes the same number of steps.

**Space complexity of the whole trie:** O(N) nodes, where every node costs 26 pointers. In the worst case (words that share nothing) `N` is the total number of characters inserted. Shared prefixes reduce it, which is the whole point of the structure.

| Structure                     | Look up a word | Find all words with a prefix                |
| ----------------------------- | :------------: | ------------------------------------------- |
| `vector<string>` (unsorted)   | O(n · l)       | O(n · l)                                    |
| Sorted `vector<string>`       | O(l log n)     | O(l log n) to find the start, then scan     |
| `unordered_set<string>`       | O(l) average   | O(n · l), the whole set must be scanned     |
| **Trie**                      | **O(l)**       | **O(l)** to reach the prefix, then collect  |

Here `n` is the number of stored words. A hash set can also check a word in about O(l) time, so the trie's real advantage is **prefix queries** and ordered traversal, not plain lookup.

---

# 🌍 Real-World Applications

Tries are used in:

- Autocomplete and Search Suggestions
- Spell Checkers and Dictionaries
- Word Games (Boggle, Scrabble and Wordle solvers)
- IP Routing (longest prefix match, using bits instead of letters)
- Phone Contact Search (T9 predictive text)
- Longest Common Prefix problems
- Word Filters and Search-as-you-type
- Genome and DNA Sequence Matching

Whenever the question is "which stored words start with this?", a trie is usually the first tool to reach for.

---

# ⚠️ Common Implementation Mistakes

When implementing a trie, beginners often:

- **Forget `isEnd`.** Without it, `search("app")` would be `true` just because `apple` passes through that node.
- **Return the wrong thing from `search`.** `return walk(word)!=nullptr;` is the code for `startsWith`. `search` must also check `node->isEnd`.
- **Skip validation.** `ch-'a'` is out of bounds for uppercase letters, digits, spaces and punctuation, which is undefined behavior and may silently corrupt memory.
- **Validate while inserting.** A bad character halfway through leaves a half-built path behind. Validate the **whole word first**.
- **Pass a negative `char` to `std::tolower`.** Cast to `unsigned char` first.
- **Create the child unconditionally.** `curr->next[i]=new Node;` on every step throws away the existing subtree and leaks it. Create the child only when it is `nullptr`.
- **Forget to initialize the child array.** `Node* next[26];` without `={nullptr}` leaves garbage pointers, and `if(!curr->next[i])` then misbehaves.
- **Forget the destructor.** Every `new Node` must eventually be deleted, or the trie leaks its entire tree.
- **Allow the default copy.** The compiler copies only the `root` pointer, so two tries share one tree and both free it (a double free). Delete the copy operations or write a deep copy.
- **Mark `isEnd` on the wrong node.** It belongs on the node reached **after** the last character, not on the one before it.
- **Compute `ch-'a'` before lowercasing.** `'A'-'a'` is `-32`.
- **Mark a prefix query as `isEnd`.** `startsWith` never changes the trie.
- **Mix up node count with word count.** Nodes are shared between words, so the number of nodes is **not** the number of stored words.
- **Forget `const`.** Without it, `search` and `startsWith` cannot be called on a `const Trie&`, and a `const` method can only call other `const` methods.

Always test:

- An empty trie (`search` and `startsWith` on nothing)
- A word that is a prefix of another (`app` and `apple`)
- Words that share only part of a path (`bat` and `bad`)
- Mixed case (`Apple`, `APPLE`, `apple`)
- Invalid characters (digits, spaces, apostrophes, hyphens, non-ASCII)
- The empty string
- Inserting the same word twice
- A rejected word leaving no trace (`insert("hel1o")`, then `startsWith("h")`)
- Compiling with `-fsanitize=address,undefined` to catch leaks and out-of-bounds indexes

---

# 🎯 Suggested Exercises

After completing this implementation, try adding:

- **`erase(word)`** that clears `isEnd`, then also **prunes** nodes that no longer lead to any word
- **`countWordsWithPrefix(prefix)`**, by storing a counter in each node
- **`wordsWithPrefix(prefix)`** that returns every stored word starting with the prefix (DFS from the node `walk` returns)
- **`longestCommonPrefix()`** of all stored words
- A **deep copy**: a `Node` copy constructor that clones every child, plus a `Trie` copy constructor and copy assignment (copy-and-swap)
- **Move operations** (`Trie(Trie&&)` and `operator=(Trie&&)`) so a trie can be returned from a function
- A version using **`std::unique_ptr<Node>`** for the children, so no manual `delete` is needed (the Rule of Zero for nodes)
- A version using **`unordered_map<char, Node*>`** for the children, which saves memory for sparse tries and handles any alphabet
- **Wildcard search**, where `.` matches any single letter (a DFS over the children)
- Accept **digits and hyphens** by widening the alphabet beyond 26 letters
- Practice problems: Implement Trie (LeetCode 208), Design Add and Search Words Data Structure (211), Longest Common Prefix (14), Replace Words (648), Search Suggestions System (1268), Word Search II (212)

---

# 📝 Key Takeaways

- A trie stores **one character per node**, and a word is a path from the root to a node marked `isEnd`.
- Words with a common prefix **share** their first nodes, which saves work and makes prefix queries natural.
- A character maps straight to its child slot with `ch - 'a'`, so each step is O(1).
- `insert`, `search` and `startsWith` all run in **O(l)**, where `l` is the length of the word, regardless of how many words are stored.
- `search` and `startsWith` walk the same path. The difference is the `isEnd` check at the end.
- **Validate the whole input before changing anything**, so a rejected word leaves no half-built path.
- Cast to `unsigned char` before calling `std::tolower`.
- A trie spends **memory for speed**: every node holds 26 pointers.
- The class owns raw heap memory, so it has a destructor and **deletes its copy operations** to avoid a double free.
- Methods that only read the trie are marked `const`.

---

# 🔗 Related Implementations

⬅️ **Binary Tree** — A trie is also a tree, but each node has up to 26 children, and the path to a node is the data.

⬅️ **Hash Map** — A hash map could replace the child array, mapping each character to its child, at the cost of slower lookups per step.

🏠 Back to: **Data Structure Implementations**

🏠 Repository Home