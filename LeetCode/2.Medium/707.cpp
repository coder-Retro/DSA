#include<iostream>
using namespace std;

class MyLinkedList {
    struct Node {
        int val;
        Node* next;
        Node(): val(0), next(nullptr) {}
        Node(int _val): val(_val), next(nullptr) {}
        Node(int _val, Node* _next): val(_val), next(_next) {}
    };
    Node* head;
    Node* tail;
    int len;
public:
    MyLinkedList(): head(nullptr), tail(nullptr), len(0) {}
    
    int get(int index) {
        if(index<0 || index>=len) return -1;
        Node* temp=head;
        for(int i=0;i<index;i++) temp=temp->next;
        return temp->val;
    }
    
    void addAtHead(int val) {
        if(!head) head=tail=new Node(val);
        else {
            Node* newNode=new Node(val,head);
            head=newNode;
        }
        len++;
    }
    
    void addAtTail(int val) {
        if(!tail) head=tail=new Node(val);
        else {
            tail->next=new Node(val);
            tail=tail->next;
        }
        len++;
    }
    
    void addAtIndex(int index, int val) {
        if(index<0 || index>len) return;
        if(index==0) addAtHead(val);
        else if(index==len) addAtTail(val);
        else {
            Node* prev=head;
            for(int i=0;i<index-1;i++) prev=prev->next;
            Node* newNode=new Node(val,prev->next);
            prev->next=newNode;
            len++;
        }
    }
    
    void deleteAtIndex(int index) {
        if(index<0 || index>=len) return;
        if(index==0) {
            Node* target=head;
            head=head->next;
            if(!head) tail=nullptr;
            delete target;
        } else {
            Node* prev=head;
            for(int i=0;i<index-1;i++) prev=prev->next;
            Node* target=prev->next;
            prev->next=target->next;
            if(tail==target) tail=prev;
            delete target;
        }
        len--;
    }

    ~MyLinkedList() { while(head) deleteAtIndex(0); }
};

/*
["MyLinkedList", "addAtHead", "addAtTail", "addAtIndex", "get", "deleteAtIndex", "get"]
[[], [1], [3], [1, 2], [1], [1], [1]]
*/

int main() {
    MyLinkedList* obj = new MyLinkedList();
    obj->addAtHead(1);
    obj->addAtTail(3);
    obj->addAtIndex(1,2);
    int param_1 = obj->get(1);
    obj->deleteAtIndex(1);
    int param_2 = obj->get(1);
    delete obj;
    return 0;
}