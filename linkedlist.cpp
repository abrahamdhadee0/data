#include<bits/stdc++.h>
using namespace std;

class Node{
    int value;
    Node* next;
    Node(int val){
        this->value=val;
        this->next=nullptr;
}
         vector<int> traversal(Node* head){
    Node* temp=head;
    vector<int> result;
    while(temp){
        result.push_back(temp->value);
        temp=temp->next;    
    }
    return result;
}
void deleteNode(Node* node){
    if(node==nullptr) return;
    Node* temp=node->next;
    node->value=temp->value;
    node->next=temp->next;
    delete temp;
}
Node* insertNode(Node* node,int val){
    if(node==nullptr) return new Node(val);
    Node* temp=node->next;
    node->next=new Node(val);
    
}
void deleteHead(Node* head){
    if(head==nullptr) return;
    Node* temp=head;
    head=head->next;
    delete temp;
}
void deleteTail(Node* head){
    if(head==nullptr) return;
    if(head->next==nullptr){
        delete head;
        return;
    }
    Node* temp=head;
    while(temp->next->next!=nullptr){
        temp=temp->next;
        delete temp->next;
        temp->next=nullptr;
    }
   void deletekthelement(Node* head, int k){
        Node* temp=head;
        int count=0;
        while(temp){
            count++;
            if(count==k){
                deleteNode(temp);
                break;
            }
            temp=temp->next;
        }
}
    insertNode(Node* node,int val,int position){
        if(node==nullptr) return new Node(val);
        Node* temp=node;
        int count=0;
        while(temp){
            count++;
            if(count==position-1){
                Node* newNode=new Node(val);
                newNode->next=temp->next;
                temp->next=newNode;
                break;
            }
            temp=temp->next;
        }
    }
}


}

int main(){

}