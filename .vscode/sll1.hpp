#include <iostream>
#include<chrono>
using namespace std;
using clk = std::chrono::high_resolution_clock;

class SLL_HeadOnly {
private:
    struct Node {
        int value;
        Node* next;
        Node(int v, Node* nxt = nullptr) {
            value = v;
            next = nxt;
        }
    };

    Node* head;
    Node* cur;
    int n;

public:
    SLL_HeadOnly() {
        head = nullptr;
        cur = nullptr;
        n = 0;
    }

    int size() { return n; }

    void push_front(int val) {
        Node* nNode = new Node(val, nullptr);
        if (n == 0) {
            head = nNode;
        } else {
            nNode->next = head;
            head = nNode;
        }
        n++;
    }

    int pop_front() {
        if (n == 0) {
            cout << "List is empty!\n";
            return -1;
        }
        Node* temp = head;
        int val = head->value;
        head = head->next;
        delete temp;
        n--;
        return val;
    }

    void push_back(int val) {
        Node* nNode = new Node(val, nullptr);
        if (n == 0) {
            head = nNode;
        } else {
            Node* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = nNode;
        }
        n++;
    }

    int pop_back() {
        if (n == 0) {
            cout << "List is empty!\n";
            return -1;
        }
        
        int val;
        if (head->next == nullptr) {
            val = head->value;
            delete head;
            head = nullptr;
        } else {
            Node* current = head;
            while (current->next->next != nullptr) {
                current = current->next;
            }
            val = current->next->value;
            delete current->next;
            current->next = nullptr;
        }
        n--;
        return val;
    }

    void gen_list(int count) {
        for (int i = count; i > 0; i--) {
            push_front(i);
        }
    }

    void traverse() {
        if (n == 0) {
            cout << "(empty!)\n";
            return;
        }
        cur = head;
        while (cur != nullptr) {
            cout << cur->value << "->";
            cur = cur->next;
        }
        cout << "NULL\n";
    }

    void print() {
        Node* tmp = head;
        while (tmp != nullptr) {
            cout << tmp->value << "->";
            tmp = tmp->next;
        }
        cout << "\n";
    }

   void sll_observe(SLL_HeadOnly* obj, void (SLL_HeadOnly::*method)(), string msg) {
    auto t0 = clk::now();
    (obj->*method)();  // call the member function
    auto t1 = clk::now();

    auto duration = chrono::duration_cast<chrono::nanoseconds>(t1 - t0);
    cout << msg << ": " << duration.count() << " nanosecond(s)" << endl;
}
class SLL_HeadTail {
private:
    struct Node {
        int value;
        Node* next;
        Node(int v, Node* nxt = nullptr) {
            value = v;
            next = nxt;
        }
    };

    Node* head;
    Node* cur;
    Node* tail;
    int n;

public:
    SLL_HeadTail() {
        head = nullptr;
        cur = nullptr;
        tail = nullptr;
        n = 0;
    }

    int size() { return n; }

    void push_front(int val) {
        Node* nNode = new Node(val, nullptr);
        if (n == 0) {
            head = nNode;
            tail = nNode;
        } else {
            nNode->next = head;
            head = nNode;
        }
        n++;
    }

    int pop_front() {
        if (n == 0) {
            cout << "List is empty!\n";
            return -1;
        }
        Node* temp = head;
        int val = head->value;
        head = head->next;
        if (head == nullptr) { // If list becomes empty
            tail = nullptr;
        }
        delete temp;
        n--;
        return val;
    }

    void push_back(int val) {
        Node* nNode = new Node(val, nullptr);
        if (n == 0) {
            head = nNode;
            tail = nNode;
        } else {
            tail->next = nNode;
            tail = nNode;
        }
        n++;
    }

    int pop_back() {
        if (n == 0) {
            cout << "List is empty!\n";
            return -1;
        }
        
        int val;
        if (head == tail) { // Only one node
            val = head->value;
            delete head;
            head = nullptr;
            tail = nullptr;
        } else {
            // Traverse to find node before tail
            Node* current = head;
            while (current->next != tail) {
                current = current->next;
            }
            val = tail->value;
            delete tail;
            tail = current;
            tail->next = nullptr;
        }
        n--;
        return val;
    }

    void gen_list(int count) {
        for (int i = count; i > 0; i--) {
            push_front(i);
        }
    }

    void traverse() {
        if (n == 0) {
            cout << "(empty!)\n";
            return;
        }
        cur = head;
        while (cur != nullptr) {
            cout << cur->value << "->";
            cur = cur->next;
        }
        cout << "NULL\n";
    }

    void print() {
        Node* tmp = head;
        while (tmp != nullptr) {
            cout << tmp->value << "->";
            tmp = tmp->next;
        }
        cout << "\n";
    }
};
}
   void sll_observe(SLL_HeadTail* obj, void (SLL_HeadTail::*method)(), string msg) {
    auto t0 = clk::now();
    (obj->*method)();  // call the member function
    auto t1 = clk::now();