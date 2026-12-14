#include<iostream>
#include<unordered_map>
using namespace std;

/*
Constructor:
Approach: Member Initialization / Memory Allocation
TC: O(1)
SC: O(1)

get:
Approach: Hashing / Pointer Manipulation
TC: O(1)
SC: O(1)

put:
Approach: Hashing / Pointer Manipulation
TC: O(1)
SC: O(1)
*/

class LRUCache {
    struct ListNode {
        int key;
        int val;
        ListNode* prev;
        ListNode* next;
        ListNode(int _key,int _val): key(_key), val(_val), prev(nullptr), next(nullptr) {}
    };
    ListNode* head;
    ListNode* tail;
    int cap;
    int len;
    unordered_map<int,ListNode*> mapper;
    void bringToFront(int key) {
        ListNode* node=mapper[key];
        if(node->prev) node->prev->next=node->next;
        if(node->next) node->next->prev=node->prev;
        node->prev=head;
        node->next=head->next;
        node->prev->next=node;
        node->next->prev=node;
    }
    void dropLRU() {
        ListNode* target=tail->prev;
        target->prev->next=target->next;
        target->next->prev=target->prev;
        mapper.erase(target->key);
        delete target;
    }
public:
    LRUCache(int capacity) {
        head=new ListNode(-1,-1);
        tail=new ListNode(-1,-1);
        head->next=tail;
        tail->prev=head;
        cap=capacity;
        len=0;
    }
    
    int get(int key) {
        auto it=mapper.find(key);
        if(it==mapper.end()) return -1;
        bringToFront(key);
        return it->second->val;
    }
    
    void put(int key, int val) {
        auto it=mapper.find(key);
        if(it!=mapper.end()) {
            bringToFront(key);
            it->second->val=val;
        } else {
            if(len==cap) dropLRU();
            else len++;
            ListNode* node=new ListNode(key,val);
            mapper[key]=node;
            bringToFront(key);
        }
    }

    ~LRUCache() {
        while(head) {
            ListNode* target=head;
            head=head->next;
            delete target;
        }
    }
};

int main() {
    LRUCache* obj=new LRUCache(2);
    obj->put(1,1);
    obj->put(2,2);
    cout<<obj->get(1)<<'\n';
    obj->put(3,3);
    cout<<obj->get(2)<<'\n';
    obj->put(4,4);
    cout<<obj->get(1)<<'\n';
    cout<<obj->get(3)<<'\n';
    cout<<obj->get(4)<<'\n';
    delete obj;
    return 0;
}