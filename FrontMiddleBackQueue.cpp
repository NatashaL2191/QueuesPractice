#include <iostream>
using namespace std;

class Node {
public:
    int val;
    Node* next;
    Node(int x) {
        val = x;
        next = NULL;
    }
};

class FrontMiddleBackQueue {
public:
    Node* front, * back;
    int size;

    FrontMiddleBackQueue() {
        front = back = NULL;
        size = 0;
    }

    void pushFront(int val) {
        Node* newNode = new Node(val);
        if (size == 0) {
            front = back = newNode;
        }
        else {
            newNode->next = front;
            front = newNode;
        }
        size++;
    }

    void pushMiddle(int val) {
        Node* newNode = new Node(val);
        if (size == 0) {
            front = back = newNode;
        } else {
            int mid = size / 2;
            Node* prev = NULL;
            Node* cur = front;
            for (int i = 0; i < mid; i++) {
                prev = cur;
                cur = cur->next;
            }
            newNode->next = cur;
            if (prev) {
                prev->next = newNode;
            } else {
                front = newNode;
            }
        }
        size++;
    }

    void pushBack(int val) {
        Node* newNode = new Node(val);
        if (size == 0) {
            front = back = newNode;
        } else {
            back->next = newNode;
            back = newNode;
        }
        size++;
    }

    int popFront() {
        if (size == 0) return -1;
        Node* temp = front;
        int val = temp->val;
        front = front->next;
        if (front == NULL) back = NULL;
        delete temp;
        size--;
        return val;
    }

    int popMiddle() {
        if (size == 0) return -1;

        int mid = (size - 1) / 2;
        Node* prev = NULL;
        Node* cur = front;

        for (int i = 0; i < mid; ++i) {
            prev = cur;
            cur = cur->next;
        }

        int val = cur->val;

        if (prev) {
            prev->next = cur->next;
            if (cur == back) back = prev;
        } else {
            front = front->next;
            if (front == NULL) back = NULL;
        }

        delete cur;
        size--;
        return val;
    }

    int popBack() {
        if (size == 0) return -1;

        int val;
        if (size == 1) {
            val = front->val;
            delete front;
            front = back = NULL;
        } else {
            Node* cur = front;
            while (cur->next != back) {
                cur = cur->next;
            }
            val = back->val;
            delete back;
            back = cur;
            back->next = NULL;
        }
        size--;
        return val;
    }

    void reverse() {
        Node* prev = NULL;
        Node* cur = front;
        back = front;
        while (cur) {
            Node* next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }
        front = prev;
    }
};

int main() {
    FrontMiddleBackQueue q;

    q.pushFront(1);
    q.pushMiddle(2);
    q.pushBack(3);
    q.pushMiddle(4);
    q.pushMiddle(5);
    q.pushFront(6);

    Node* temp = q.front;
    while (temp) {
        cout << temp->val << " ";
        temp = temp->next;
    }
    cout << endl;

    cout << q.popFront() << endl;
    cout << q.popMiddle() << endl;
    cout << q.popBack() << endl;
    cout << q.popMiddle() << endl;

    temp = q.front;
    while (temp) {
        cout << temp->val << " ";
        temp = temp->next;
    }
    cout << endl;

    FrontMiddleBackQueue q2;
    cout << q2.popFront() << endl;
    cout << q2.popMiddle() << endl;
    cout << q2.popBack() << endl;

    FrontMiddleBackQueue q3;
    q3.pushFront(1);
    cout << q3.popFront() << endl;
    q3.pushFront(1);
    cout << q3.popMiddle() << endl;
    q3.pushFront(1);
    cout << q3.popBack() << endl;

    FrontMiddleBackQueue q4;
    q4.pushFront(1);
    q4.pushFront(2);
    q4.pushFront(3);
    q4.pushFront(4);
    q4.reverse();

    temp = q4.front;
    while (temp) {
        cout << temp->val << " ";
        temp = temp->next;
    }
    cout << endl;

    return 0;
}
