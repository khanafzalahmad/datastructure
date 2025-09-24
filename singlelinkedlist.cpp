#include<iostream>
#include <csignal>
#include <cstdlib>

struct Node{
    int a;
    struct Node* b;
};

class Linkedlist{
    public:
    struct Node* c;
    //struct Node* temp;

    public:
    
    static void signalHandler(int signalNum) {
        std::cout << "Caught signal " << signalNum << " (Segmentation Fault)" << '\n';
        exit(signalNum); // Exit gracefully
    }

    void createLinkedlist();
    void displayLinkedlist();
    //struct Node* displayLinkedlist(struct Node*);
};

void Linkedlist::createLinkedlist()
    {
        //std::cin>>n;
        int n=1;
        struct Node* d;
        struct Node* e;
        //c=new Node;
        //c=NULL;
        //c->b=NULL;
        //e=d=c;
        e=NULL;

        do{ 
            c=new Node;
            c->a=n;
            if(e==NULL)
            {
                e=d=c;
            }
            else{
                d->b=c;
                d=c;
            }  
             //
             // std::cout<<c->a<<'\n';
                //c->a=n;
            //std::cout<<c->b<<'\n';
            //d->b=     
            //e=c;
            //c->b=c;
            //std::cout<<c->b<<'\n';
            //c=c->b;
            n++;
        }while(n!=11);
        c=e;
    }

void Linkedlist::displayLinkedlist()
    {
        std::cout<<"HEllo"<<'\n';
        //struct Node* z;
        struct Node* t;
        t=c;
        while(t){
            std::cout<<t->a<<'\n';
            t=t->b;
        }
    }

/*struct Node* Linkedlist::displayLinkedlist(struct Node* t)
    {
        signal(SIGSEGV, Linkedlist::signalHandler);
        std::cout<<"HEllo"<<'\n';
        std::cout<<t->a<<'\n';
        //struct Node* z;
        if(t!=NULL){
            std::cout<<"t is not null"<<'\t'<<t<<'\n';
            //std::cout<<displayLinkedlist(t->b)->a
            struct Node* result=displayLinkedlist(t->b);
            std::cout<<t->a<<'\n';
            return t;
        }
        //std::cout<<"t is null"<<'\t'<<t<<'\n';   
        //std::cout<<t->a<<'\n';
        return NULL;
    }
*/
int main(){
    Linkedlist link;
    link.createLinkedlist();
    link.displayLinkedlist();
    struct Node* t;
    t=link.c;
    //struct Node* h=link.displayLinkedlist(t);
    ///link.displayLinkedlist(t);
    //std::cout<<h->a<<'\n';
    /*while(h){
        std::cout<<h->a<<'\n';
        h=h->b;
    }*/
    return 0;
}