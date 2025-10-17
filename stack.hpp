#ifndef stack_hpp
#define stack_hpp
#include <iostream>
#include <cassert>

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////// Stack (Linked List) - First In Last Out (FILO) Data Structure                                     ////////////
////////////                                                                                                   ////////////
//////////// Imagine a glass jar used to collect coins. This jar has only one opening — the top.               ////////////
//////////// Each time you insert a coin, you drop it in from the top, and it lands on the previous one.       ////////////
//////////// The last coin you insert sits at the top and is the first one you can remove.                     ////////////
////////////                                                                                                   ////////////
//////////// Therefore, to reach the very first coin (at the bottom), you must remove each coin above it,      ////////////
//////////// one by one, starting from the top.                                                                ////////////
////////////                                                                                                   ////////////
//////////// This behavior — where the most recently added item is the first to be removed —                   ////////////
//////////// is the core idea behind a stack.                                                                  ////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


template <typename T>
class node
{
    node() : next(0) {};
    node(const T &item) : data(item), next(0) {};
    T data;
    node<T> *next;  
};

// CLass INV: tos == 0 || tos -> x1->x2->..->xN ->0
template <typename T>
class stack
{
public:
    stack() : tos(0) {};
    stack(const stack<T> &);
    ~stack();
    void swap(stack<T> &);
    stack<T> &operator=(stack<T> rhs)
    {
        swap(rhs);
        return *this;
    };
    bool isEmpty() const { return tos == 0 ; };
    bool isFull() const;
    void push(const T &);
    T pop();
    T top() const
    {
        assert(!(isEmpty()));
        return tos->data;
    };
 
private:
    node<T> *tos;
};

// Requires: tos -> x1-> x2 -> ... ->xN ->0
//  Ensure tos -> item -> x1 -> x2 -> ...-> xN -> 0
// put data in a new temp node...temps next will be tos...make tos same as temp
template <typename T>
void stack<T>::push(const T &item)
{
    assert(!isFull());
    node<T> *temp = new node<T>(item);
    temp->next = tos;
    tos = temp;
}   

// Requires: tos -> x1-> x2 -> ... ->xN ->0 && tos!=0
//  Ensure tos -> x2 -> ...-> xN -> 0
//  make temp and tos same ...change tos to next result has the value of tos data
template <typename T>
T stack<T>::pop()
{
    assert(!(isEmpty())); 
    T result = tos->data; // set a result type T equal to tos pointing to data
    node<T> *temp = tos; // create a temp pointer setting it equal to tos
    tos = tos->next; // tos is equal tos pointint to next
    delete temp;
    return result;
}

//need to delete evrything so make temp temp same as tos tossame as toss next delete temp
template <typename T>
stack<T>::~stack()
{
    while (tos != 0) //10 20 30 40 50
    {
        node<T> *temp; 
        temp = tos;
        tos = tos->next;
        delete temp;
    }
}

template <typename T>
stack<T>::stack(const stack<T> &actual) : stack()
{
    if (actual.tos == 0)
        return;
    tos = new node<T>(actual.tos->data); // tos is equal to the new copy node data
    node<T> *bottom = tos; // node bottom = tos
    node<T> *temp = actual.tos->next; // node temp = copy pointing to next
    while (temp != 0)
    {
        bottom->next = new node<T>(temp->data); 
        bottom = bottom->next;
        temp = temp->next;
    }
}

template <typename T>
void stack<T>::swap(stack<T> &rhs)
{
    node<T> *temp = tos;
    tos = rhs.tos;
    rhs.tos = temp;
}

// temp ==0 if no memory remains
template <typename T>
bool stack<T>::isFull() const
{
    node<T> *temp = new (std::nothrow) node<T>();
    if (temp == 0)
        return true; // memory full
    delete temp;
    return false;
}
#endif