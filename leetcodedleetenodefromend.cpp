/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        if(!head) return nullptr;
        if(head->next==nullptr){
            delete head;
            return nullptr;
        }
        ListNode* temp=head;
        int count=0;
        int len=0;
        while(temp){
            temp=temp->next;
            len++;
        }
        temp=head;
        if(len == n) {
            ListNode* del = head;
            head = head->next;
            delete del;
            return head;
        }
        while(temp){
            count++;
            if(count==(len-n)){
                temp->next=temp->next->next;
                break;
            }
            temp=temp->next;
        }
        return head;
    }
};