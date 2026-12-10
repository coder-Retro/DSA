#include <iostream>
#include "trie.h"
using namespace std;

int main() {
    Trie t;
    cout<<"insert(\"Apple\"): "<<(t.insert("Apple")?"true":"false")<<'\n';
    cout<<"search(\"apple\"): "<<(t.search("apple")?"true":"false")<<'\n';
    cout<<"search(\"APPLE\"): "<<(t.search("APPLE")?"true":"false")<<'\n';
    cout<<"search(\"app\"): "<<(t.search("app")?"true":"false")<<'\n';
    cout<<"startsWith(\"App\"): "<<(t.startsWith("App")?"true":"false")<<'\n';
    cout<<"startsWith(\"b\"): "<<(t.startsWith("b")?"true":"false")<<'\n';
    cout<<"startsWith(\"\"): "<<(t.startsWith("")?"true":"false")<<'\n';
    cout<<"insert(\"app\"): "<<(t.insert("app")?"true":"false")<<'\n';
    cout<<"search(\"app\"): "<<(t.search("app")?"true":"false")<<'\n';
    cout<<"insert(\"don't\"): "<<(t.insert("don't")?"true":"false")<<'\n';
    cout<<"insert(\"abc123\"): "<<(t.insert("abc123")?"true":"false")<<'\n';
    cout<<"search(\"abc123\"): "<<(t.search("abc123")?"true":"false")<<'\n';
    cout<<"startsWith(\"a-b\"): "<<(t.startsWith("a-b")?"true":"false")<<'\n';
    return 0;
}