class A{
    public:
    virtual void display()=0;
    virtual ~A(){

    }
};

class B: public A{
    public:
    void display(){
        std::cout<<"Display B"<<std::endl;
    }
   ~B(){
    
    }
}

int main(){
    B* obj1=new B();
    A* obj2=new A();
    A* obj3=new B();
    obj3.display();
    delete obj3;
    return 0;
}