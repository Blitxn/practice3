#include <iostream>
#include<chrono>
#include <vector>
#include <random>
#include <ctime>

using namespace std;
using clk = std::chrono::high_resolution_clock;

class SLL { //A1
public:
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
    SLL() {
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

    void gen_list(int count) {
        for (int i = count; i > 0; i--) {
            push_front(i);
        }
    }

    void traverse_sll_restart(int steps) {
    if (!head) {
        cout << "(empty!)\n";
        return;
    }
    Node* cur = head;
    for (int i = 0; i < steps; i++) {
        cout << cur->value << "->";
        cur = cur->next;
        if (!cur) cur = head;  
    }
    cout << "...\n";  
}


    void print() {
        Node* tmp = head;
        while (tmp != nullptr) {
            cout << tmp->value << "->";
            tmp = tmp->next;
        }
        cout << "\n";
    }
    void rotate_right_k(int k) {
        if (!head || k <= 0 || n <= 1) return;
        k = k % n;
        if (k == 0) return;

        // find new tail: (n - k - 1)th node
        Node* newTail = head;
        for (int i = 0; i < n - k - 1; i++)
            newTail = newTail->next;

        Node* newHead = newTail->next;
        Node* newTailNext = newHead;

        // find old tail (O(n))
        Node* tmp = newHead;
        while (tmp->next)
            tmp = tmp->next;
        tmp->next = head;

        newTail->next = nullptr;
        head = newHead;
        tail = newTail;
    }
    void erase_no_pred(Node* target) {
        if (!head || !target) return;
        if (target == head) { head = head->next; delete target; return; }

        Node* pred = head;
        while (pred && pred->next != target) pred = pred->next;
        if (!pred) return;

        pred->next = target->next;
        if (target == tail) tail = pred;
        delete target;
    }

    // ---- Erase with known predecessor (O(1)) ----
    void erase_with_pred(Node* pred, Node* target) {
        if (!pred || !target) return;
        pred->next = target->next;
        if (target == tail) tail = pred;
        delete target;
    }

void addFront(int val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
        n++;
    }

    void removeFront() {
        if (!head) return;
        Node* temp = head;
        head = head->next;
        delete temp;
        n--;
    }
    void push_back(int val) {
        Node* nNode = new Node(val);
        if (!tail) head = tail = nNode;
        else {
            tail->next = nNode;
            tail = nNode;
        }
        n++;
    }

    void pop_back() {
        if (!head) return;
        if (head == tail) { delete head; head = tail = nullptr; n--; return; }

        Node* cur = head;
        while (cur->next != tail) cur = cur->next;
        delete tail;
        tail = cur;
        tail->next = nullptr;
        n--;
    }

    void sll_observe_mix(int operations, double push_back_ratio, string msg) {
        std::mt19937 rng(42);
        std::uniform_real_distribution<> dist(0.0, 1.0);

        auto t0 = clk::now();
        for (int i = 0; i < operations; i++) {
            double r = dist(rng);
            if (r < push_back_ratio) push_back(i);
            else removeFront();
        }
        auto t1 = clk::now();

        auto duration = chrono::duration_cast<chrono::nanoseconds>(t1 - t0);
        cout << msg << " (" << operations << " ops): "
             << duration.count() << " ns" << endl;
    }
      

    void clear() {
        while (head) removeFront();
    }
};

class UndoArray {
private:
    struct Action { int id; };
    std::vector<Action> actions;
public:
    void push(int id) { actions.push_back({id}); }
    bool undo() { 
        if(actions.empty()) return false; 
        actions.pop_back(); 
        return true; 
    }
    int size() { return actions.size(); }
     void clear() { actions.clear(); } 

void sll_observe(SLL* obj, void (SLL::*method)(int), int k, string msg) {
    auto t0 = clk::now();
    (obj->*method)(k);  
    auto t1 = clk::now();

    auto duration = chrono::duration_cast<chrono::nanoseconds>(t1 - t0);
    cout << msg << " (k=" << k << "): " << duration.count() << " ns" << endl;
}


};
