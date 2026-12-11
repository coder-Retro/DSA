#include<iostream>
#include<string>
#include<cstdlib>
#include"trie.h"
using namespace std;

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