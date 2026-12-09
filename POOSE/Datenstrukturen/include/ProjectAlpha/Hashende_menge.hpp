#pragma once
#include <vector>
#include <iostream>
#include <ProjectAlpha/List.hpp>
#include <functional>
#include <ProjectAlpha/Abstract_hashende_Menge.hpp>


namespace ProjectAlpha{

template <class T>
class Hashende_menge : public Abstract_Hashende_Menge<T> {
public:

    // Konstruktor für Menge ohne übergeben Parameter
    Hashende_menge();

    // Konstruktor für Menge mit übergebenen Parameter
    Hashende_menge(int init_buckets, float lf, float bottom_lf);

    // Gibt die Größe der Menge zurück
    size_t size();

    // Gibt ein Element(NodePtr) aus der Menge zurück
    ListNodePtr<T> get(const T& x);

    // Fügt ein Element in die Menge ein
    void insert(const T& x);

    // Entfernt ein Element aus der Menge 
    void remove(const T& x);

    // Prüft ob ein Element bereits in der Menge drin ist
    bool contains(const T& x);

    // Druckt die Menge
    void print();

    // Veränder die Größe der Menge
    void rehash(size_t new_num_buckets);

    class Iterator {
    public:

        // konsturktor für Iterator
        Iterator(const Hashende_menge& hashmenge, std::size_t bucket_idx, typename List<T>::ListNodePtr node)
        : hashmenge(hashmenge), current_bucket(bucket_idx), current_node(node) {
            advance_to_next_non_empty_bucket();
        }

        // Dereferenzierung
        const T& operator*() const{
            return current_node -> data;
        }

        // Erhöht den Iterator um 1
        Iterator& operator++(){
            current_node = current_node -> next;
            advance_to_next_non_empty_bucket();
            return *this;
        }

        //vergleicht den Iterator mit einem anderen
        bool operator!=(const Iterator& other) const {
            return current_bucket != other.current_bucket || current_node != other.current_node;
        }

    private:
        const Hashende_menge& hashmenge;
        std::size_t current_bucket;
        ListNodePtr<T> current_node;

        // Sucht nach dem nächsten Bucket, welches nicht leer ist
        void advance_to_next_non_empty_bucket(){
            while (current_bucket < hashmenge.num_buckets){
                auto bucket_head = hashmenge.buckets[current_bucket].get_first();
            
                if (bucket_head){
                    current_node = bucket_head;
                    break;
                }
                current_bucket++;
            }
            if (current_bucket >= hashmenge.num_buckets){
                current_node = nullptr;
            }
        }
    };
    
    // Begin Iterator
    Iterator begin() const {
        for (std::size_t i = 0; i < num_buckets; i++){
            auto bucket_head = buckets[i].get_first();
            if(bucket_head){
                return Iterator(*this, i, bucket_head);
            }
        }
        return end();
    }

    // End Iterator
    Iterator end() const {
        return Iterator(*this, num_buckets, nullptr);
    }

private:
    
    std::vector<ProjectAlpha::List<T>> buckets;

    int num_buckets;

    float load_factor;

    int num_elements;

    float bottom_load_factor;

    

    using hashfunc = std::function<size_t(const T&)>;

    hashfunc hashfkt;
};
}

#include <ProjectAlpha/Hashende_menge.ipp>