#pragma once

#include <ProjectAlpha/List.hpp>
#include <iostream>

namespace ProjectAlpha {

//Konstruktor: Initialisiert eine Leere Liste
template<typename T>
List<T>::List() : head(nullptr), num_elements(0) {}

template<typename T>
size_t List<T>::size() {
    return num_elements;
}

template<typename T>
ListNodePtr<T> List<T>::get_first() {
    return head;
}

template<typename T>
ListNodePtr<T> List<T>::next(const ListNodePtr<T>& p) {
    return p->next;
}

template<typename T>
ListNodePtr<T> List<T>::insert_front(const T& x) {
    ListNodePtr<T> n = std::make_shared<ListNode<T>>(x);
    n->next = head;
    head = n;
    num_elements++;
    return head;
}

template<typename T>
ListNodePtr<T> List<T>::insert_after(const ListNodePtr<T>& pred, const T& x) {
    ListNodePtr<T> n = std::make_shared<ListNode<T>>(x);
    n->next = pred->next;
    pred->next = n;
    num_elements++;
    return pred->next;
}

template<typename T>
ListNodePtr<T> List<T>::remove_front() {
    if (!head) {
        return nullptr;
    }
    ListNodePtr<T> removed = head;
    head = head->next;
    num_elements--;
    return removed;
}

template<typename T>
ListNodePtr<T> List<T>::remove_after(const ListNodePtr<T>& pred) {
    ListNodePtr<T> removed = pred->next;
    pred->next = removed->next;
    num_elements--;
    return removed;
}

template<typename T>
void List<T>::print() const {
    ListNodePtr<T> current = head;
    while (current) {
        std::cout << current->_data << "->";
        current = current->next;
    }
    std::cout << "null" << std::endl;
}

// Initialisiert einen Iterator am Nullptr
template<typename T>
List<T>::ListIterator::ListIterator() : _p(nullptr){}

// Initialisiert Iterator an einem anderen Node
template<typename T>
List<T>::ListIterator::ListIterator(ListNodePtr<T> p) : _p(p) {}

template<typename T>
typename List<T>::ListIterator& List<T>::ListIterator::operator++(){
    if(_p != nullptr){
        _p = _p->next;
    }
    return *this;
}

template<typename T>
typename List<T>::ListIterator List<T>::ListIterator::operator++(int){
    List<T>::ListIterator return_value = *this;
    ++(*this);
    return return_value;
}

template<typename T>
bool List<T>::ListIterator::operator==(const List<T>::ListIterator& other) const{
    return _p == other._p;
}

template<typename T>
bool List<T>::ListIterator::operator!=(const List<T>::ListIterator& other) const{
    return !(*this == other);
}   

template<typename T>
const T& List<T>::ListIterator::operator*() const {
    return _p->_data;
}

template<typename T>
typename List<T>::ListIterator List<T>::begin(){
    return ListIterator(this ->head);
}

template<typename T>
typename List<T>::ListIterator List<T>::end(){
    return ListIterator(nullptr);
}

} 
