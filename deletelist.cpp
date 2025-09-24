#include<iostream>

struct Node{
    int num;
    struct Node* next;
};

class Linklist{
    struct Node* head=NULL;

    public:
    void createLinkedlist(){
        Node* n=new Node();
        Node* n2=new Node();
        Node* n1=new Node();
        
        n->num = 20;
        n->next = n1;

        n1->num = 20;
        n1->next = n2;

        n2->num = 30;
        n2->next = NULL;

        head = n;

        /*n=NULL;
        n1=NULL;
        n2=NULL;
        head->next=n;
        head->num=10;
        head->next->next=n1;
        head->next->num=20;
        head->next->next->next=n2;
        head->next->next->num=30;
        head->next->next->next->next=NULL;
        */
        
        /*n=head;
        n->next=n1;
        n->num=10;
        n1->next=n2;
        n1->num=20;
        n2->next=NULL;
        n2->num=30;*/            
    }

    void deleteBeg(){
        struct Node* temp=head;

        if(temp != NULL)
        {
            head = temp->next;
        }

        delete temp;
    }

    void deleteeNd(){
        
    }

    void display()
    {
        struct Node* temp=head;

        while(temp){
            std::cout<<temp->num<<std::endl;
            temp=temp->next;
        }
    }

};

int main(){
    Linklist* l=new Linklist();
    l->createLinkedlist();
    l->display();
    return 0;
 //head->next=n;   
}