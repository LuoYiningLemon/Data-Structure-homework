#pragma once

#include <cstddef>
#include <iterator>
#include <memory>
#include <limits>
#include <stdexcept>
#include <utility>
#include <compare>

#include <initializer_list>

template <class T, class Alloc = std::allocator<T>>
struct Vector {
    using value_type = T;
    using allocator_type = Alloc;
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using pointer = T *;
    using const_pointer = T const *;
    using reference = T &;
    using const_reference = T const &;
    using iterator = T *;
    using const_iterator = T const *;
    using reverse_iterator = std::reverse_iterator<T *>;
    using const_reverse_iterator = std::reverse_iterator<T const *>;

    T *m_data;
    size_t m_size;
    size_t m_cap;
    [[no_unique_address]] Alloc m_alloc;

    Vector():m_data(nullptr),m_size(0),m_cap(0),m_alloc(Alloc()){}

    Vector(std::initializer_list<T> ilist, Alloc const &alloc = Alloc())
    : m_data(nullptr), m_size(0), m_cap(0), m_alloc(alloc) {
        reserve(ilist.size());
        for (auto &v : ilist) push_back(v);
    }

    explicit Vector(size_t n, Alloc const &alloc = Alloc())
    : m_data(nullptr), m_size(0), m_cap(0), m_alloc(alloc){
        reserve(n);      
    }

    Vector(size_t n, T const &val, Alloc const &alloc = Alloc())
    : m_data(nullptr), m_size(0), m_cap(0), m_alloc(alloc)
    {
        reserve(n);
        assign(n, val);
    }

    template <std::random_access_iterator InputIt>
    Vector(InputIt first, InputIt last, Alloc const &alloc = Alloc())
    : m_data(nullptr), m_size(0), m_cap(0), m_alloc(alloc){
        assign(first,last);
    }

    void clear(){
        for (size_t i = 0; i < m_size; ++i){
            std::destroy_at(m_data + i);
        }
        m_size = 0;
    }

    void resize(size_t n){
        if (n < m_size) {
            for (size_t i = n; i < m_size; ++i)
                {
                    std::destroy_at(m_data + i);
                }
        } else if (n > m_size) {
            reserve(n);
            for (size_t i = m_size; i < n; ++i)
                std::construct_at(m_data + i);
        }
        m_size = n;
    }

    void resize(size_t n, T const &val){
        if (n < m_size) {
            for (size_t i = n; i < m_size; ++i)
                std::destroy_at(m_data + i);
        } else if (n > m_size) {
            reserve(n);
            for (size_t i = m_size; i < n; ++i)
                std::construct_at(m_data + i, val);
        }
        m_size = n;
    }

    void shrink_to_fit(){
        if(m_size < m_cap){
            T *new_data = m_alloc.allocate(m_size);
            for (size_t i = 0; i < m_size; ++i){
                std::construct_at(new_data + i, std::move_if_noexcept(m_data[i]));
            }
            clear();
            if (m_data) {m_alloc.deallocate(m_data, m_cap);}
            m_data = new_data;
            m_cap = m_size;
        }
    }

    void reserve(size_t n){
        if(m_cap>=n){
            return ;
        }
        T *new_data=m_alloc.allocate(n);
        for (size_t i = 0; i < m_size; ++i){
                std::construct_at(new_data + i, std::move_if_noexcept(m_data[i]));
        }
        if (m_data) {m_alloc.deallocate(m_data, m_cap);}
        m_data = new_data;
        m_cap = n;
    }

    size_t capacity(){
        return m_cap;
    }

    size_t size(){
        return m_size;
    }

    bool empty(){
        return m_size==0;
    }

    T const &operator[](size_t i) const{
        return m_data[i];
    }

    T &operator[](size_t i){
        return m_data[i];
    }

    T const &at(size_t i) const{
        if (i >= m_size) throw std::out_of_range("Vector::at");
        return m_data[i];
    }

    T &at(size_t i){
        if (i >= m_size) throw std::out_of_range("Vector::at");
        return m_data[i];
    }

    Vector(Vector &&that)
        : m_data(that.m_data), m_size(that.m_size), m_cap(that.m_cap),
          m_alloc(std::move(that.m_alloc)) {
        that.m_data = nullptr;
        that.m_size = that.m_cap = 0;
    }

    Vector(Vector &&that, Alloc const &alloc)
        : m_data(nullptr), m_size(0), m_cap(0), m_alloc(alloc) {
        if (alloc == that.m_alloc) {
            m_data = that.m_data;
            m_size = that.m_size;
            m_cap = that.m_cap;
            that.m_data = nullptr;
            that.m_size = that.m_cap = 0;
        } else {
            assign(that.begin(), that.end());
        }
    }

    Vector &operator=(Vector &&that){
        if(this!=&that){
            clear();
            if(m_data){
                m_alloc.deallocate(m_data, m_cap);
                m_data=that.m_data;
                m_cap=that.m_cap;
                m_size=that.m_size;
                m_alloc = std::move(that.m_alloc);
                that.m_data=NULL;
                that.m_cap=0;
                that.m_size=0;
            }
        }
        return *this;
    }

    void swap(Vector &that){
        std::swap(m_data, that.m_data);
        std::swap(m_size, that.m_size);
        std::swap(m_cap, that.m_cap);
        std::swap(m_alloc, that.m_alloc);
    }

    Vector(Vector const &that): m_data(nullptr), m_size(0), m_cap(0), m_alloc(that.m_alloc) {
        assign(that.begin(), that.end());
    }

    Vector(Vector const &that, Alloc const &alloc)
        : m_data(nullptr), m_size(0), m_cap(0), m_alloc(alloc) {
        assign(that.begin(), that.end());
    }

    Vector &operator=(Vector const &that){
        if (this != &that) {
            assign(that.begin(), that.end());
        }
        return *this;
    }

    T const &front() const{
        return m_data[0];
    }

    T &front() {
        return m_data[0]; 
    }

    T const &back() const{
        return m_data[m_size-1];
    }

    T &back(){
        return m_data[m_size-1];
    }

    void push_back(T const &val) {
        if (m_size == m_cap) reserve(m_cap ? m_cap * 2 : 1);
        std::construct_at(m_data + m_size, val);
        ++m_size;
    }

    void push_back(T &&val) {
        if (m_size == m_cap) reserve(m_cap ? m_cap * 2 : 1);
        std::construct_at(m_data + m_size, std::move(val));
        ++m_size;
    }

    T *data(){return m_data;}

    T const *data() const{return m_data;}

    T const *cdata() {return m_data;}

    T *begin(){return m_data;}

    T *end(){return m_data+m_size;}

    T const *begin() const{return m_data;}

    T const *end() const {return m_data+m_size;}

    T const *cbegin(){return m_data;}

    T const *cend(){return m_data+m_size;}

    std::reverse_iterator<T *> rbegin(){return std::reverse_iterator(end()); }

    std::reverse_iterator<T *> rend(){return std::reverse_iterator(begin()); }

    std::reverse_iterator<T const *> crbegin(){return std::reverse_iterator(cend()); }

    std::reverse_iterator<T const *> crend(){return std::reverse_iterator(cbegin()); }

    void pop_back(){
        if (m_size) {
            --m_size;
            std::destroy_at(m_data + m_size);
        }
    }

    T *erase(T const *it) noexcept(std::is_nothrow_move_assignable_v<T>){
        return erase(it, it + 1);
    }

    T *erase(T const *first, T const *last) noexcept(std::is_nothrow_move_assignable_v<T>){
        size_t begining = first-m_data;
        size_t counts=last-first;
        for(size_t i=begining;i+counts<m_size;i++){
            m_data[i]=std::move(m_data[i+counts]);
        }
        for (size_t i = m_size - counts; i < m_size; ++i){
            std::destroy_at(m_data + i);
        }
        m_size=m_size-counts;
        return m_data + begining;
    }

    void assign(size_t n, T const &val){
        clear();
        reserve(n);
        for (size_t i = 0; i < n; ++i)
            std::construct_at(m_data + i, val);
        m_size = n;
    }

    template <std::random_access_iterator InputIt>
    void assign(InputIt first, InputIt last){
        clear();
        size_t n = last - first;
        reserve(n);
        for (size_t i = 0; i < n; ++i)
            std::construct_at(m_data + i, *(first + i));
        m_size = n;
    }

    void assign(std::initializer_list<T> ilist){
        assign(ilist.begin(), ilist.end());        
    }

    Vector &operator=(std::initializer_list<T> ilist){
        assign(ilist.begin(), ilist.end());
        return *this;
    }

    T *insert(T const *it, T &&val){
        size_t index=it-m_data;
        if(m_cap==m_size){
            reserve(m_cap ? m_cap * 2 : 1);
        }
        for(size_t i=m_size;i>index;i--){
            std::construct_at(m_data + i, std::move(m_data[i - 1]));
        }
        m_data[index]=std::move(val);
        ++m_size;
        return m_data + index;
    }

    T *insert(T const *it, T const &val){
        size_t idx = it - m_data;
        if (m_size == m_cap) reserve(m_cap ? m_cap * 2 : 1);
        for (size_t i = m_size; i > idx; --i)
            std::construct_at(m_data + i, std::move(m_data[i - 1]));
        m_data[idx] = val;
        ++m_size;
        return m_data + idx;
    }

    T *insert(T const *it, size_t n, T const &val){
        size_t idx = it - m_data;
        reserve(m_size + n);
        for (size_t i = m_size; i > idx; --i)
            std::construct_at(m_data + i + n - 1, std::move(m_data[i - 1]));
        for (size_t i = 0; i < n; ++i)
            std::construct_at(m_data + idx + i, val);
        m_size += n;
        return m_data + idx;
    }

    template <std::random_access_iterator InputIt>
    T *insert(T const *it, InputIt first, InputIt last){
        size_t idx = it - m_data;
        size_t n = last - first;
        reserve(m_size + n);
        for (size_t i = m_size; i > idx; --i)
            std::construct_at(m_data + i + n - 1, std::move(m_data[i - 1]));
        for (size_t i = 0; i < n; ++i)
            std::construct_at(m_data + idx + i, *(first + i));
        m_size += n;
        return m_data + idx;
    }

    T *insert(T const *it, std::initializer_list<T> ilist){
        return insert(it, ilist.begin(), ilist.end());
    }

    ~Vector(){
        clear();
        if (m_data) m_alloc.deallocate(m_data, m_cap);
    }

    bool operator==(Vector const &that) const{
        if (m_size != that.m_size) return false;
        auto it1 = begin(), it2 = that.begin();
        for (; it1 != end(); ++it1, ++it2)
           if (!std::equal_to<T>{}(*it1, *it2)) return false;
        return true;
    }
};
