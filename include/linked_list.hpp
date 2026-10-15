#ifndef LIST_HPP
#define LIST_HPP

struct ListNode{
    char ingredient; //provisório
    ListNode* next;
}

struct List{
    ListNode* ini;

    void initialize();
    void destroy();
    
    void print();

    char search(int i);
    
    bool insertBeginning(char ing);
    bool insertEnd(char ing);

    void remove(int i);

    int size();

}


#endif