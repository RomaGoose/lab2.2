#pragma once

#include "dynamic_array.hpp"

#include <algorithm>
#include <bit>
#include <cstddef>
#include <type_traits>
#include <utility>

template<class T>
class array_sequence {
    static_assert(std::is_default_constructible_v<T>, "array_sequence requires a default-constructible element type");

    private:
        dynamic_array<T> items_;
        size_t size_;

        void ensure_capacity() {
            if (size_ == items_.size())
                items_.resize(size_ == 0 ? 1 : size_ * 2);
        }

    public:
        
        template<bool is_const>
        class base_iterator;

        using iterator = base_iterator<false>;
        using const_iterator = base_iterator<true>;

    
        using value_type = T;
        using reference = T&;


        array_sequence();
        explicit array_sequence(std::size_t size);
        array_sequence(std::initializer_list<T> new_items)
            : items_(std::bit_ceil(new_items.size())), size_(new_items.size()) {

            std::copy_n(new_items.begin(), new_items.size(), items_.begin());
        }

        array_sequence(const array_sequence&) = default;
        array_sequence& operator=(const array_sequence&) = default;

        array_sequence(array_sequence&& other) noexcept
            : items_(std::move(other.items_)), size_(std::exchange(other.size_, 0)) {}

        array_sequence& operator=(array_sequence&& other) noexcept {
            if (this == &other) return *this;

            items_ = std::move(other.items_);
            size_ = std::exchange(other.size_, 0);
            return *this;
        }

        void swap(array_sequence& other) noexcept;

        T& operator[](size_t index){
            return items_[index];
        }
        const T& operator[](size_t index) const {
            return items_[index];
        }

        const T& at(size_t index) const {
            if (index >= size_) throw std::out_of_range("index out of range");
            return items_[index];
        }
        
        T& at(size_t index) {
            if (index >= size_) throw std::out_of_range("index out of range");
            return items_[index];
        }
        
        void pop_first() {
            remove_at(0);
        }
        
        void pop_last() {
            last() = T{};
            --size_;
        }

        const T& first() const {
            if (size_ == 0) throw std::out_of_range("index out of range");
            return items_.at(0);
        }
        
        T& first() {
            if (size_ == 0) throw std::out_of_range("index out of range");
            return items_.at(0);
        }
        
        const T& last() const {
            if (size_ == 0) throw std::out_of_range("index out of range");
            return items_.at(size_ - 1);
        }
        
        T& last() {
            if (size_ == 0) throw std::out_of_range("index out of range");
            return items_.at(size_ - 1);
        }
        
        size_t size() const noexcept {
            return size_;
        }

        template<class U>
        array_sequence<T>& append(U&& item) {
            ensure_capacity();

            items_[size_++] = std::forward<U>(item);
            return *this;
        }
        
        template<class ...Args>
        array_sequence<T>& append(Args&& ...args){
            (append(std::forward<Args>(args)), ...);
            return *this;
        }


        template<class U>
        array_sequence<T>& prepend(U&& item) {
            ensure_capacity();

            std::move_backward(items_.begin(), items_.begin() + size_, items_.begin() + size_ + 1);
            items_[0] = std::forward<U>(item);
            ++size_;
            return *this;
        }

        template<class ...Args>
        array_sequence<T>& prepend(Args&& ...args){
            (prepend(std::forward<Args>(args)), ...);
            return *this;
        }
        

        template<class U>
        array_sequence<T>& insert_at(size_t index, U&& item) {
            if(index > size_) throw std::out_of_range("index out of range");
            ensure_capacity();

            std::move_backward(items_.begin() + index, items_.begin() + size_, items_.begin() + size_ + 1);
            items_[index] = std::forward<U>(item);
            size_++;
            return *this;
        }

        void remove_at(size_t index) {
            if (index >= size_) throw std::out_of_range("index out of range");
            std::move(items_.begin() + index + 1, items_.begin() + size_, items_.begin() + index);
            pop_last();
        }

        void clear() {
            while (size_ > 0) pop_last();
        }

        iterator begin() {
            return iterator(items_.begin());
        }
        iterator end() {
            return iterator(items_.begin() + size_);
        }
        const_iterator begin() const {
            return cbegin();
        }
        const_iterator end() const {
            return cend();
        }
        const_iterator cbegin() const {
            return const_iterator(items_.cbegin());
        }
        const_iterator cend() const {
            return const_iterator(items_.begin() + size_);
        }

        array_sequence<T> get_subsequence(size_t start, size_t end) const {
            if (start > end || end > size_) throw std::out_of_range("invalid range");
            
            array_sequence<T> tmp;
            tmp.items_.resize(std::bit_ceil(end - start));
            for (auto it = begin() + start; it != begin() + end; ++it) {
                tmp.append(*it);
            }
            return tmp;
        }
};

template<class T>
array_sequence<T>::array_sequence() : array_sequence(0) {}

template<class T>
array_sequence<T>::array_sequence(std::size_t size)
    : items_(std::max(size, std::size_t{1})), size_(size) {}

template<class T>
void array_sequence<T>::swap(array_sequence& other) noexcept {

    using std::swap;
    swap(items_, other.items_);
    swap(size_, other.size_);
}

template<class T>
template<bool is_const>
class array_sequence<T>::base_iterator{
    private: 
        using iter = dynamic_array<T>::template base_iterator<is_const>;
        
        iter it_inner;
    public:
        using reference = std::conditional_t<is_const, const T&, T&>;
        using difference_type = ptrdiff_t;
        using value_type = T;
        using iterator_category = std::random_access_iterator_tag;

        base_iterator(iter it) : it_inner(it) {};
        base_iterator() : it_inner() {};

        base_iterator& operator++(){
            ++it_inner;
            return *this;
        }
        base_iterator& operator--(){
            --it_inner;
            return *this;
        }
        base_iterator operator++(int){
            auto tmp = *this;
            ++(*this);
            return tmp;
        }
        reference operator*() const { 
            return *it_inner;
        }

        base_iterator& operator+=(difference_type n) {
            it_inner += n;
            return *this;
        };
        base_iterator operator+(difference_type n) const { 
            auto tmp = *this; 
            tmp += n; 
            return tmp; 
        }
        base_iterator& operator-=(difference_type n) {
            it_inner -= n;
            return *this;
        }
        base_iterator operator-(difference_type n) const { 
            auto tmp = *this; 
            tmp -= n; 
            return tmp; 
        }
        difference_type operator-(const iterator& other) const {
            return it_inner - other.it_inner;
        }
        reference operator[](difference_type n) const { 
            return *(*this + n); 
        }
        auto operator<=>(const base_iterator<is_const>& other) const = default;
};

