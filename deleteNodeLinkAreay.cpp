
#include<iostream>
using namespace std;

struct ListNode {
      int val;
      struct ListNode *next;
  };
 
struct ListNode* modifiedList(int* nums, int numsSize, struct ListNode* head) {
    struct ListNode* prev=head;
    struct ListNode* tmp=head;
    int flag;
    
    //std::cout << "Visiting node with value: " << tmp->val << std::endl;

    while(tmp)
    {
        for(int i=0;i<numsSize;i++)
        {
            //1
            //121
            std::cout << "Visiting node with value: " << tmp->val << std::endl;

            if(nums[i]==tmp->val)
            {
                if(prev==head)
                {
                  std::cout << "if(prev==head) isiting node with value: " << tmp->val << std::endl;
                  prev=tmp=head=head->next;
                  std::cout << "tmp->val"<<tmp->val<<endl;
                  //flag=0;
                  //prev=head;
                  //tmp=tmp->next;
                  //continue;  
                }
                else
                {
                    std::cout << "else if(prev==head) visiting node with value: " << tmp->val << std::endl;
                    //flag=1;
                    prev->next=tmp->next;
                    tmp=tmp->next;
                    //continue;
                }
                //struct ListNode* tmp=head;
            }
        }
        //if(prev==head)
        //continue;
        
        
        std::cout << "Visiting node with value: " << tmp->val << std::endl;
        
        prev=tmp;
        tmp=tmp->next;

    }
    return head;
}

int main(){
    int nums[]={1};
    struct ListNode* head=new ListNode;
    head->val=1;
    struct ListNode* tmp=new ListNode;
    tmp->val=2;
    head->next=tmp;
    struct ListNode* tmp1=new ListNode;
    tmp1->val=1;
    tmp->next=tmp1;

    tmp1->next=NULL;

    struct ListNode* result=modifiedList(nums,1,head);
    while(result){
        cout<<result->val<<endl;
        result=result->next;
    }
    return 0;
}