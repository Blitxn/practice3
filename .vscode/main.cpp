

#include <iostream>
#include <chrono>
#include "sll.hpp"
#include "csll.hpp"
#include "dll.hpp"
#include <vector>


using namespace std;
using clk = chrono::high_resolution_clock;

int main() {
    const int COUNT = 10000; 
    const int STEPS = 10000; 
    SLL sll;
    CSLL csll;

    sll.gen_list(COUNT);
    csll.gen_list(COUNT);

    
    auto t0_sll = clk::now();
    sll.traverse_sll_restart(STEPS);
    auto t1_sll = clk::now();
    auto duration_sll = chrono::duration_cast<chrono::microseconds>(t1_sll - t0_sll).count();
    cout << "Non-circular SLL :  " << duration_sll << " microseconds.\n";

   
    auto t0_csll = clk::now();
    csll.traverse_csll(STEPS);
    auto t1_csll = clk::now();
    auto duration_csll = chrono::duration_cast<chrono::microseconds>(t1_csll - t0_csll).count();
    cout << " CSLL : " << duration_csll << " microseconds.\n";

     const int TESTS = 5;           // number of random nodes to test

    
    csll.gen_list(COUNT);

    cout << "--- CSLL Deletion Timing ---\n";

    vector<int> random_nodes;
    for (int i = 0; i < TESTS; ++i)
        random_nodes.push_back(rand() % COUNT + 1); // random node values

    for (int val : random_nodes) {
        auto node = csll.find(val);
        auto pred = csll.find(val - 1); // predecessor

        // Case 1: delete with predecessor (O(1))
        auto t0_case1 = clk::now();
        csll.delete_with_pred(pred);
        auto t1_case1 = clk::now();
        auto duration1 = chrono::duration_cast<chrono::nanoseconds>(t1_case1 - t0_case1).count();

        // Re-insert node to maintain same list for Case 2
        csll.push_back(val);
        node = csll.find(val);          // refresh node pointer

        // Case 2: delete without predecessor 
        auto t0_case2 = clk::now();
        csll.delete_without_pred(val);
        auto t1_case2 = clk::now();
        auto duration2 = chrono::duration_cast<chrono::nanoseconds>(t1_case2 - t0_case2).count();

        cout << "Node " << val 
             << ": Case1 = " << duration1 << " ns, "
             << "Case2 = " << duration2 << " ns\n";
    }
    const int n = 1000;  // Number of nodes in the list
    int k_small = 1;
    int k_medium = n / 2;
    int k_large = n - 1;

    cout << "=== SLL Rotate Right Performance ===" << endl;

    // --- Case 1: Small k ---
    {
        SLL list;
        list.gen_list(n);
        list.sll_observe(&list, &SLL::rotate_right_k, k_small, "Small k");
    }

    // --- Case 2: Medium k ---
    {
        SLL list;
        list.gen_list(n);
        list.sll_observe(&list, &SLL::rotate_right_k, k_medium, "Medium k");
    }

    // --- Case 3: Large k ---
    {
        SLL list;
        list.gen_list(n);
        list.sll_observe(&list, &SLL::rotate_right_k, k_large, "Large k");
    }

    const int n = 1000;  // number of nodes
    int k_small = 1;
    int k_medium = n / 2;
    int k_large = n - 1;

    cout << "=== CSLL Rotate Right Performance ===" << endl;

    // --- Small k ---
    {
        CSLL list;
        list.gen_list(n);
        list.csll_observe(&list, &CSLL::rotate_right_k, k_small, "Small k");
    }

    // --- Medium k ---
    {
        CSLL list;
        list.gen_list(n);
        list.csll_observe(&list, &CSLL::rotate_right_k, k_medium, "Medium k");
    }

    // --- Large k ---
    {
        CSLL list;
        list.gen_list(n);
        list.csll_observe(&list, &CSLL::rotate_right_k, k_large, "Large k");
    }
    DLL dll;
    dll.gen_list(5);  // create DLL: 1<->2<->3<->4<->5

    cout << "Original DLL:\n";
    dll.print();

    // Erase head
    DLL::Node* head_node = dll.get_head();
    dll.erase(head_node);
    cout << "After erasing head:\n";
    dll.print();

    // Erase tail
    DLL::Node* tail_node = dll.get_tail();
    dll.erase(tail_node);
    cout << "After erasing tail:\n";
    dll.print();

    // Erase middle node (value 3)
    DLL::Node* mid_node = dll.get_head();
    while (mid_node && mid_node->value != 3) mid_node = mid_node->next;
    dll.erase(mid_node);
    cout << "After erasing middle node (3):\n";
    dll.print();
    
    const int N = 100000; // large list to see time difference
    SLL sll;

    // --- Generate list ---
    sll.gen_list(N);

    // --- Find middle node ---
    SLL::Node* mid = nullptr;
    SLL::Node* pred = nullptr;
    
    // Access head via your class (we have no public getter, so assume we can modify SLL to add get_head)
    // Or just use the internal nodes directly if main is in same file
    mid = sll.head; // if head is private, you need a getter like: Node* get_head() { return head; }
    for (int i = 0; i < N / 2; i++) {
        pred = mid;
        mid = mid->next;
    }

    // --- Measure erase without predecessor ---
    auto t0 = clk::now();
    sll.erase_no_pred(mid);
    auto t1 = clk::now();
    auto duration1 = chrono::duration_cast<chrono::nanoseconds>(t1 - t0);
    cout << "Erase without predecessor (O(n)): " << duration1.count() << " ns\n";

    // --- Rebuild list for fair comparison ---
    sll.gen_list(N);
    mid = sll.head; // reset
    pred = nullptr;
    for (int i = 0; i < N / 2; i++) {
        pred = mid;
        mid = mid->next;
    }

    // --- Measure erase with known predecessor ---
    t0 = clk::now();
    sll.erase_with_pred(pred, mid);
    t1 = clk::now();
    auto duration2 = chrono::duration_cast<chrono::nanoseconds>(t1 - t0);
    cout << "Erase with known predecessor (O(1)): " << duration2.count() << " ns\n";
    const int N = 100000; // number of items for timing test
    SLL sll;
    DLL dll;

    cout << "=== Recent Items Tray: Add/Remove at Front ===" << endl;

    // ------------------------------
    // Measure SLL performance
    // ------------------------------
    auto t0 = clk::now();
    for (int i = 0; i < N; i++) sll.addFront(i);
    for (int i = 0; i < N; i++) sll.removeFront();
    auto t1 = clk::now();

    auto sll_time = chrono::duration_cast<chrono::microseconds>(t1 - t0).count();
    cout << "SLL total time: " << sll_time << " ms " << endl;

    // ------------------------------
    // Measure DLL performance
    // ------------------------------
    t0 = clk::now();
    for (int i = 0; i < N; i++) dll.addFront(i);
    for (int i = 0; i < N; i++) dll.removeFront();
    t1 = clk::now();

    auto dll_time = chrono::duration_cast<chrono::microseconds>(t1 - t0).count();
    cout << "DLL total time: " << dll_time << " ms" << endl;

    // ------------------------------
    // Result discussion
    // ------------------------------
    cout << "\nEach SLL node = 1 pointer (next)  lighter and simpler." << endl;
    cout << "Each DLL node = 2 pointers (next + prev) more memory, more rewiring." << endl;

    if (sll_time < dll_time)
        cout << "\nPrediction confirmed: SLL faster for add/remove at front." << endl;
    else
        cout << "\nUnexpected: DLL was faster check pointer or memory alignment effects." << endl;

   const int totalOps = 1000000;  
    SLL sllHistory;
    UndoArray arrHistory;

    int pushCount = 0, undoCount = 0;

    // ---------- SLL Undo History ----------
    auto t0 = clk::now();
    for (int i = 1; i <= totalOps; ++i) {
        if (i % 5 != 0) {          // 80% push
            sllHistory.addFront(i);
            pushCount++;
        } else {                    // 20% undo
            sllHistory.removeFront();
            undoCount++;
        }
    }
    auto t1 = clk::now();
    auto duration_sll = chrono::duration_cast<chrono::microseconds>(t1 - t0);

    cout << "[SLL] Pushes: " << pushCount << ", Undos: " << undoCount << "\n";
    cout << "[SLL] Final size: " << sllHistory.size() << "\n";
    cout << "[SLL] Elapsed time: " << duration_sll.count() << " us\n";

    sllHistory.clear();

    // ---------- Dynamic Array Undo History ----------
    pushCount = 0; undoCount = 0;
    t0 = clk::now();
    for (int i = 1; i <= totalOps; ++i) {
        if (i % 5 != 0) {
            arrHistory.push(i);
            pushCount++;
        } else {
            arrHistory.undo();
            undoCount++;
        }
    }
    t1 = clk::now();
    auto duration_arr = chrono::duration_cast<chrono::microseconds>(t1 - t0);

    cout << "[Array] Pushes: " << pushCount << ", Undos: " << undoCount << "\n";
    cout << "[Array] Final size: " << arrHistory.size() << "\n";
    cout << "[Array] Elapsed time: " << duration_arr.count() << " us\n";

    arrHistory.clear();

const int NUM_OPS = 10000;
const double PUSH_RATIO = 0.7; // 70% push_back, 30% pop_front


    // 1. SLL with head only
    SLL s_head_only;
    cout << "[1] SLL (head only):\n";
    s_head_only.tail = nullptr; 
    s_head_only.sll_observe_mix(NUM_OPS, PUSH_RATIO, "SLL head-only");

    // 2. SLL with head + tail
    SLL s_head_tail;
    cout << "\n[2] SLL (head + tail):\n";
    s_head_tail.tail = nullptr; 
    s_head_tail.sll_observe_mix(NUM_OPS, PUSH_RATIO, "SLL head+tail");

    // 3. DLL with head + tail
    DLL d;
    cout << "\n[3] DLL (head + tail):\n";
    d.dll_observe_mix(NUM_OPS, PUSH_RATIO, "DLL head+tail");

    return 0;
}
