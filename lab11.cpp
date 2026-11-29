#include <iostream>
#include <clocale>

using namespace std;

struct Node
{
    int data;
    Node* next = nullptr;
};

struct List
{
    Node* head;

    List() { head = nullptr; }

    ~List()
    {
        clear();
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void pushback(int value)
    {
        Node* newNode = new Node{value, nullptr};
        if (head == nullptr)
        {
            head = newNode;
            return;
        }
        Node* current = head;
        while (current->next != nullptr)
        {
            current = current->next;
        }
        current->next = newNode;
    }

    void start(int value)
    {
        Node* newNode = new Node{value, head};
        head = newNode;
    }

    void insert(int index, int value)
    {
        if (index < 0)
        {
            cout << "Неверный индекс" << endl;
            return;
        }
        if (index == 0)
        {
            start(value);
            return;
        }
        Node* current = head;
        for (int i = 0; i < index - 1 && current != nullptr; i++)
        {
            current = current->next;
        }
        if (current == nullptr)
        {
            cout << "Неверный индекс" << endl;
            return;
        }
        Node* newNode = new Node{value, current->next};
        current->next = newNode;
    }

    void insertAfterValue(int target, int value)
    {
        Node* current = head;
        while (current != nullptr && current->data != target)
        {
            current = current->next;
        }
        if (current == nullptr)
        {
            cout << "Элемент не найден" << endl;
            return;
        }
        Node* newNode = new Node{value, current->next};
        current->next = newNode;
    }

    void insertBeforeValue(int target, int value)
    {
        if (head == nullptr)
        {
            cout << "Список пуст" << endl;
            return;
        }
        if (head->data == target)
        {
            start(value);
            return;
        }
        Node* current = head;
        while (current->next != nullptr && current->next->data != target)
        {
            current = current->next;
        }
        if (current->next == nullptr)
        {
            cout << "Элемент не найден" << endl;
            return;
        }
        Node* newNode = new Node{value, current->next};
        current->next = newNode;
    }

    void insertK(int index, int k)
    {
        int val;
        for (int i = 0; i < k; i++)
        {
            cout << "Введите значение " << i + 1 << "-го добавляемого элемента: ";
            cin >> val;
            insert(index + i, val);
        }
    }

    void deleteK(int index, int k)
    {
        if (index < 0 || head == nullptr)
        {
            cout << "Неверный индекс или пустой список" << endl;
            return;
        }
        for (int i = 0; i < k; i++)
        {
            if (head == nullptr) break;
            if (index == 0)
            {
                Node* temp = head;
                head = head->next;
                delete temp;
            }
            else
            {
                Node* current = head;
                for (int j = 0; j < index - 1 && current->next != nullptr; j++)
                {
                    current = current->next;
                }
                if (current->next == nullptr) break;
                Node* temp = current->next;
                current->next = temp->next;
                delete temp;
            }
        }
    }

    void InsertionSort()
    {
        if (head == nullptr || head->next == nullptr) return;

        Node* sorted = nullptr;
        Node* current = head;

        while (current != nullptr)
        {
            Node* nextNode = current->next;
            if (sorted == nullptr || sorted->data >= current->data)
            {
                current->next = sorted;
                sorted = current;
            }
            else
            {
                Node* temp = sorted;
                while (temp->next != nullptr && temp->next->data < current->data)
                {
                    temp = temp->next;
                }
                current->next = temp->next;
                temp->next = current;
            }
            current = nextNode;
        }
        head = sorted;
    }

    void PrintList()
    {
        if (head == nullptr)
        {
            cout << "Список пуст" << endl;
            return;
        }
        Node* current = head;
        while (current != nullptr)
        {
            cout << current->data << ' ';
            current = current->next;
        }
        cout << endl;
    }
};

struct DNode
{
    int data;
    DNode* next = nullptr;
    DNode* prev = nullptr;
};

struct DoubleList
{
    DNode* head;
    DNode* tail;

    DoubleList()
    {
        head = nullptr;
        tail = nullptr;
    }

    ~DoubleList()
    {
        clear();
    }

    void clear()
    {
        while (head != nullptr)
        {
            DNode* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
    }

    void pushback(int value)
    {
        DNode* newNode = new DNode{value, nullptr, tail};
        if (tail != nullptr) tail->next = newNode;
        else head = newNode;
        tail = newNode;
    }

    void start(int value)
    {
        DNode* newNode = new DNode{value, head, nullptr};
        if (head != nullptr) head->prev = newNode;
        else tail = newNode;
        head = newNode;
    }

    void insert(int index, int value)
    {
        if (index < 0)
        {
            cout << "Неверный индекс" << endl;
            return;
        }
        if (index == 0)
        {
            start(value);
            return;
        }
        DNode* current = head;
        for (int i = 0; i < index - 1 && current != nullptr; i++)
        {
            current = current->next;
        }
        if (current == nullptr)
        {
            cout << "Неверный индекс" << endl;
            return;
        }
        if (current == tail)
        {
            pushback(value);
            return;
        }
        DNode* newNode = new DNode{value, current->next, current};
        current->next->prev = newNode;
        current->next = newNode;
    }

    void insertAfterValue(int target, int value)
    {
        DNode* current = head;
        while (current != nullptr && current->data != target)
        {
            current = current->next;
        }
        if (current == nullptr)
        {
            cout << "Элемент не найден" << endl;
            return;
        }
        if (current == tail)
        {
            pushback(value);
            return;
        }
        DNode* newNode = new DNode{value, current->next, current};
        current->next->prev = newNode;
        current->next = newNode;
    }

    void insertBeforeValue(int target, int value)
    {
        DNode* current = head;
        while (current != nullptr && current->data != target)
        {
            current = current->next;
        }
        if (current == nullptr)
        {
            cout << "Элемент не найден" << endl;
            return;
        }
        if (current == head)
        {
            start(value);
            return;
        }
        DNode* newNode = new DNode{value, current, current->prev};
        current->prev->next = newNode;
        current->prev = newNode;
    }

    void insertK(int index, int k)
    {
        int val;
        for (int i = 0; i < k; i++)
        {
            cout << "Введите значение " << i + 1 << "-го добавляемого элемента: ";
            cin >> val;
            insert(index + i, val);
        }
    }

    void deleteK(int index, int k)
    {
        if (index < 0 || head == nullptr)
        {
            cout << "Неверный индекс или пустой список" << endl;
            return;
        }
        for (int i = 0; i < k; i++)
        {
            DNode* current = head;
            for (int j = 0; j < index && current != nullptr; j++)
            {
                current = current->next;
            }
            if (current == nullptr) break;

            if (current->prev != nullptr) current->prev->next = current->next;
            else head = current->next;

            if (current->next != nullptr) current->next->prev = current->prev;
            else tail = current->prev;

            delete current;
        }
    }

    void InsertionSort()
    {
        if (head == nullptr || head->next == nullptr) return;

        DNode* current = head->next;
        while (current != nullptr)
        {
            int key = current->data;
            DNode* prevNode = current->prev;
            while (prevNode != nullptr && prevNode->data > key)
            {
                prevNode->next->data = prevNode->data;
                prevNode = prevNode->prev;
            }
            if (prevNode == nullptr) head->data = key;
            else prevNode->next->data = key;

            current = current->next;
        }
    }

    void PrintList()
    {
        if (head == nullptr)
        {
            cout << "Список пуст" << endl;
            return;
        }
        DNode* current = head;
        while (current != nullptr)
        {
            cout << current->data << ' ';
            current = current->next;
        }
        cout << endl;
    }
};

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    int idx, k, val, target;

    cout << "=== ОДНОНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    List arr;
    arr.pushback(10);
    arr.pushback(4);
    arr.pushback(8);
    arr.pushback(12);
    arr.pushback(5);
    cout << "Первоначальный список: ";
    arr.PrintList();

    cout << "Добавить в начало (введите значение): ";
    cin >> val;
    arr.start(val);
    arr.PrintList();

    cout << "Добавить в конец (введите значение): ";
    cin >> val;
    arr.pushback(val);
    arr.PrintList();

    cout << "Добавить по индексу (введите индекс и значение): ";
    cin >> idx >> val;
    arr.insert(idx, val);
    arr.PrintList();

    cout << "Добавить перед элементом (введите значение элемента и новое значение): ";
    cin >> target >> val;
    arr.insertBeforeValue(target, val);
    arr.PrintList();

    cout << "Добавить после элемента (введите значение элемента и новое значение): ";
    cin >> target >> val;
    arr.insertAfterValue(target, val);
    arr.PrintList();

    cout << "Добавить k элементов с индекса (введите индекс и k): ";
    cin >> idx >> k;
    arr.insertK(idx, k);
    arr.PrintList();

    cout << "Удалить k элементов с индекса (введите индекс и k): ";
    cin >> idx >> k;
    arr.deleteK(idx, k);
    arr.PrintList();

    arr.InsertionSort();
    cout << "Отсортированный методом вставки список: ";
    arr.PrintList();

    arr.clear();
    cout << "После удаления списка: ";
    arr.PrintList();

    cout << endl << "=== ДВУНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    DoubleList darr;
    darr.pushback(10);
    darr.pushback(4);
    darr.pushback(8);
    darr.pushback(12);
    darr.pushback(5);
    cout << "Первоначальный список: ";
    darr.PrintList();

    cout << "Добавить в начало (введите значение): ";
    cin >> val;
    darr.start(val);
    darr.PrintList();

    cout << "Добавить в конец (введите значение): ";
    cin >> val;
    darr.pushback(val);
    darr.PrintList();

    cout << "Добавить по индексу (введите индекс и значение): ";
    cin >> idx >> val;
    darr.insert(idx, val);
    darr.PrintList();

    cout << "Добавить перед элементом (введите значение элемента и новое значение): ";
    cin >> target >> val;
    darr.insertBeforeValue(target, val);
    darr.PrintList();

    cout << "Добавить после элемента (введите значение элемента и новое значение): ";
    cin >> target >> val;
    darr.insertAfterValue(target, val);
    darr.PrintList();

    cout << "Добавить k элементов с индекса (введите индекс и k): ";
    cin >> idx >> k;
    darr.insertK(idx, k);
    darr.PrintList();

    cout << "Удалить k элементов с индекса (введите индекс и k): ";
    cin >> idx >> k;
    darr.deleteK(idx, k);
    darr.PrintList();

    darr.InsertionSort();
    cout << "Отсортированный методом вставки список: ";
    darr.PrintList();

    darr.clear();
    cout << "После удаления списка: ";
    darr.PrintList();

    return 0;
}