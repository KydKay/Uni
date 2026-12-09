#pragma once

#include <memory>

namespace ProjectAlpha {

template<class T>
class ListNode {
public:
    // Konsturktor für List Node
    ListNode(T data);
    virtual ~ListNode() = default; // wichtig für polymorphe Zerstörung

    T _data;
    std::shared_ptr<ListNode<T>> next;
};

template<class T>
using ListNodePtr = std::shared_ptr<ListNode<T>>;

} // namespace ProjectAlpha

#include <ProjectAlpha/ListNode.ipp>
