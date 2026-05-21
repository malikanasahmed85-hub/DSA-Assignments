#include <iostream>
#include <stack>
#include <string>
using namespace std;

class ArrayStack {
private:
    int arr[10];
    int top;

public:
    ArrayStack() : top(-1) {}

    void push(int val) {
        if (isFull()) {
            cout << "Overflow: stack is full. Cannot push " << val << endl;
            return;
        }
        arr[++top] = val;
    }

    int pop() {
        if (isEmpty()) {
            cout << "Underflow: stack is empty. Cannot pop." << endl;
            return -1;
        }
        return arr[top--];
    }

    int peek() {
        if (isEmpty()) {
            cout << "Stack is empty. No top element." << endl;
            return -1;
        }
        return arr[top];
    }

    bool isEmpty() { return top == -1; }
    bool isFull()  { return top == 9; }

    void display() {
        if (isEmpty()) { cout << "Stack is empty." << endl; return; }
        cout << "Stack (top to bottom): ";
        for (int i = top; i >= 0; i--)
            cout << arr[i] << " ";
        cout << endl;
    }
};

//  Q2.2 — Linked List-Based Stack
struct StackNode {
    int data;
    StackNode* next;
    StackNode(int val) : data(val), next(NULL) {}
};

class LinkedStack {
private:
    StackNode* top;

public:
    LinkedStack() : top(NULL) {}

    void push(int val) {
        StackNode* newNode = new StackNode(val);
        newNode->next = top;
        top = newNode;
    }

    int pop() {
        if (isEmpty()) {
            cout << "Underflow: stack is empty. Cannot pop." << endl;
            return -1;
        }
        int val = top->data;
        StackNode* temp = top;
        top = top->next;
        delete temp;
        return val;
    }

    int peek() {
        if (isEmpty()) {
            cout << "Stack is empty. No top element." << endl;
            return -1;
        }
        return top->data;
    }

    bool isEmpty() { return top == NULL; }

    void display() {
        if (isEmpty()) { cout << "Stack is empty." << endl; return; }
        cout << "Stack (top to bottom): ";
        StackNode* curr = top;
        while (curr) {
            cout << curr->data << " ";
            curr = curr->next;
        }
        cout << endl;
    }

    ~LinkedStack() {
        while (!isEmpty()) pop();
    }
};


 // Q3 — Balanced Brackets Checker

bool isBalanced(string expr) {
    stack<char> s;
    for (char ch : expr) {
        if (ch == '(' || ch == '[' || ch == '{') {
            s.push(ch);
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (s.empty()) return false;
            char t = s.top(); s.pop();
            if ((ch == ')' && t != '(') ||
                (ch == ']' && t != '[') ||
                (ch == '}' && t != '{'))
                return false;
        }
    }
    return s.empty();
}


//Q5.1 — Linked List-Based Queue


struct QueueNode {
    int data;
    QueueNode* next;
    QueueNode(int val) : data(val), next(NULL) {}
};

class LinkedQueue {
private:
    QueueNode* frontPtr;
    QueueNode* rearPtr;

public:
    LinkedQueue() : frontPtr(NULL), rearPtr(NULL) {}

    void enqueue(int val) {
        QueueNode* newNode = new QueueNode(val);
        if (isEmpty()) {
            frontPtr = rearPtr = newNode;
        } else {
            rearPtr->next = newNode;
            rearPtr = newNode;
        }
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Underflow: queue is empty. Cannot dequeue." << endl;
            return -1;
        }
        int val = frontPtr->data;
        QueueNode* temp = frontPtr;
        frontPtr = frontPtr->next;
        if (frontPtr == NULL) rearPtr = NULL;
        delete temp;
        return val;
    }

    int front() {
        if (isEmpty()) {
            cout << "Queue is empty. No front element." << endl;
            return -1;
        }
        return frontPtr->data;
    }

    bool isEmpty() { return frontPtr == NULL; }

    void display() {
        if (isEmpty()) { cout << "Queue is empty." << endl; return; }
        cout << "Queue (front to rear): ";
        QueueNode* curr = frontPtr;
        while (curr) {
            cout << curr->data << " ";
            curr = curr->next;
        }
        cout << endl;
    }

    ~LinkedQueue() {
        while (!isEmpty()) dequeue();
    }
};


 // Q5.2 — Circular Array Queue


class CircularQueue {
private:
    int arr[6];
    int frontIdx, rearIdx, count;
    static const int CAPACITY = 6;

public:
    CircularQueue() : frontIdx(0), rearIdx(0), count(0) {}

    bool isFull()  { return count == CAPACITY; }
    bool isEmpty() { return count == 0; }

    void enqueue(int val) {
        if (isFull()) {
            cout << "Overflow: circular queue is full. Cannot enqueue " << val << endl;
            return;
        }
        arr[rearIdx] = val;
        rearIdx = (rearIdx + 1) % CAPACITY;
        count++;
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Underflow: circular queue is empty." << endl;
            return -1;
        }
        int val = arr[frontIdx];
        frontIdx = (frontIdx + 1) % CAPACITY;
        count--;
        return val;
    }

    void display() {
        if (isEmpty()) { cout << "Circular queue is empty." << endl; return; }
        cout << "Circular Queue (front to rear): ";
        for (int i = 0; i < count; i++)
            cout << arr[(frontIdx + i) % CAPACITY] << " ";
        cout << endl;
    }
};


 // Q6 — Postfix Expression Evaluator



int evaluatePostfix(string expr) {
    stack<int> s;
    for (char ch : expr) {
        if (ch >= '0' && ch <= '9') {
            s.push(ch - '0');
        } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            int b = s.top(); s.pop();
            int a = s.top(); s.pop();
            if (ch == '/' && b == 0) {
                cout << "Error: division by zero." << endl;
                return -1;
            }
            if      (ch == '+') s.push(a + b);
            else if (ch == '-') s.push(a - b);
            else if (ch == '*') s.push(a * b);
            else                s.push(a / b);
        }
    }
    return s.top();
}



int main() {

  
    cout << "========== Q2: ARRAY STACK ==========" << endl;
    ArrayStack as;
    for (int v : {10, 20, 30, 40, 50}) as.push(v);
    cout << "After pushing 10 20 30 40 50:" << endl;
    as.display();

    cout << "Popped: " << as.pop() << ", " << as.pop() << endl;
    cout << "After 2 pops:" << endl;
    as.display();

    cout << "Peek: " << as.peek() << endl;

    ArrayStack emptyAS;
    emptyAS.pop();   // underflow

    // -- Q2.3 
    cout << "\n========== Q2: LINKED STACK ==========" << endl;
    LinkedStack ls;
    for (int v : {10, 20, 30, 40, 50}) ls.push(v);
    cout << "After pushing 10 20 30 40 50:" << endl;
    ls.display();

    cout << "Popped: " << ls.pop() << ", " << ls.pop() << endl;
    cout << "After 2 pops:" << endl;
    ls.display();

    cout << "Peek: " << ls.peek() << endl;

    LinkedStack emptyLS;
    emptyLS.pop();   // underflow

     
    cout << "\n========== Q3: BALANCED BRACKETS ==========" << endl;
    string e1 = "(a + [b * {c + d}])";
    string e2 = "{a + (b - [c]}";
    cout << e1 << " ? " << (isBalanced(e1) ? "balanced" : "not balanced") << endl;
    cout << e2 << " ? " << (isBalanced(e2) ? "balanced" : "not balanced") << endl;

  
    cout << "\n========== Q5: LINKED QUEUE ==========" << endl;
    LinkedQueue lq;
    for (int v : {10, 20, 30, 40, 50}) lq.enqueue(v);
    cout << "After enqueue 10 20 30 40 50:" << endl;
    lq.display();

    cout << "Dequeued: " << lq.dequeue() << ", " << lq.dequeue() << endl;
    cout << "After 2 dequeues:" << endl;
    lq.display();

  
    cout << "\n========== Q5: CIRCULAR QUEUE ==========" << endl;
    CircularQueue cq;
    for (int v : {1, 2, 3, 4, 5, 6}) cq.enqueue(v);
    cout << "After filling to capacity (1–6):" << endl;
    cq.display();

    cq.enqueue(99);   

    cout << "Dequeued: " << cq.dequeue() << ", " << cq.dequeue() << endl;
    cq.enqueue(7);
    cq.enqueue(8);
    cout << "After dequeue x2, enqueue 7 and 8 (wrap-around):" << endl;
    cq.display();

    cout << "\n========== Q6: POSTFIX EVALUATOR ==========" << endl;
    cout << "23+   = " << evaluatePostfix("23+")   << endl;  // 5
    cout << "53*2+ = " << evaluatePostfix("53*2+") << endl;  // 17
    cout << "842-* = " << evaluatePostfix("842-*") << endl;  // 16

    return 0;
}
