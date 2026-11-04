#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class BinaryHeap {
public:
    BinaryHeap() = default;

    explicit BinaryHeap(std::vector<T> values)
        : data_(std::move(values)) {
        heapify();
    }

    [[nodiscard]] bool empty() const noexcept { return data_.empty(); }
    [[nodiscard]] std::size_t size() const noexcept { return data_.size(); }
    [[nodiscard]] const std::vector<T>& storage() const noexcept { return data_; }

    [[nodiscard]] const T& top() const {
        if(data_.empty()){
            throw std::out_of_range("The heap is empty");
        }
        return data_[0];
      
    }

    void push(const T& value) {
        //1. append the new value at the end of the vector;
        data_.push_back(value);
        //2. while it has greater priority than its parent, swap it upward;
        sift_up(data_.size() - 1);      

    }

    void pop() {
        //throw `std::out_of_range` when empty;
        if (empty()) {
            throw std::out_of_range("Empty heap");
        }

        //replace the root with the final vector element;
        data_[0] = data_[data_.size()-1];

        //remove the final vector element;
        data_.pop_back();

        //repeatedly swap the replacement with the higher-priority child until the heap invariant is restored;
        if (!empty()) {
            sift_down(0);
        }
        
    }

    [[nodiscard]] bool check_invariant() const {
        for(std::size_t i = 1; i < data_.size(); i++){ //Goes through all the child nodes
            if(data_[i] > data_[parent(i)]){ //Compares the child nodes to their parent nodes
                return false;
            }
        }

        return true;
    }

private:
    [[noreturn]] static void todo(const char* operation) {
        throw std::logic_error(operation);
    }

    [[nodiscard]] static std::size_t parent(std::size_t i) {
        return (i-1)/2;
    }

    [[nodiscard]] static std::size_t left(std::size_t i) {
        return 2*i+1;
    }

    [[nodiscard]] static std::size_t right(std::size_t i) {
        return 2*i+2;
    }

    void sift_up(std::size_t i) {
        //i - index of the last node
        //While the node has greater priority than its parent, swap it upward;

        
        while(i > 0){
            std::size_t parentIndex = parent(i);

            //3. stop when the parent has at least as much priority or the value reaches the root.
            if(data_[i] <= data_[parentIndex]){
                break;
            }

            std::swap(data_[i], data_[parentIndex]);

            i = parentIndex;          
        }

    }

    void sift_down(std::size_t i) {
        while(left(i) < data_.size()){
            std::size_t larger = left(i);
            std::size_t r = right(i);

            // handle the one-child case correctly.
            if(r < data_.size() && data_[r] > data_[larger]){
                larger = r;
            }

            //when both children exist, choose the larger child;
            if(data_[i] >= data_[larger]){
                break;
            }

            std::swap(data_[i], data_[larger]);
            i = larger;

        }
    }

    void heapify() {
        
    if (data_.size() < 2) {
        return;
    }
    //1. leaves already satisfy the heap invariant;
    //2. start at the last internal node;
    for (std::size_t i = parent(data_.size() - 1) + 1; i > 0; i--) {
        //3. call sift-down while moving toward the root
        sift_down(i - 1);
    }

    }

    std::vector<T> data_;
};
