#ifndef CS2_STACK_HPP_
#define CS2_STACK_HPP_
#include <iostream>
#include <cassert>



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////  Queue (Linked List) - First In First Out (FIFO) Data Structure                                          ////////////
//////////////                                                                                                          ////////////
//////////////  Imagine a line of people waiting at a ticket counter. The person who joins the line first               ////////////
//////////////  will be the first to get served — no skipping!                                                          ////////////
//////////////  New people can only join the line from the back (the "rear"), and service happens at the front.         ////////////
//////////////                                                                                                          ////////////
//////////////  Similarly, in a queue, elements are added to the rear (enqueue) and removed from the front (dequeue).   ////////////
//////////////  The first element added will be the first one to be removed.                                            ////////////
//////////////                                                                                                          ////////////
//////////////  This behavior — where the earliest added item is the first to leave —                                   ////////////
//////////////  is the fundamental principle behind a queue.                                                            ////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////





template <typename T>
class node
{
public:
    node() : node(0) {};
    node(const T &item) : data(item), next(0) {};
    T data;
    node<T> *next;
};

// CLASS INV: beginning -> x1 -> x2
template <typename T>
class queue
{
public:
    queue() : beginning(0), ending(0) {};
    queue(const queue<T> &);
    ~queue();
    void swap(queue<T> &);
    queue<T> &operator=(queue<T> rhs)
    {
        swap(rhs);
        return *this;
    };
    bool isEmpty() const { return beginning == 0; };
    bool isFull() const;
    T dequeue();
    T front() const;
    void enqueue(const T &);

private:
    node<T> *beginning;
    node<T> *ending;
};

// Requires: beginning-> x1->...->xn<- ending
//           && !!isFull()
// Ensures: beginning-> x1 -> ... -> xn
//           &&!isEmpty()
template <typename T>
void queue<T>::enqueue(const T &item)
{
    assert(!isFull());
    if (ending == 0)
    {
        beginning = new node<T>(item);
        ending = beginning;
    }
    else
    {
        ending->next = new node<T>(item);
        ending = ending->next;
    }
}

// Requires: beginning-> x1->...->xn<- ending
//           && !!isEmpty() 
// Ensures: beginning-> x2 -> ... -> xn item <- ending
template <typename T>
T queue<T>::dequeue()
{
    assert(!isEmpty());
    node<T> *temp = beginning;
    T result = beginning->data;
    beginning = beginning->next;
    if (beginning == 0)
    {
        ending = 0;
    }
    delete temp;
    return result;
}

template <typename T>
T queue<T>::front() const
{
    assert(!isEmpty());
    return beginning->data;
}

//
template <typename T>
queue<T>::~queue()
{
    node<T> *temp;
    while (beginning != 0)
    {
        temp = beginning;
        beginning = beginning->next;
        delete temp;
    }
}

template <typename T>
queue<T>::queue(const queue<T> &actual) : queue()
{
    if (actual.isEmpty())
        return;
    beginning = new node<T>(actual.beginning->data);
    ending = beginning;
    node<T> *temp = actual.beginning->next;
    while (temp != 0)
    {
        ending->next = new node<T>(temp->data);
        ending = ending->next;
        temp = temp->next;
    }
}

template <typename T>
void queue<T>::swap(queue<T> &rhs)
{
    node<T> *temp = beginning;
    beginning = rhs.beginning;
    rhs.beginning = temp;
    temp = ending;
    ending = rhs.ending;
    rhs.ending = temp;
}

template <typename T>
bool queue<T>::isFull() const
{
    try
    {
        node<T> *temp = new node<T>();
        delete temp;
        return false;
    }
    catch (const std::bad_alloc)
    {
        return true;
    };
}

#endif