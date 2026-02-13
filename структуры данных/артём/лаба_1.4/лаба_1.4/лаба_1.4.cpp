#include <iostream>
#include <fstream>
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
        int size = 0;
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

    void Read_file( const string filename) {
        ifstream in(filename);          
        if (!in.is_open()) {
            return;
        }
        int value;
        while (in >> value) {          
            Push_back(value); 
           
        }
        in.close();                      

    }
    void Write_file( const string& filename) {
        ofstream out(filename);
        if (!out.is_open()) return;
        if (empty()) return;
        Node* cur = head;
        while (cur) {
            out << cur->inf << " ";
            cur = cur->next;
            
        }
        out << endl;
        out.close();
    }
    void transformation() {
        
        Node* cur = head;
     
        while (cur) {
            Node* post_cur = cur->next;
            bool key = false;
            while (post_cur) {
                if (cur->inf < post_cur->inf) {
                    cur->inf = post_cur->inf;
                    key = true;
                    break;
                }
                else {
                    post_cur = post_cur->next;
                }
                
            }
            if (!key){
                cur->inf = 0;
            }
            cur = cur->next;

        }
    }
};
int main()
{
    List q;
    cout << "________________________________" << endl;
    cout << "|" << "which array will we convert?" << "   |" << endl;
    cout << "|" << "(1)-enter it from the keyboard;" << "|" << endl;
    cout << "|" << "(2)-prepared from a file;" << "      |" << endl;
    cout << "--------------------------------" << endl;
    cout << "Choose an option: ";
    int choice;
    cin >> choice;
    if (choice == 1) {
        int n;
        cout << "Enter the number of items: ";
        cin >> n;
        cout << "Enter " << n << " integers: ";
        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            q.Push_back(x);
        }
        cout << endl;
        cout << "The original list: ";
        q.Print();
        cout << endl;
        q.transformation();
        cout << "The list after conversion: ";
        q.Print();
        cout << endl;
    }
    else if (choice == 2) {
        q.Read_file( "input.txt");
        cout << endl;
        cout << "The original list: ";
        q.Print();
        cout << endl;
        q.transformation();
        cout << endl;
        cout << "The list after conversion: ";
        q.Print();
        cout << endl;
        q.Write_file("output.txt");
        cout << "The result is saved to a file 'output.txt'" << endl;
        cout << endl;
    }
    else {
        cout << "Wrong choice. The program is completed." << endl;
        return 1;
    }
    return 0;
}

   

