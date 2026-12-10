#include<iostream>
#include<string>
using namespace std;

/*
Constructor:
Approach: Trie / Allocate root node
TC: O(1)
SC: O(1)

addWord:
Approach: Trie / Pointer Traversal
TC: O(l), l is the length of word
SC: O(l), l is the length of word

searchWord:
Approach: Trie / DFS / Recursion
TC: O(26ᵏ * l), k and l are the number of '.' and the length of word
SC: O(d), d is the depth of recursion stack
*/

class WordDictionary {
    struct Node {
        Node* next[26]={nullptr};
        bool endOfWord=false;
        ~Node() { for(auto child:next) delete child; }
    };
    Node* root;
    bool dfs(const string& word, int i, Node* node) {
        if(!node) return false;
        if(i==(int)word.size()) return node->endOfWord;
        if(word[i]=='.') {
            for(auto child:node->next)
                if(child && dfs(word,i+1,child)) return true;
            return false;
        }
        return dfs(word,i+1,node->next[word[i]-'a']);
    }
public:
    WordDictionary(): root(new Node()) {}
    
    void addWord(string word) {
        Node* curr=root;
        for(char ch:word) {
            if(!curr->next[ch-'a']) curr->next[ch-'a']=new Node;
            curr=curr->next[ch-'a'];
        }
        curr->endOfWord=true;
    }
    
    bool search(string word) { return dfs(word,0,root); }

    ~WordDictionary() { delete root; }
};

int main() {
    WordDictionary* obj = new WordDictionary();
    obj->addWord("bad");
    obj->addWord("dad");
    obj->addWord("mad");
    cout << (obj->search("pad")?"true":"false") << '\n';  // false
    cout << (obj->search("bad")?"true":"false") << '\n';  // true
    cout << (obj->search(".ad")?"true":"false") << '\n';  // true
    cout << (obj->search("b..")?"true":"false") << '\n';  // true
    delete obj;
    return 0;
}