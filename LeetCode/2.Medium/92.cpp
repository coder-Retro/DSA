#include<iostream>
#include<initializer_list>
using namespace std;

// Helper Definitions & Functions
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};
ListNode* makeList(initializer_list<int> lis) {
    ListNode dummy(0);
    ListNode* temp=&dummy;
    for(int i:lis) {
        temp->next=new ListNode(i);
        temp=temp->next;
    }
    return dummy.next;
}
void printList(ListNode* head) {
    while(head) {
        cout<<head->val<<" ";
        head=head->next;
    }
    cout<<"NULL\n";
}
void deleteList(ListNode*& head) {
    while(head) {
        ListNode* target=head;
        head=head->next;
        delete target;
    }
}

/*
Approach: Three Pointers
TC: O(n)
SC: O(1)
*/

class Solution {
    void revList(ListNode* before,ListNode* after) {
        ListNode* prev=after;
        ListNode* curr=before->next;
        while(curr!=after) {
            ListNode* next=curr->next;
            curr->next=prev;
            prev=curr;
            curr=next;
        }
        before->next=prev;
    }
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        ListNode dummy(0,head);
        ListNode* before=&dummy;
        ListNode* after=&dummy;
        for(int i=0;i<left-1;i++) before=before->next;
        for(int i=0;i<=right;i++) after=after->next;
        revList(before,after);
        return dummy.next;
    }
};

int main() {
    Solution obj;
    ListNode* head=makeList({1,2,3,4,5});
    int left=2;
    int right=4;
    head=obj.reverseBetween(head, left, right);
    printList(head);
    deleteList(head);
    return 0;
}