// =====================================================================
//  LINKED LIST NOTES (Striver A2Z): Singly + Doubly, all in one file
// =====================================================================
//  How to run:
//      g++ -std=c++17 linked_list_notes.cpp -o ll
//      ./ll
//
//  The file has two separate sections so names don't clash:
//      namespace SLL  -> Singly Linked List  (each node knows only "next")
//      namespace DLL  -> Doubly Linked List  (each node knows "next" and "back")
//  Each section has its own Node, its own functions and its own demo().
//  main() at the very bottom runs both demos.
//
//  Golden rules (true for both):
//   1. Any function that can change the head must RETURN the head,
//      and you must write:  head = func(head, ...);
//   2. Always handle the empty list (head == nullptr) first.
//   3. Always handle the one-node list.
//   4. Never touch ->next or ->back of a nullptr (that crashes).
//   5. After unlinking a node, call delete on it (otherwise memory leaks).
// =====================================================================

#include <bits/stdc++.h>
using namespace std;


// =====================================================================
//                         PART 1: SINGLY LINKED LIST
// =====================================================================
//   head -> [10 | *] -> [20 | *] -> [30 | NULL]
//   Each node = data + address of the next node.
//   The last node's next is nullptr (means "list ends here").
//   No random access: to reach the 5th node you walk from the head. O(n).
// =====================================================================
namespace SLL {

// ---------- The node ----------
struct Node {
    int data;       // the value stored
    Node* next;     // address of the next node (nullptr if last)

    Node(int d) : data(d), next(nullptr) {}          // node with no next yet
    Node(int d, Node* n) : data(d), next(n) {}       // node that already points to n
};

// ---------- Topic 1: Introduction (array -> linked list) ----------
// Make the head from the first element, then keep adding nodes at the end.
Node* convertArr2LL(const vector<int>& arr) {
    if (arr.empty()) return nullptr;            // empty array = empty list

    Node* head = new Node(arr[0]);
    Node* mover = head;                         // mover walks, head stays fixed

    for (int i = 1; i < (int)arr.size(); i++) {
        Node* temp = new Node(arr[i]);
        mover->next = temp;                     // link last node to the new one
        mover = temp;                           // move forward
    }
    return head;
}

// ---------- Topic 2: Traversal (print the list) ----------
// Use a temp pointer so the real head never moves.
void print(Node* head) {
    for (Node* temp = head; temp != nullptr; temp = temp->next)
        cout << temp->data << " ";
    cout << "\n";
}

// ---------- Topic 12: Length of the list ----------
int length(Node* head) {
    int cnt = 0;
    for (Node* temp = head; temp != nullptr; temp = temp->next) cnt++;
    return cnt;
}

// ---------- Topic 13: Search a value ----------
bool search(Node* head, int val) {
    for (Node* temp = head; temp != nullptr; temp = temp->next)
        if (temp->data == val) return true;
    return false;
}

// ---------- Practice: sum of all nodes ----------
int sumOfNodes(Node* head) {
    int sum = 0;
    for (Node* temp = head; temp != nullptr; temp = temp->next) sum += temp->data;
    return sum;
}

// ---------- Practice: count even values ----------
int countEven(Node* head) {
    int cnt = 0;
    for (Node* temp = head; temp != nullptr; temp = temp->next)
        if (temp->data % 2 == 0) cnt++;
    return cnt;
}

// ---------- Topics 3 + 5: Delete head (O(1)) ----------
// Move head one step forward, then free the old head.
Node* deleteHead(Node* head) {
    if (head == nullptr) return head;           // empty list: nothing to do
    Node* temp = head;
    head = head->next;
    delete temp;
    return head;                                // new head
}

// ---------- Topic 6: Delete tail (O(n)) ----------
// We must stop at the SECOND LAST node, because it must now point to nullptr.
Node* deleteTail(Node* head) {
    if (head == nullptr || head->next == nullptr) {   // 0 or 1 node
        delete head;                                  // delete on nullptr is safe
        return nullptr;
    }
    Node* temp = head;
    while (temp->next->next != nullptr) temp = temp->next;  // stop at second last
    delete temp->next;                          // free the last node
    temp->next = nullptr;                       // second last becomes the tail
    return head;
}

// ---------- Topic 7: Delete the Kth node (K counted from 1) ----------
// Keep a prev pointer so prev can skip over the node being deleted.
Node* deleteK(Node* head, int k) {
    if (head == nullptr) return head;
    if (k == 1) return deleteHead(head);        // deleting the head

    int cnt = 0;
    Node* temp = head;
    Node* prev = nullptr;
    while (temp != nullptr) {
        cnt++;
        if (cnt == k) {
            prev->next = temp->next;            // skip over temp
            delete temp;
            break;
        }
        prev = temp;
        temp = temp->next;
    }
    return head;                                // if k is too big, list is unchanged
}

// ---------- Topic 8: Delete the first node having value X ----------
// Same as deleteK, but the check is on the value instead of the position.
Node* deleteByValue(Node* head, int val) {
    if (head == nullptr) return head;
    if (head->data == val) return deleteHead(head);

    Node* temp = head;
    Node* prev = nullptr;
    while (temp != nullptr) {
        if (temp->data == val) {
            prev->next = temp->next;
            delete temp;
            break;                              // only the first match
        }
        prev = temp;
        temp = temp->next;
    }
    return head;
}

// ---------- Topics 4 + 9: Insert at head (O(1)) ----------
Node* insertHead(Node* head, int val) {
    return new Node(val, head);                 // new node points to the old head
}

// ---------- Topic 10: Insert at tail (O(n)) ----------
Node* insertTail(Node* head, int val) {
    Node* newNode = new Node(val);
    if (head == nullptr) return newNode;        // empty list: new node is the head
    Node* temp = head;
    while (temp->next != nullptr) temp = temp->next;   // go to the last node
    temp->next = newNode;
    return head;
}

// ---------- Topic 11: Insert at Kth position (new node becomes Kth) ----------
// Stop one node BEFORE position k, then put the new node after it.
// Order matters: new node points forward FIRST, then previous points to new.
Node* insertK(Node* head, int val, int k) {
    if (head == nullptr) return (k == 1) ? new Node(val) : head;
    if (k == 1) return new Node(val, head);

    int cnt = 0;
    Node* temp = head;
    while (temp != nullptr) {
        cnt++;
        if (cnt == k - 1) {                         // temp is the node before position k
            temp->next = new Node(val, temp->next); // new node points forward, then temp points to new
            break;
        }
        temp = temp->next;
    }
    return head;
}

// ---------- Topic 12 (Striver list): Insert before value X ----------
// We look one step ahead (temp->next->data) so temp stops just before the target.
Node* insertBeforeValue(Node* head, int newVal, int target) {
    if (head == nullptr) return head;
    if (head->data == target) return new Node(newVal, head);   // target is the head

    Node* temp = head;
    while (temp->next != nullptr) {
        if (temp->next->data == target) {
            temp->next = new Node(newVal, temp->next);         // squeeze between
            break;
        }
        temp = temp->next;
    }
    return head;
}

// ---------- Cleanup: free every node (avoids memory leaks) ----------
void freeList(Node* head) {
    while (head != nullptr) head = deleteHead(head);
}

// ---------- Demo: runs every singly linked list function ----------
void demo() {
    cout << "==================================================\n";
    cout << "           SINGLY LINKED LIST DEMO\n";
    cout << "==================================================\n";

    Node* head = convertArr2LL({2, 5, 8, 12});
    cout << "Built from {2,5,8,12}      : "; print(head);
    cout << "Length                     : " << length(head) << "\n";
    cout << "Sum of nodes               : " << sumOfNodes(head) << "\n";
    cout << "Count of even nodes        : " << countEven(head) << "\n";
    cout << "Search 8                   : " << (search(head, 8) ? "found" : "not found") << "\n";
    cout << "Search 7                   : " << (search(head, 7) ? "found" : "not found") << "\n";
    freeList(head);

    // Start a fresh list for the delete / insert operations
    head = convertArr2LL({1, 2, 3, 4, 5});
    cout << "\nFresh list                 : "; print(head);

    head = deleteK(head, 3);
    cout << "deleteK(3)                 : "; print(head);          // 1 2 4 5

    head = deleteByValue(head, 4);
    cout << "deleteByValue(4)           : "; print(head);          // 1 2 5

    head = insertHead(head, 0);
    cout << "insertHead(0)              : "; print(head);          // 0 1 2 5

    head = insertTail(head, 9);
    cout << "insertTail(9)              : "; print(head);          // 0 1 2 5 9

    head = insertK(head, 7, 3);
    cout << "insertK(7, k=3)            : "; print(head);          // 0 1 7 2 5 9

    head = insertBeforeValue(head, 6, 5);
    cout << "insertBeforeValue(6, 5)    : "; print(head);          // 0 1 7 2 6 5 9

    head = deleteHead(head);
    cout << "deleteHead                 : "; print(head);          // 1 7 2 6 5 9

    head = deleteTail(head);
    cout << "deleteTail                 : "; print(head);          // 1 7 2 6 5

    cout << "Final length               : " << length(head) << "\n";
    freeList(head);
    cout << "\n";
}

} // namespace SLL


// =====================================================================
//                         PART 2: DOUBLY LINKED LIST
// =====================================================================
//   nullptr <- [10] <-> [20] <-> [30] -> nullptr
//              head              tail
//   Each node = data + next + back (the previous node).
//   Head's back is nullptr. Tail's next is nullptr.
//
//   BIG RULE: every link needs TWO assignments (one for next, one for back).
//   Forget one and the list breaks when you walk the other direction.
//
//   Big advantage over singly: given a pointer to a node, you can delete it
//   without searching for the previous node, because the node knows it (back).
// =====================================================================
namespace DLL {

// ---------- The node ----------
struct Node {
    int data;
    Node* next;     // node after this one
    Node* back;     // node before this one

    Node(int d) : data(d), next(nullptr), back(nullptr) {}
    Node(int d, Node* n, Node* b) : data(d), next(n), back(b) {}
};

// ---------- Helpers: print both ways, find tail, find node ----------
void printForward(Node* head) {
    for (Node* t = head; t != nullptr; t = t->next) cout << t->data << " ";
    cout << "\n";
}

void printBackward(Node* tail) {
    for (Node* t = tail; t != nullptr; t = t->back) cout << t->data << " ";
    cout << "\n";
}

// Walk to the last node (returns nullptr for an empty list)
Node* getTail(Node* head) {
    if (head == nullptr) return nullptr;
    Node* t = head;
    while (t->next != nullptr) t = t->next;
    return t;
}

// Print forward AND backward. If both look right, every link is correct.
void showBoth(const string& label, Node* head) {
    cout << label << "\n";
    cout << "    forward : "; printForward(head);
    cout << "    backward: "; printBackward(getTail(head));
}

// Find the node holding a value (used to get a pointer to a node for testing)
Node* findNode(Node* head, int val) {
    for (Node* t = head; t != nullptr; t = t->next)
        if (t->data == val) return t;
    return nullptr;
}

// ---------- Topic 1: Manually build a DLL (no loop) ----------
// Shows how links work: for each pair, set next AND back.
Node* buildManually() {
    Node* head = new Node(5);
    Node* b = new Node(15);
    Node* c = new Node(25);
    Node* d = new Node(35);

    head->next = b;  b->back = head;    // 5  <-> 15
    b->next = c;     c->back = b;       // 15 <-> 25
    c->next = d;     d->back = c;       // 25 <-> 35
    return head;
}

// ---------- Topic 4: Convert array to DLL ----------
// Same idea as singly, but each new node also gets its back pointer set.
Node* convertArr2DLL(const vector<int>& arr) {
    if (arr.empty()) return nullptr;            // avoids reading arr[0] of an empty vector

    Node* head = new Node(arr[0]);
    Node* prev = head;                          // always the last node built so far

    for (int i = 1; i < (int)arr.size(); i++) {
        Node* temp = new Node(arr[i], nullptr, prev);   // back = prev
        prev->next = temp;                              // prev points forward to temp
        prev = temp;                                    // move forward
    }
    return head;
}

// ---------- Topic 12: Delete head (O(1)) ----------
Node* deleteHead(Node* head) {
    if (head == nullptr) return nullptr;        // empty list

    Node* temp = head;
    head = head->next;                          // move head forward
    if (head != nullptr) head->back = nullptr;  // new head has nothing before it
    delete temp;                                // (also covers one-node list: head becomes nullptr)
    return head;
}

// ---------- Topic 5: Delete tail (O(n)) ----------
Node* deleteTail(Node* head) {
    if (head == nullptr) return nullptr;        // empty list
    if (head->next == nullptr) {                // one node
        delete head;
        return nullptr;
    }
    Node* tail = getTail(head);
    Node* newTail = tail->back;                 // save BEFORE deleting tail
    newTail->next = nullptr;                    // cut the link to the old tail
    delete tail;
    return head;
}

// ---------- Topic 6: Delete the Kth node (K counted from 1) ----------
// Walk to the kth node, save both neighbours, then fix them by case.
Node* deleteK(Node* head, int k) {
    if (head == nullptr) return nullptr;

    int cnt = 0;
    Node* kNode = head;
    while (kNode != nullptr) {
        cnt++;
        if (cnt == k) break;
        kNode = kNode->next;
    }
    if (kNode == nullptr) return head;          // k too big: nothing to delete

    Node* prev = kNode->back;
    Node* front = kNode->next;

    if (prev == nullptr && front == nullptr) {  // only node
        delete kNode;
        return nullptr;
    } else if (prev == nullptr) {               // head
        head = front;
        front->back = nullptr;
    } else if (front == nullptr) {              // tail
        prev->next = nullptr;
    } else {                                    // middle: neighbours link to each other
        prev->next = front;
        front->back = prev;
    }
    delete kNode;
    return head;
}

// ---------- Topic 7: Remove a given node (you are handed its pointer) ----------
// O(1): no walking. Striver's version: the node is NOT the head.
void deleteNode(Node* temp) {
    Node* prev = temp->back;
    Node* front = temp->next;

    if (front == nullptr) {                     // temp is the tail
        prev->next = nullptr;
    } else {                                    // temp is in the middle
        prev->next = front;
        front->back = prev;
    }
    delete temp;
}

// Safe version: works even if the node is the head, tail, or the only node.
// It fixes each neighbour only if that neighbour exists.
Node* deleteNodeSafe(Node* head, Node* temp) {
    Node* prev = temp->back;
    Node* front = temp->next;

    if (prev == nullptr) head = front;          // temp was the head
    else prev->next = front;

    if (front != nullptr) front->back = prev;

    delete temp;
    return head;
}

// ---------- Topic 3: Insert at head / tail / after a given node ----------
Node* insertHead(Node* head, int val) {
    Node* n = new Node(val, head, nullptr);     // next = old head, back = nothing
    if (head != nullptr) head->back = n;        // old head points back to new node
    return n;                                   // new node is the head now
}

Node* insertTail(Node* head, int val) {
    Node* n = new Node(val);
    if (head == nullptr) return n;              // empty list

    Node* t = getTail(head);
    t->next = n;                                // old tail points forward to new
    n->back = t;                                // new node points back to old tail
    return head;
}

// Insert a new node right AFTER the node temp (O(1)).
void insertAfterNode(Node* temp, int val) {
    Node* n = new Node(val, temp->next, temp);  // next = temp's old next, back = temp
    if (temp->next != nullptr)
        temp->next->back = n;                   // right neighbour points back to new
    temp->next = n;                             // temp points forward to new
}

// ---------- Topic 8: Insert before head ----------
// Same as insertHead; Striver lists it as its own topic.
Node* insertBeforeHead(Node* head, int val) {
    return insertHead(head, val);
}

// ---------- Topic 9: Insert before tail ----------
Node* insertBeforeTail(Node* head, int val) {
    if (head == nullptr) return new Node(val);  // empty list: new node is the only node

    if (head->next == nullptr) {                // one node: head is also the tail
        Node* n = new Node(val, head, nullptr);
        head->back = n;
        return n;                               // new node becomes the head
    }

    Node* tail = getTail(head);
    Node* prev = tail->back;                    // second last node
    Node* n = new Node(val, tail, prev);        // next = tail, back = prev
    prev->next = n;                             // second last points forward to new
    tail->back = n;                             // tail points back to new
    return head;
}

// ---------- Topic 10: Insert before the Kth node ----------
Node* insertBeforeK(Node* head, int val, int k) {
    if (k == 1) return insertBeforeHead(head, val);     // head case

    int cnt = 0;
    Node* kNode = head;
    while (kNode != nullptr) {
        cnt++;
        if (cnt == k) break;
        kNode = kNode->next;
    }
    if (kNode == nullptr) return head;          // k too big: do nothing

    Node* prev = kNode->back;                   // safe: k > 1 so a node exists before it
    Node* n = new Node(val, kNode, prev);
    prev->next = n;                             // left neighbour points forward to new
    kNode->back = n;                            // kth node points back to new
    return head;
}

// ---------- Topic 11: Insert before a given node (pointer handed to you) ----------
// Safe version: also handles the node being the head.
Node* insertBeforeNode(Node* head, Node* temp, int val) {
    Node* prev = temp->back;
    Node* n = new Node(val, temp, prev);        // next = temp, back = prev
    temp->back = n;                             // given node points back to new

    if (prev == nullptr) return n;              // temp was the head: new node is the new head
    prev->next = n;                             // left neighbour points forward to new
    return head;
}

// Striver's version: the node is guaranteed NOT to be the head.
void insertBeforeNodeNotHead(Node* temp, int val) {
    Node* prev = temp->back;
    Node* n = new Node(val, temp, prev);
    prev->next = n;
    temp->back = n;
}

// ---------- Topic 13: Reverse a DLL ----------
// Approach 1: stack. Push all values, then overwrite values while popping.
// Nodes never move, only the data changes, so the head pointer stays the same.
// Extra space O(n).
Node* reverseWithStack(Node* head) {
    stack<int> st;
    for (Node* t = head; t != nullptr; t = t->next) st.push(t->data);
    for (Node* t = head; t != nullptr; t = t->next) {
        t->data = st.top();
        st.pop();
    }
    return head;
}

// Approach 2 (best, extra space O(1)): swap next and back in every node.
// After swapping, the old tail is the new head, so we must return it.
Node* reverseDLL(Node* head) {
    if (head == nullptr || head->next == nullptr) return head;   // 0 or 1 node

    Node* curr = head;
    Node* last = nullptr;
    while (curr != nullptr) {
        last = curr->back;          // save old back
        curr->back = curr->next;    // swap: back gets next
        curr->next = last;          // swap: next gets old back
        curr = curr->back;          // move forward (old next now lives in back)
    }
    return last->back;              // last ends at the old second node; its back is the old tail = new head
}

// ---------- Practice functions from the questions ----------
int sumBackward(Node* tail) {                    // add values walking tail -> head
    int sum = 0;
    for (Node* t = tail; t != nullptr; t = t->back) sum += t->data;
    return sum;
}

Node* deleteLastTwo(Node* head) {
    head = deleteTail(head);
    head = deleteTail(head);                    // safe even for short lists
    return head;
}

Node* deleteFirstN(Node* head, int n) {
    for (int i = 0; i < n; i++) head = deleteHead(head);
    return head;
}

Node* insertManyBefore(Node* head, const vector<int>& vals) {
    for (int v : vals) head = insertBeforeHead(head, v);   // each goes in front, so order flips
    return head;
}

Node* insertBeforeTailTwice(Node* head, int a, int b) {
    head = insertBeforeTail(head, a);
    head = insertBeforeTail(head, b);
    return head;
}

// ---------- Cleanup: free every node ----------
void freeList(Node* head) {
    while (head != nullptr) head = deleteHead(head);
}

// ---------- Demo: runs every doubly linked list function ----------
void demo() {
    cout << "==================================================\n";
    cout << "           DOUBLY LINKED LIST DEMO\n";
    cout << "==================================================\n";

    Node* head = nullptr;

    // Topic 1
    cout << "\n--- Topic 1: manual build ---\n";
    head = buildManually();
    showBoth("5 <-> 15 <-> 25 <-> 35", head);
    freeList(head);

    // Topic 2 + 12: delete head
    cout << "\n--- Topic 2/12: delete head ---\n";
    head = convertArr2DLL({5, 15, 25, 35});
    head = deleteHead(head);
    showBoth("after deleteHead", head);
    freeList(head);

    // Topic 3: insertion
    cout << "\n--- Topic 3: insertion ---\n";
    head = convertArr2DLL({5, 15, 25, 35});
    head = insertHead(head, 1);
    showBoth("insertHead(1)", head);
    head = insertTail(head, 45);
    showBoth("insertTail(45)", head);
    insertAfterNode(findNode(head, 15), 20);
    showBoth("insertAfterNode(15, 20)", head);
    freeList(head);

    // Topic 4: array to DLL
    cout << "\n--- Topic 4: array to DLL ---\n";
    head = convertArr2DLL({3, 6, 9, 12});
    showBoth("built from {3,6,9,12}", head);
    cout << "sumBackward = " << sumBackward(getTail(head)) << "\n";
    freeList(head);
    cout << "empty array gives: " << (convertArr2DLL({}) == nullptr ? "nullptr" : "something") << "\n";

    // Topic 5: delete tail
    cout << "\n--- Topic 5: delete tail ---\n";
    head = convertArr2DLL({4, 8, 12, 16});
    head = deleteTail(head);
    showBoth("deleteTail on {4,8,12,16}", head);
    freeList(head);
    head = convertArr2DLL({7, 14});
    head = deleteTail(head);
    head = deleteTail(head);
    cout << "{7,14} after two deleteTail -> " << (head == nullptr ? "empty list" : "not empty") << "\n";
    head = convertArr2DLL({1, 2, 3, 4, 5});
    head = deleteLastTwo(head);
    showBoth("deleteLastTwo on {1,2,3,4,5}", head);
    freeList(head);

    // Topic 6: delete kth
    cout << "\n--- Topic 6: delete Kth ---\n";
    head = convertArr2DLL({2, 4, 6, 8, 10});
    head = deleteK(head, 1);
    showBoth("deleteK(1)", head);
    head = deleteK(head, 4);
    showBoth("then deleteK(4) (the tail now)", head);
    head = deleteK(head, 2);
    showBoth("then deleteK(2) (middle)", head);
    head = deleteK(head, 9);
    showBoth("then deleteK(9) (too big, unchanged)", head);
    freeList(head);

    // Topic 7: remove given node
    cout << "\n--- Topic 7: remove a given node ---\n";
    head = convertArr2DLL({2, 4, 6, 8});
    deleteNode(findNode(head, 6));
    showBoth("deleteNode(6)", head);
    deleteNode(findNode(head, 8));
    showBoth("deleteNode(8) (the tail)", head);
    head = deleteNodeSafe(head, findNode(head, 2));
    showBoth("deleteNodeSafe(2) (the head)", head);
    freeList(head);

    // Topic 8: insert before head
    cout << "\n--- Topic 8: insert before head ---\n";
    head = nullptr;
    head = insertBeforeHead(head, 30);
    head = insertBeforeHead(head, 20);
    head = insertBeforeHead(head, 10);
    showBoth("empty + 30, 20, 10 (each before head)", head);
    freeList(head);
    head = insertManyBefore(nullptr, {1, 2, 3});
    showBoth("insertManyBefore {1,2,3} (comes out reversed)", head);
    freeList(head);

    // Topic 9: insert before tail
    cout << "\n--- Topic 9: insert before tail ---\n";
    head = convertArr2DLL({5, 10, 15});
    head = insertBeforeTail(head, 12);
    showBoth("insertBeforeTail(12) on {5,10,15}", head);
    freeList(head);
    head = convertArr2DLL({9});
    head = insertBeforeTail(head, 3);
    showBoth("insertBeforeTail(3) on {9}", head);
    freeList(head);
    head = insertBeforeTail(nullptr, 7);
    showBoth("insertBeforeTail(7) on empty", head);
    freeList(head);
    head = convertArr2DLL({1, 100});
    head = insertBeforeTailTwice(head, 2, 3);
    showBoth("insertBeforeTailTwice(2,3) on {1,100}", head);
    freeList(head);

    // Topic 10: insert before kth
    cout << "\n--- Topic 10: insert before Kth ---\n";
    head = convertArr2DLL({2, 4, 6, 8});
    head = insertBeforeK(head, 1, 1);
    showBoth("insertBeforeK(1, k=1)", head);
    head = insertBeforeK(head, 5, 4);
    showBoth("then insertBeforeK(5, k=4)", head);
    head = insertBeforeK(head, 99, 20);
    showBoth("then insertBeforeK(99, k=20) (too big, unchanged)", head);
    freeList(head);

    // Topic 11: insert before given node
    cout << "\n--- Topic 11: insert before a given node ---\n";
    head = convertArr2DLL({2, 4, 6, 8});
    head = insertBeforeNode(head, findNode(head, 6), 5);
    showBoth("insertBeforeNode(before 6, val 5)", head);
    head = insertBeforeNode(head, findNode(head, 2), 1);
    showBoth("insertBeforeNode(before 2 = head, val 1)", head);
    insertBeforeNodeNotHead(findNode(head, 8), 7);
    showBoth("insertBeforeNodeNotHead(before 8, val 7)", head);
    freeList(head);

    // Topic 12: delete first n
    cout << "\n--- Topic 12: delete first N ---\n";
    head = convertArr2DLL({1, 2, 3, 4, 5});
    head = deleteFirstN(head, 3);
    showBoth("deleteFirstN(3) on {1,2,3,4,5}", head);
    freeList(head);

    // Topic 13: reverse
    cout << "\n--- Topic 13: reverse ---\n";
    head = convertArr2DLL({1, 2, 3, 4});
    head = reverseDLL(head);
    showBoth("reverseDLL on {1,2,3,4}", head);
    head = reverseDLL(head);
    showBoth("reversed again (back to original)", head);
    freeList(head);
    head = convertArr2DLL({1, 2, 3, 4});
    head = reverseWithStack(head);
    showBoth("reverseWithStack on {1,2,3,4}", head);
    freeList(head);

    cout << "\n";
}

} // namespace DLL


// =====================================================================
//                                MAIN
// =====================================================================
int main() {
    SLL::demo();    // singly linked list
    DLL::demo();    // doubly linked list
    return 0;
}