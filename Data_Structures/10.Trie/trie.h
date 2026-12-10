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