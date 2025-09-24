#include<iostream>

  struct ListNode {
      int val;
      ListNode *next;
      ListNode() : val(0), next(nullptr) {}
      ListNode(int x) : val(x), next(nullptr) {}
      ListNode(int x, ListNode *next) : val(x), next(next) {}
  };
 

class Solution {
    struct ListNode* head=NULL;
    
    public:
    void deleteNode(ListNode*& curr,ListNode*& prev){
        ListNode* temp=curr;
        /*if(curr->next == NULL)
        {
            curr=prev->next=curr->next;
            delete temp;
        }
        else{*/
        curr=prev->next=curr->next;
        delete temp;
        //}
        //return curr,prev;
    }

    ListNode* deleteDuplicates(ListNode* head) {
     ListNode* temp=head;

     while(temp != NULL){
        ListNode* temp1=temp->next;
        ListNode* prev=temp;

        while(temp1 != NULL)
        {
            if(temp1->val == temp->val)
            {
                deleteNode(temp1,prev);
            }

            if(temp1 == NULL)
            break;

            temp1=temp1->next;
            prev=prev->next;
        }
        temp=temp->next;
     }
     return head;
    }

    void createLinkedlist(){
        ListNode* n=new ListNode();
        ListNode* n2=new ListNode();
        ListNode* n1=new ListNode();
        
        n->val = 20;
        n->next = n1;

        n1->val = 20;
        n1->next = n2;

        n2->val = 30;
        n2->next = NULL;

        head = n;
    }

    void display()
    {
        struct ListNode* temp=head;

        while(temp){
            std::cout<<temp->val<<std::endl;
            temp=temp->next;
        }
    }

    ListNode* duplicate(){
        return deleteDuplicates(head);
    }
};

int main(){
    Solution* l=new Solution();
    l->createLinkedlist();
    std::cout<<"Befor deleting duplicate"<<std::endl;
    l->display();
    ListNode* l2=l->duplicate();
    std::cout<<"After deleting duplicate"<<std::endl;
    l->display();
    return 0;
}