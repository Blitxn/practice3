#include <iostream>
#include <chrono>
#include <random>
#include <ctime>

using namespace std;
using clk = std::chrono::high_resolution_clock;

class DLL { //A1
public:
    struct Node {
        int value;
        Node* next;
        Node* prev;  
        Node(int v, Node* nxt = nullptr, Node* prv = nullptr) {
            value = v;
            next = nxt;
            prev = prv;  
        }
    };

    Node* head;
    Node* tail;
    int n;

public:
    DLL() : head(nullptr), tail(nullptr), n(0) {}

    int size() { return n; }

    Node* get_head() { return head; }  
    Node* get_tail() { return tail; }  

    void push_front(int val) {
        Node* nNode = new Node(val, nullptr, nullptr);
        if (!head) {
            head = tail = nNode;
        } else {
            nNode->next = head;
            head->prev = nNode;
            head = nNode;
        }
        n++;
    }

    void gen_list(int count) {
        for (int i = count; i > 0; i--) push_front(i);
    }

    void erase(Node* target) {
        if (!target) return;

        if (target == head) head = head->next;
        if (target == tail) tail = tail->prev;

        if (target->prev) target->prev->next = target->next;
        if (target->next) target->next->prev = target->prev;

        delete target;
        n--;
    }

    void print() {
        Node* tmp = head;
        while (tmp) {
            cout << tmp->value << "<->";
            tmp = tmp->next;
        }
        cout << "NULL\n";
    }
    void addFront(int val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        if (head) head->prev = newNode;
        head = newNode;
    }

    void removeFront() {
        if (!head) return;
        Node* temp = head;
        head = head->next;
        if (head) head->prev = nullptr;
        delete temp;
    }
     void push_back(int val) {
        Node* nNode = new Node(val);
        if (!tail) head = tail = nNode;
        else {
            tail->next = nNode;
            nNode->prev = tail;
            tail = nNode;
        }
        n++;
    }
    void pop_back() {
        if (!tail) return;
        Node* tmp = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete tmp;
        n--;
    }

    void clear() {
        while (head) removeFront();
    }
     void dll_observe_mix(int num_ops, double ratio, string msg) {
        std::mt19937 rng(static_cast<unsigned>(time(nullptr)));
        std::uniform_real_distribution<double> dist(0.0, 1.0);

        auto t0 = clk::now();

        for (int i = 0; i < num_ops; i++) {
            double r = dist(rng); 
            if (r < ratio)
                push_back(i);
            else
                removeFront();
        }

        auto t1 = clk::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(t1 - t0);
        cout << msg << " took " << duration.count() << " nanoseconds.\n";
    }

    void dll_observe(DLL* obj, void (DLL::*method)(int), int k, string msg) {
        auto t0 = clk::now();
        (obj->*method)(k);  
        auto t1 = clk::now();

        auto duration = chrono::duration_cast<chrono::nanoseconds>(t1 - t0);
        cout << msg << " (k=" << k << "): " << duration.count() << " ns" << endl;
    }
};