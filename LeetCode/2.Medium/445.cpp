#include<iostream>
#include<stack>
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
        cout<<head->val<<"->";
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
Approach: Iterative Pointer Manipulation / Stack
TC: O(max(m,n)), m and n are sizes of lists
SC: O(max(m,n)), m and n are sizes of lists
*/

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        stack<int> st1,st2;
        while(l1) { st1.push(l1->val); l1=l1->next; }
        while(l2) { st2.push(l2->val); l2=l2->next; }
        ListNode* head=nullptr;
        int sum=0;
        while(!st1.empty() || !st2.empty() || sum) {
            if(!st1.empty()) { sum+=st1.top(); st1.pop(); }
            if(!st2.empty()) { sum+=st2.top(); st2.pop(); }
            head=new ListNode(sum%10,head);
            sum/=10;
        }
        return head;
    }
};

int main() {
    Solution obj;
    ListNode* l1=makeList({7,2,4,3});
    ListNode* l2=makeList({5,6,4});
    ListNode* sum=obj.addTwoNumbers(l1,l2);
    cout<<"List A : "; printList(l1);
    cout<<"List B : "; printList(l2);
    cout<<"Output : "; printList(sum);
    deleteList(l1);
    deleteList(l2);
    deleteList(sum);
    return 0;
}