#ifndef NODE
#define NODE    

struct Node{
    int value;
    Node* next;
};

struct DNode{
    int value;
    DNode* prev;
    DNode* next;
};

#endif
