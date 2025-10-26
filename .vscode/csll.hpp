
#include <iostream>
using namespace std;

class CSLL { //A1
private:
    struct Node {
        int value;
        Node* next;
        Node(int v, Node* nxt = nullptr) : value(v), next(nxt) {}
    };
    Node* head;
    Node* tail;
    int n;

public:
    CSLL() : head(nullptr), tail(nullptr), n(0) {}

    void push_front(int val) {
        Node* nNode = new Node(val);
        if (n == 0) {
            head = tail = nNode;
            tail->next = head; 
        } else {
            nNode->next = head;
            head = nNode;
            tail->next = head; 
        }
        n++;
    }
      void push_back(int val) {
        Node* newNode = new Node(val);
        if (!tail) {
            tail = newNode;
            tail->next = tail;
        } else {
            newNode->next = tail->next;
            tail->next = newNode;
            tail = newNode;
        }
        n++;
    }

    void gen_list(int count) {
        for (int i = count; i > 0; i--)
            push_front(i);
    }
    Node* find(int val) {
        Node* tmp = head;
        while (tmp != nullptr) {
            if (tmp->value == val)
                return tmp;
            tmp = tmp->next;
        }
        return nullptr; 
    }
    void delete_with_pred(Node* pred){
        if(!pred || !pred->next) return;
        Node* toDelete = pred->next;
        pred->next = toDelete->next;
        if(toDelete == tail){
            tail = pred;
        }
        delete toDelete;
        n--;
    }
    void delete_without_pred(int val){
        if(!head) return;
        if(head->value == val){
            Node* toDelete = head;
            head = head->next;
            if(toDelete == tail){
                tail = nullptr;
            }
            delete toDelete;
            n--;
            return;
        }
        Node* pred = head;
        while(pred->next && pred->next->value != val){
            pred = pred->next;
        }
        delete_with_pred(pred);
    }
    
   void traverse_csll(int steps) {
    if (!head) {
        cout << "(empty!)\n";
        return;
    }
    Node* cur = head;
    for (int i = 0; i < steps; i++) {
        cout << cur->value << "->";
        cur = cur->next;  
    }
    cout << "...\n";  
}
    void print() {
        if (!head) {
            cout << "(empty!)\n";
            return;
        }
        Node* tmp = head;
        do {
            cout << tmp->value << "->";
            tmp = tmp->next;
        } while (tmp != head);
        cout << "\n";
    }
    
    void rotate_right_k(int k) {
        if (!head || k <= 0 || n <= 1) return;
        k = k % n;
        if (k == 0) return;

        // Find new tail (n - k - 1 steps from head)
        Node* newTail = head;
        for (int i = 0; i < n - k - 1; i++)
            newTail = newTail->next;

        head = newTail->next;
        tail = newTail;
        tail->next = head;
    }

    void csll_observe(CSLL* obj, void (CSLL::*method)(int), int k, string msg) {
        auto t0 = clk::now();
        (obj->*method)(k);
        auto t1 = clk::now();
        auto duration = chrono::duration_cast<chrono::nanoseconds>(t1 - t0);
        cout << msg << " (k=" << k << "): " << duration.count() << " ns" << endl;
    }
}; //A1
