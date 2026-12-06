#include <iostream>
#include <clocale>

using namespace std;

struct Node
{
    int data;
    Node* next = nullptr;
};

struct Stack
{
    Node* top;
    int size;

    Stack()
    {
        top = nullptr;
        size = 0;
    }

    ~Stack()
    {
        clear();
    }

    bool empty()
    {
        return top == nullptr;
    }

    void push(int value)
    {
        Node* newNode = new Node{value, top};
        top = newNode;
        size++;
    }

    int pop()
    {
        if (empty()) return 0;
        Node* temp = top;
        int val = temp->data;
        top = top->next;
        delete temp;
        size--;
        return val;
    }

    int peek()
    {
        if (empty()) return 0;
        return top->data;
    }

    void clear()
    {
        while (!empty())
        {
            pop();
        }
    }

    void pushBottom(int value)
    {
        Stack temp;
        while (!empty())
        {
            temp.push(pop());
        }
        push(value);
        while (!temp.empty())
        {
            push(temp.pop());
        }
    }

    void insert(int index, int value)
    {
        if (index < 0 || index > size)
        {
            cout << "Неверный индекс" << endl;
            return;
        }
        Stack temp;
        for (int i = 0; i < index; i++)
        {
            temp.push(pop());
        }
        push(value);
        while (!temp.empty())
        {
            push(temp.pop());
        }
    }

    void insertBeforeValue(int target, int value)
    {
        Stack temp;
        bool found = false;
        while (!empty())
        {
            if (peek() == target)
            {
                push(value);
                found = true;
                break;
            }
            temp.push(pop());
        }
        if (!found)
        {
            cout << "Элемент не найден" << endl;
        }
        while (!temp.empty())
        {
            push(temp.pop());
        }
    }

    void insertAfterValue(int target, int value)
    {
        Stack temp;
        bool found = false;
        while (!empty())
        {
            int cur = pop();
            temp.push(cur);
            if (cur == target)
            {
                push(value);
                found = true;
                break;
            }
        }
        if (!found)
        {
            cout << "Элемент не найден" << endl;
        }
        while (!temp.empty())
        {
            push(temp.pop());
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
        Stack temp;
        for (int i = 0; i < index; i++)
        {
            temp.push(pop());
        }
        for (int i = 0; i < k && !empty(); i++)
        {
            pop();
        }
        while (!temp.empty())
        {
            push(temp.pop());
        }
    }

    void InsertionSort()
    {
        if (size < 2) return;
        Stack sorted;
        while (!empty())
        {
            int cur = pop();
            while (!sorted.empty() && sorted.peek() < cur)
            {
                push(sorted.pop());
            }
            sorted.push(cur);
        }
        while (!sorted.empty())
        {
            push(sorted.pop());
        }
    }

    void PrintStack()
    {
        if (empty())
        {
            cout << "Стек пуст" << endl;
            return;
        }
        Stack temp;
        while (!empty())
        {
            int val = pop();
            cout << val << ' ';
            temp.push(val);
        }
        cout << endl;
        while (!temp.empty())
        {
            push(temp.pop());
        }
    }
};

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    int idx, k, val, target;

    Stack st;
    st.pushBottom(10);
    st.pushBottom(4);
    st.pushBottom(8);
    st.pushBottom(12);
    st.pushBottom(5);
    cout << "Первоначальный стек (от вершины ко дну): ";
    st.PrintStack();

    cout << "Добавить на вершину стека (введите значение): ";
    cin >> val;
    st.push(val);
    st.PrintStack();

    cout << "Добавить на дно стека (введите значение): ";
    cin >> val;
    st.pushBottom(val);
    st.PrintStack();

    cout << "Добавить по индексу (введите индекс и значение): ";
    cin >> idx >> val;
    st.insert(idx, val);
    st.PrintStack();

    cout << "Добавить перед элементом (введите значение элемента и новое значение): ";
    cin >> target >> val;
    st.insertBeforeValue(target, val);
    st.PrintStack();

    cout << "Добавить после элемента (введите значение элемента и новое значение): ";
    cin >> target >> val;
    st.insertAfterValue(target, val);
    st.PrintStack();

    cout << "Добавить k элементов с индекса (введите индекс и k): ";
    cin >> idx >> k;
    st.insertK(idx, k);
    st.PrintStack();

    cout << "Удалить k элементов с индекса (введите индекс и k): ";
    cin >> idx >> k;
    st.deleteK(idx, k);
    st.PrintStack();

    st.InsertionSort();
    cout << "Отсортированный методом вставки стек: ";
    st.PrintStack();

    st.clear();
    cout << "После удаления стека: ";
    st.PrintStack();

    return 0;
}