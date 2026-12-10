#include<iostream>
#include<string>
using namespace std;

/*
Constructor:
Approach: Trie / Allocate root node
TC: O(1)
SC: O(1)

insert:
Approach: Trie / Pointer Traversal
TC: O(l), l is the length of word
SC: O(l), l is the length of word

search:
Approach: Trie / Pointer Traversal
TC: O(l), l is the length of word
SC: O(1)

startsWith:
Approach: Trie / Pointer Traversal
TC: O(l), l is the length of prefix
SC: O(1)
*/

class Trie {
    struct Node {
        Node* next[26]={nullptr};
        bool isEnd=false;
        ~Node() { for(auto child:next) delete child; }
    };
    Node* root;
    Node* walk(const string& word) {
        Node* curr=root;
        for(char ch:word) {
            curr=curr->next[ch-'a'];
            if(!curr) return nullptr;
        }
        return curr;
    }
public:
    Trie(): root(new Node) {}
    
    void insert(string word) {
        Node* curr=root;
        for(char ch:word) {
            if(!curr->next[ch-'a']) curr->next[ch-'a']=new Node;
            curr=curr->next[ch-'a'];
        }
        curr->isEnd=true;
    }
    
    bool search(string word) {
        Node* node=walk(word);
        return node?node->isEnd:false;
    }
    
    bool startsWith(string prefix) { return walk(prefix)!=nullptr; }

    ~Trie() { delete root; }
};

int main() {
    Trie* obj = new Trie();
    obj->insert("apple");
    cout << boolalpha;
    cout << obj->search("apple") << endl;      // true
    cout << obj->search("app") << endl;        // false
    cout << obj->startsWith("app") << endl;    // true
    obj->insert("app");
    cout << obj->search("app") << endl;        // true
    delete obj;
    return 0;
}