#pragma once

#include <memory>
#include <ProjectAlpha/ListNode.hpp>
#include <ProjectAlpha/AbstractList.hpp>

namespace ProjectAlpha {

template<class T>
class List : public AbstractList<T, ListNodePtr<T>> {
public:
    List();
    size_t size() override;
    ListNodePtr<T> get_first() override;
    ListNodePtr<T> next(const ListNodePtr<T>& p) override;
    ListNodePtr<T> insert_front(const T& x) override;
    ListNodePtr<T> insert_after(const ListNodePtr<T>& pred, const T& x) override;
    ListNodePtr<T> remove_front() override;
    ListNodePtr<T> remove_after(const ListNodePtr<T>& pred) override;
    void print() const override;

    typename List<T>::ListIterator begin();
    typename List<T>::ListIterator end();

    class ListIterator{
    public: 
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        ListIterator();
        ListIterator(ListNodePtr<T> p);
        ListIterator& operator++();
        ListIterator operator++(int);
        bool operator==(const ListIterator& other) const;
        bool operator!=(const ListIterator& other) const;
        const value_type& operator*() const;
    private:
        ListNodePtr<T> _p;
    };


protected:  // Damit abgeleitete Klassen z. B. head verwenden können
    ListNodePtr<T> head;
    size_t num_elements;
};
} // namespace ProjectAlpha

#include <ProjectAlpha/List.ipp>
