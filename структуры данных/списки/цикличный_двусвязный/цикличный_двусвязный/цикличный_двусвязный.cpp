#include <iostream>
using namespace std;
class cycle_List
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

    cycle_List() :head(nullptr), tail(nullptr) {}
    bool empty() {
        return head == nullptr;
    }

    void Push_front(int value) {
        Node* newNode = new Node(value);
        if (empty()) {
            head = tail = newNode;
            head->prev = tail;
            tail->next = head;
        }
        else {
            newNode->next = head;
            newNode->prev = tail;
            head->prev = newNode;
            tail->next = newNode;
            head = newNode;
            
            
        }
    }
    void Push_back(int value) {
        Node* newNode = new Node(value);
        if (empty()) {
            head = tail = newNode;
            head->prev = tail;
            tail->next = head;
        }
        else
        {
            newNode->next = head;
            newNode->prev = tail;
            head->prev = newNode;
            tail->next = newNode;
            tail = newNode;
        }
    }
    void pop_front() {
        if (empty())
            return;
        Node* toDelete = head;
        head = head->next;
        if (head->prev == tail) {
            head = tail = nullptr;
        }
        else if (head) {
            head->prev = tail;
            tail->next = head;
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
        if (head == tail->next) {
            head = tail = nullptr;
        }
        else if (tail) {
            tail->next = head;
            head->prev = tail;
        }
        else {
            head = nullptr;
        }
        delete toDelete;
    }
    void Print() {
        if (empty()) {
            cout << endl;
            return;
        }
        Node* cur = head;

        do{
            cout << cur->inf << " ";
            cur = cur->next;
        } while (cur != head);
        cout << endl;
    }
    void Clear() {
        while (!empty()) {
            pop_front();
        }
    }
    int Size_of() {
        int size = 0;
        Node* cur = head;
        if (!cur) {
            size = 0;
        }
        else {
            do
            {
                size++;
                cur = cur->next;
            } while (cur != head);
        }
        return size;
    }
    void indexDel(int in) {
        Node* cur = head;
        if (in == 0) {
            pop_front();
        }
        else if (in == Size_of() - 1) {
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
    ~cycle_List() {
        Clear();
    }
    cycle_List(const cycle_List&) = delete;
    cycle_List& operator=(const cycle_List&) = delete;
};
int main() {
    cycle_List lst;

    // Добавление
    lst.Push_front(10);
    lst.Push_back(20);
    lst.Push_front(5);
    lst.Push_back(30);
    lst.Print();          // 5 10 20 30
    cout << "Size: " << lst.Size_of() << "\n\n";

    // Удаление с начала и конца
    lst.pop_front();
    lst.Print();          // 10 20 30
    lst.pop_back();
    lst.Print();          // 10 20
    cout << "Size: " << lst.Size_of() << "\n\n";

    // Удаление по индексу
    lst.indexDel(0);      // удаляем первый (10)
    lst.Print();          // 20
    cout << "Size: " << lst.Size_of() << "\n\n";

    // Удаление единственного элемента
    lst.indexDel(0);
    lst.Print();          // (пусто)
    cout << "Size: " << lst.Size_of() << "\n\n";

    // Повторное наполнение и полная очистка
    lst.Push_back(100);
    lst.Push_back(200);
    lst.Print();          // 100 200
    lst.Clear();
    lst.Print();          // (пусто)
    cout << "Empty: " << (lst.empty() ? "yes" : "no") << "\n";

    return 0;
}