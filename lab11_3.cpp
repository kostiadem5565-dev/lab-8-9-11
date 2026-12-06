#include <iostream>
#include <clocale>

using namespace std;

struct Node
{
    int data;
    Node* next = nullptr;
};

struct Queue
{
    Node* front;
    Node* back;
    int size;

    Queue()
    {
        front = nullptr;
        back = nullptr;
        size = 0;
    }

    ~Queue()
    {
        clear();
    }

    bool empty()
    {
        return front == nullptr;
    }

    void push(int value)
    {
        Node* newNode = new Node{value, nullptr};
        if (back != nullptr) back->next = newNode;
        else front = newNode;
        back = newNode;
        size++;
    }

    int pop()
    {
        if (empty()) return 0;
        Node* temp = front;
        int val = temp->data;
        front = front->next;
        if (front == nullptr) back = nullptr;
        delete temp;
        size--;
        return val;
    }

    int peek()
    {
        if (empty()) return 0;
        return front->data;
    }

    void clear()
    {
        while (!empty())
        {
            pop();
        }
    }

    void pushFront(int value)
    {
        int n = size;
        push(value);
        for (int i = 0; i < n; i++)
        {
            push(pop());
        }
    }

    void insert(int index, int value)
    {
        if (index < 0 || index > size)
        {
            cout << "Неверный индекс" << endl;
            return;
        }
        int n = size;
        for (int i = 0; i < index; i++)
        {
            push(pop());
        }
        push(value);
        for (int i = index; i < n; i++)
        {
            push(pop());
        }
    }

    void insertBeforeValue(int target, int value)
    {
        int n = size;
        bool found = false;
        for (int i = 0; i < n; i++)
        {
            if (!found && peek() == target)
            {
                push(value);
                found = true;
            }
            push(pop());
        }
        if (!found)
        {
            cout << "Элемент не найден" << endl;
        }
    }

    void insertAfterValue(int target, int value)
    {
        int n = size;
        bool found = false;
        for (int i = 0; i < n; i++)
        {
            int cur = pop();
            push(cur);
            if (!found && cur == target)
            {
                push(value);
                found = true;
            }
        }
        if (!found)
        {
            cout << "Элемент не найден" << endl;
        }
    }

    void insertK(int index, int k)
    {
        if (index < 0 || index > size)
        {
            cout << "Неверный индекс" << endl;
            return;
        }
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
        if (index < 0 || index >= size)
        {
            cout << "Неверный индекс" << endl;
            return;
        }
        int n = size;
        for (int i = 0; i < index; i++)
        {
            push(pop());
        }
        int deleted = 0;
        for (int i = 0; i < k && index + i < n; i++)
        {
            pop();
            deleted++;
        }
        for (int i = index + deleted; i < n; i++)
        {
            push(pop());
        }
    }

    void InsertionSort()
    {
        if (size < 2) return;
        Queue sorted;
        while (!empty())
        {
            int cur = pop();
            int n = sorted.size;
            bool inserted = false;
            for (int i = 0; i < n; i++)
            {
                if (!inserted && sorted.peek() > cur)
                {
                    sorted.push(cur);
                    inserted = true;
                }
                sorted.push(sorted.pop());
            }
            if (!inserted) sorted.push(cur);
        }
        while (!sorted.empty())
        {
            push(sorted.pop());
        }
    }

    void PrintQueue()
    {
        if (empty())
        {
            cout << "Очередь пуста" << endl;
            return;
        }
        int n = size;
        for (int i = 0; i < n; i++)
        {
            int val = pop();
            cout << val << ' ';
            push(val);
        }
        cout << endl;
    }
};

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    int idx, k, val, target;

    Queue q;
    q.push(10);
    q.push(4);
    q.push(8);
    q.push(12);
    q.push(5);
    cout << "Первоначальная очередь (от головы к хвосту): ";
    q.PrintQueue();

    cout << "Добавить в начало очереди (введите значение): ";
    cin >> val;
    q.pushFront(val);
    q.PrintQueue();

    cout << "Добавить в конец очереди (введите значение): ";
    cin >> val;
    q.push(val);
    q.PrintQueue();

    cout << "Добавить по индексу (введите индекс и значение): ";
    cin >> idx >> val;
    q.insert(idx, val);
    q.PrintQueue();

    cout << "Добавить перед элементом (введите значение элемента и новое значение): ";
    cin >> target >> val;
    q.insertBeforeValue(target, val);
    q.PrintQueue();

    cout << "Добавить после элемента (введите значение элемента и новое значение): ";
    cin >> target >> val;
    q.insertAfterValue(target, val);
    q.PrintQueue();

    cout << "Добавить k элементов с индекса (введите индекс и k): ";
    cin >> idx >> k;
    q.insertK(idx, k);
    q.PrintQueue();

    cout << "Удалить k элементов с индекса (введите индекс и k): ";
    cin >> idx >> k;
    q.deleteK(idx, k);
    q.PrintQueue();

    q.InsertionSort();
    cout << "Отсортированная методом вставки очередь: ";
    q.PrintQueue();

    q.clear();
    cout << "После удаления очереди: ";
    q.PrintQueue();

    return 0;
}