#include <iostream>
using namespace std;
class List
{
private:
    struct Node
    {
        int inf;
        Node* next;
        Node* prev;

        Node(int value) :inf(value), prev(nullptr), next(nullptr) {}
    };
    Node* head;
    Node* tail;
public:
    List() :head(nullptr), tail(nullptr) {}
    bool empty() {
        return head == nullptr;
    }
    void Push_front(int value) {
        Node* newNode = new Node(value);
        if (empty()) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }
    void Push_back(int value) {
        Node* newNode = new Node(value);
        if (empty()) {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }
    void pop_front() {
        if (empty())
            return;
        Node* toDelete = head;
        head = head->next;
        if (head) {
            head->prev = nullptr;
        }
        else {
            tail = nullptr;
        }
        delete toDelete;
    }
    void pop_back() {
        if (empty())
            return;
        Node* toDelete = tail;
        tail = tail->prev;
        if (tail) {
            tail->next = nullptr;
        }
        else {
            head = nullptr;
        }
        delete toDelete;
    }
    void Print() {
        Node* cur = head;
        while (cur) {
            cout << cur->inf << " ";
            cur = cur->next;
        }
        cout << endl;
    }
    void Clear() {
        while (!empty()) {
            pop_front();
        }
    }
    int Size_of() {
        int size=0;
        Node* cur = head;
        if (!cur) {
            size = 0;
        }
        else {
            while (cur) {
                size++;
                cur = cur->next;
            }
        }
        return size;
    }
    void indexDel(int in) {
        Node* cur = head;
        if (in == 0) {
            pop_front();
        }
        else if(in==Size_of()-1){
            pop_back();
        }
        else {
            for (int i = 0; i < in; i++) {
                cur = cur->next;
            }
            Node* precur = cur->prev;
                Node* toDelete = cur;
                cur = cur->next;
                precur->next = cur;
                cur->prev = precur;
            delete toDelete;
        }
    }
};
int main()
{
    List q;
    q.Push_back(10);
    q.Push_front(9);
    q.Push_back(8);
    q.Print();
    q.pop_back();
    q.pop_front();
    q.Print();
    q.Push_back(10);
    q.Push_front(9);
    q.Push_back(8);
    q.Print();
    q.indexDel(1);
    q.Print();
    q.indexDel(0);
    q.Print();
    q.indexDel(1);
    q.Print();
    q.Clear();
    q.Print();
    q.Push_back(1);
    q.Push_back(2);
    q.Push_back(3);
    q.Push_back(4);
    q.Push_back(5);
    q.Push_back(6);
    q.Push_back(7);
    q.Print();
    q.indexDel(1);
    q.Print();
    q.indexDel(0);
    q.Print();
    q.indexDel(3);
    q.Print();
    q.indexDel(3);
    q.Print();
    q.Clear();
}


