// intlist.cpp
// Implements class IntList
// Mahasvin Shanmugapriya Manikandan; January 8th

#include "intlist.h"

#include <iostream>
using std::cout;

// copy constructor
void IntList::copy(const IntList& source) {
    // Empty second list
    if (source.head == nullptr) {
        head = nullptr;
        tail = nullptr;
        return;
    }

    // Setting head 
    head = new Node{source.head->info, source.head->next};

    // Adding nodes
    Node* curr_1 = head;
    Node* curr_2 = source.head;
    while (curr_2->next) {
        curr_1->next = new Node{curr_2->next->info, nullptr}; // Create and add new node
        curr_1 = curr_1->next;                                // Move list1 forward
        curr_2 = curr_2->next;                                // Move list2 forward
    }

    // Setting tail 
    tail = curr_1;
}
IntList::IntList(const IntList& source) { copy(source); }

// Destructor deletes all nodes
void IntList::clear() {
    while (head) {
        Node* curr = head;
        head = head->next;
        delete curr;
    }
    tail = nullptr;
}
IntList::~IntList() { clear(); }

// return sum of values in list
int IntList::sum() const {
    Node* curr = head;
    int sum = 0;

    while (curr) {
        sum += curr->info;
        curr = curr->next;
    }

    return sum;
}

// returns true if value is in the list; false if not
bool IntList::contains(int value) const {
    Node* curr = head;

    while (curr) {
        if (curr->info == value)
            return true;
        curr = curr->next;
    }
    
    return false; 
}

// returns maximum value in list, or 0 if empty list
int IntList::max() const {
    Node* curr = head;
    int max = 0;

    while (curr) {
        if (curr->info > max || curr == head)
            max = curr->info;
        curr = curr->next; // increment
    }

    return max;
}

// returns average (arithmetic mean) of all values, or
// 0 if list is empty
double IntList::average() const {
    double summ = sum();
    int n = count();
    return (n == 0) ? 0 : summ / n;
}

// inserts value as new node at beginning of list
void IntList::push_front(int value) {
    Node* n = new Node{value, head};
    head = n;
    if (!tail)
        tail = head;
}

// append value at end of list
void IntList::push_back(int value) {
    Node* n = new Node{value, nullptr};
    if (!head) {
        head = n;
        tail = n;
    } else {
        tail->next = n;
        tail = n;
    }
}

// return count of values
int IntList::count() const {
    Node* curr = head;
    int n = 0;

    while (curr) {
        curr = curr->next;
        n++;
    }

    return n;
}


//Assignment operator should copy the list from the source
//to this list, deleting/replacing any existing nodes
IntList& IntList::operator=(const IntList& source){
    if (this != &source) {
        clear();
        copy(source);
    }
    return *this;
}

// constructor sets up empty list
IntList::IntList(){ 
    head = nullptr;
    tail = nullptr;
}


// DO NOT CHANGE ANYTHING BELOW (READ IT THOUGH)

// print values enclose in [], separated by spaces
void IntList::print() const {
    Node *n = head;
    cout << '[';
    while (n) {
        cout << n->info;
        if (n->next)
            cout << " ";
        n = n->next;
    }
    cout << ']';
}

