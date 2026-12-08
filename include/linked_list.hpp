#pragma once

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>


template<class T>
class linked_list {
    private:
        struct node;

        std::shared_ptr<node> head;
        std::weak_ptr<node> tail;

    public:
        template<bool is_const>
        class base_iterator;
        struct sentinel {};

        using iterator = base_iterator<false>;
        using const_iterator = base_iterator<true>;
        
        linked_list() = default;
        linked_list(T* items, size_t size_);
        linked_list(const linked_list<T>& other);
        linked_list(std::initializer_list<T> init_list);

        ~linked_list() = default;

        linked_list<T>& operator=(const linked_list<T>& other);
        linked_list<T> operator+(const linked_list<T>& other) const;
        linked_list<T>& operator+=(const linked_list<T>& other);
        
        

        void pop_first() noexcept;
        void pop_last() noexcept;
        const T& first() const;
        const T& last() const;
        const T& at(size_t index) const;
        T& first();
        T& last();
        T& at(size_t index);
        size_t size() const noexcept;

        iterator begin();

        const_iterator begin() const;
        sentinel end() const;
        const_iterator cbegin() const;
        sentinel cend() const;

        
        template<class... Args>
        T& emplace_front(Args&&... args);
        template<class... Args>
        T& emplace_back(Args&&... args);

        template<class U>
        void append(U&& item);
        template<class U> 
        void prepend(U&& item);
        template<class U> 
        void insert_at(size_t index, U&& item);
        void splice(sentinel, linked_list& source, iterator position) noexcept;
        void remove(iterator pos);
        void remove_at(size_t index);
        void clear() noexcept;

        linked_list<T> get_sublist(size_t start_index, size_t end_index) const;
    
    private:
        void append_node(const std::shared_ptr<node>& item) noexcept;
        std::shared_ptr<node> get_node(size_t index) const;
};

template<class T>
template<bool is_const>
class linked_list<T>::base_iterator{
    private: 
        std::weak_ptr<node> ptr;
    public:
        using reference = std::conditional_t<is_const, const T&, T&>;
        using difference_type = ptrdiff_t;
        using value_type = T;
        using iterator_category = std::forward_iterator_tag;
    
        base_iterator(std::shared_ptr<node> ptr_) : ptr(ptr_) {};

        base_iterator& operator++(){
            ptr = ptr.lock()->next;
            return *this;
        };
        reference operator*() const {
            return ptr.lock()->value;
        }
        friend bool operator==(const base_iterator<is_const>& it, sentinel){
            return it.ptr.lock() == nullptr;
        }
        bool operator==(const base_iterator<is_const>& other) const {
            return ptr.lock() == other.ptr.lock();
        }

    private:
        friend class linked_list<T>;
};


template<class T> 
linked_list<T>::iterator linked_list<T>::begin() {
    return iterator(head);
};
template<class T> 
linked_list<T>::const_iterator linked_list<T>::begin() const {
    return cbegin();
};
template<class T> 
linked_list<T>::sentinel linked_list<T>::end() const {
    return cend();
};
template<class T> 
linked_list<T>::const_iterator linked_list<T>::cbegin() const{
    return const_iterator(head);
};
template<class T> 
linked_list<T>::sentinel linked_list<T>::cend() const {
    return {};
};

template<class T> 
linked_list<T>::linked_list(T* items, size_t size){
    for(; size > 0; --size){
        prepend(items[size - 1]);
    }
};
template<class T> 
linked_list<T>::linked_list(const linked_list<T>& other){
    for(const auto& el: other){
        append(el);
    }
};
template<class T> 
linked_list<T>::linked_list(std::initializer_list<T> init_list){
    for(auto el: init_list){
        append(el);
    }
};



template<class T>
template<class... Args>
T& linked_list<T>::emplace_front(Args&&... args) {

    auto new_node = std::make_shared<node>(std::forward<Args>(args)...);
    if (head) {
        new_node->next = head;
        head->prev = new_node;
    } else {
        tail = new_node;
    }
    head = new_node;

    return new_node->value;
}

template<class T>
template<class... Args>
T& linked_list<T>::emplace_back(Args&&... args) {

    auto new_node = std::make_shared<node>(std::forward<Args>(args)...);
    append_node(new_node);

    return new_node->value;
}

template<class T>
void linked_list<T>::append_node(const std::shared_ptr<node>& item) noexcept {

    auto previous = tail.lock();
    if (previous) {
        previous->next = item;
    } else {
        head = item;
    }

    item->prev = previous;
    tail = item;
}

template<class T>
void linked_list<T>::splice(sentinel, linked_list& source, iterator position) noexcept {

    auto item = position.ptr.lock();
    
    source.remove(position);
    item->next.reset();
    append_node(item);
}

template<class T>
template<class U>
void linked_list<T>::append(U&& item) {

    emplace_back(std::forward<U>(item));
}

template<class T>
template<class U>
void linked_list<T>::prepend(U&& item) {

    emplace_front(std::forward<U>(item));
}

template<class T> 
template<class U> 
void linked_list<T>::insert_at(size_t index, U&& item){
    if(index == 0) { prepend(std::forward<U>(item)); return; }
    
    auto behind = get_node(index - 1);
    if(behind->next == nullptr) { append(std::forward<U>(item)); return; }


    auto new_node = std::make_shared<node>(std::forward<U>(item));

    new_node->next = behind->next;
    new_node->prev = behind;

    behind->next->prev = new_node;
    behind->next = new_node;
};

template<class T>
void linked_list<T>::remove(iterator pos) {

    auto removed = pos.ptr.lock();
    auto previous = removed->prev.lock();
    auto next = removed->next;

    if (previous) {
        previous->next = next;
    } else {
        head = next;
    }

    if (next) {
        next->prev = previous;
    } else {
        tail = previous;
    }
}

template<class T>
void linked_list<T>::remove_at(size_t index) {

    auto position = begin();
    while (index != 0 && position != end()) {
        ++position;
        --index;
    }
    if (position == end()) {
        throw std::out_of_range("index out of range");
    }

    remove(position);
}

template<class T> 
void linked_list<T>::clear() noexcept{
    head.reset();
    tail.reset();
}

template<class T> 
size_t linked_list<T>::size() const noexcept{
    size_t count = 0;
    for(auto it = begin(); it != end(); ++it, ++count);
    return count;
};
template<class T>
const T& linked_list<T>::at(size_t index) const{
    return get_node(index)->value;
};
template<class T>
void linked_list<T>::pop_first() noexcept{
    if(head.get() == tail.lock().get()){
        head.reset();
        tail.reset();
    }
    else{
        head = head->next;
        head->prev.reset();
    }
};
template<class T>
void linked_list<T>::pop_last() noexcept{
    if(head.get() == tail.lock().get()){
        head.reset();
        tail.reset();
    }
    else {
        auto tmp = tail.lock();
        tail = tail.lock()->prev;
        tail.lock()->next.reset();
        tmp.reset();
    }
};
template<class T>
const T& linked_list<T>::first() const{
    if(head.get() == nullptr) 
        throw std::out_of_range("index out of range");
    return head->value;
};
template<class T>
const T& linked_list<T>::last() const{
    if(tail.lock() == nullptr) 
        throw std::out_of_range("index out of range");
    return tail.lock()->value;
};
template<class T>
T& linked_list<T>::at(size_t index) {
    return get_node(index)->value;
};
template<class T>
T& linked_list<T>::first() {
    if(head.get() == nullptr) 
        throw std::out_of_range("index out of range");
    return head->value;
};
template<class T>
T& linked_list<T>::last() {
    if(tail.lock() == nullptr) 
        throw std::out_of_range("index out of range");
    return tail.lock()->value;
};

template<class T>
std::shared_ptr<typename linked_list<T>::node> linked_list<T>::get_node(size_t index) const {
    if (index == 0) return head;

    node* cur = head.get();
    for(; index > 1; --index) {
        cur = cur->next.get();
        if(cur->next == nullptr) throw std::out_of_range("index out of range");
    }
    
    return cur->next;
};

template<class T>
linked_list<T> linked_list<T>::get_sublist(size_t start_index, size_t end_index) const {
    linked_list<T> sub;
    size_t count = 0;
    size_t i = 0;

    for (const auto& el: *this){
        if(i == end_index) {
            if(count != end_index - start_index) throw std::out_of_range("index out of range");
            return sub;
        }
        if(i++ < start_index) continue;
    
        sub.append(el);
        ++count;
    }
    
    if(count != end_index - start_index) throw std::out_of_range("index out of range");
    return sub;
};


template<class T> 
linked_list<T>& linked_list<T>::operator=(const linked_list<T>& other){
    if(this == &other) return *this;
    clear();
    for(const auto& el: other){
        append(el);
    }
    return *this;
}

template<class T>
linked_list<T> linked_list<T>::operator+(const linked_list<T>& other) const {
    linked_list<T> new_list;
    for(auto el1: *this) new_list.append(el1);
    for(auto el2: other) new_list.append(el2);
    return new_list;
}
template<class T>
linked_list<T>& linked_list<T>::operator+=(const linked_list<T>& other) {
    for(auto el: other) append(el);
    return *this;
}


template<class T>
struct linked_list<T>::node {
    std::shared_ptr<node> next;
    std::weak_ptr<node> prev;
    T value;

    template<class... Args>
    explicit node(Args&&... args) : value(std::forward<Args>(args)...) {

    }
};
