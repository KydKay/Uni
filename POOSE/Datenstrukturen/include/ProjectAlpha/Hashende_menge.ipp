#pragma once
#include<ProjectAlpha/Hashende_menge.hpp>
#include<iostream>

namespace ProjectAlpha{

    template<typename T>
    Hashende_menge<T>::Hashende_menge()
    : hashfkt(std::hash<T>()),
    buckets(4),
    num_buckets(4),
    num_elements(0),
    load_factor(0.75),
    bottom_load_factor(0.25)
    {}

    template<typename T>
    Hashende_menge<T>::Hashende_menge(int init_buckets, float lf, float bottom_lf)
    : hashfkt(std::hash<T>()),
    buckets(init_buckets),
    num_buckets(init_buckets),
    num_elements(0),
    load_factor(lf),
    bottom_load_factor(bottom_lf)
    {}
    
    template <typename T>
    size_t Hashende_menge<T>::size(){
        return num_buckets;
    }

    template <typename T>
    ListNodePtr<T> Hashende_menge<T>::get(const T& x){
        size_t bucket_idx = hashfkt(x)% num_buckets;
        List<T> bucket = buckets[bucket_idx];
        ListNodePtr<T> current = bucket.get_first();

        while (current){
            if (current ->_data == x){
                return current;
            }
            current = current -> next;
        }
        return nullptr;
    }

    template <typename T>
    bool Hashende_menge<T>::contains(const T& x){
        size_t bucket_idx = hashfkt(x) % num_buckets;
        List<T> bucket = buckets[bucket_idx];
        auto iter = bucket.begin();

        while (iter != bucket.end()){
            if (*iter == x){
                return true;
            }
            iter++;
        }
        return false;
    }

    template <typename T>
    void Hashende_menge<T>::insert(const T& x){
        if (static_cast<float>(num_elements + 1)/static_cast<float>(num_buckets) >= load_factor){
            rehash(num_buckets * 2);
        }
        size_t bucket_idx = hashfkt(x)% num_buckets;
        buckets[bucket_idx].insert_front(x);
        num_elements++;
    }

    template <typename T>
    void Hashende_menge<T>::remove(const T& x){
        if (static_cast<float>(num_elements - 1)/static_cast<float>(num_buckets) <= bottom_load_factor){
            rehash(num_buckets/2);
        }
        size_t bucket_idx = hashfkt(x)% num_buckets;
        List<T>& bucket = buckets[bucket_idx];
        auto iter = bucket.begin();

        if (iter != bucket.end() && *iter == x){
            bucket.remove_front();
            num_elements--;
            return;
        }

        ListNodePtr<T> current = bucket.get_first();

        while(current -> next){
            if (current -> next -> _data == x){
                bucket.remove_after(current);
                num_elements--;
                return;
            }
            current = current -> next;
        }

    }


    template<typename T>
    void Hashende_menge<T>::print(){
        for (int i = 0; i < num_buckets; i++){
            std::cout << "Bucket" << i  <<":";
            buckets[i].print();
            std::cout << std::endl;
            
        }
    }
    
    template<typename T>
    void Hashende_menge<T>::rehash(size_t new_num_buckets) {
        std::vector<List<T>> temp(new_num_buckets);
        for (auto& bucket : buckets) {
            for (auto iter = bucket.begin(); iter != bucket.end(); ++iter) {
                size_t new_bucket_idx = hashfkt(*iter) % new_num_buckets;
                temp[new_bucket_idx].insert_front(*iter);
            }
        }
        buckets = std::move(temp);
        num_buckets = new_num_buckets;
    }

}