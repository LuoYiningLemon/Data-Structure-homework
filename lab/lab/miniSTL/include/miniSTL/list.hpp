#pragma once

#include <cstddef>
#include <iterator>
#include <memory>
#include <limits>
#include <stdexcept>
#include <utility>
#include <compare>
#include <initializer_list>
#include <algorithm> 

template <class T>
struct ListBaseNode {
    ListBaseNode *m_next;
    ListBaseNode *m_prev;

    inline T &value() ;

    inline T const &value() const ;
};

template <class T>
struct ListValueNode : ListBaseNode<T> {
    union {
        T m_value;
    };
};

template <class T>
inline T &ListBaseNode<T>::value() {
    return static_cast<ListValueNode<T> &>(*this).m_value;
}

template <class T>
inline T const &ListBaseNode<T>::value() const {
    return static_cast<ListValueNode<T> const &>(*this).m_value;
}

template <class T, class Alloc = std::allocator<T>>
struct List {
    using value_type = T;
    using allocator_type = Alloc;
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using pointer = T *;
    using const_pointer = T const *;
    using reference = T &;
    using const_reference = T const &;

private:
    using ListNode = ListBaseNode<T>;
    using AllocNode = typename std::allocator_traits<Alloc>::template rebind_alloc<ListValueNode<T>>;

    ListNode m_dummy;
    size_t m_size;
    [[no_unique_address]] Alloc m_alloc; 
    
    ListNode *newNode() {
        AllocNode allocNode{m_alloc};
        return std::allocator_traits<AllocNode>::allocate(allocNode, 1);
    }

    void deleteNode(ListNode *node) noexcept {
        AllocNode allocNode{m_alloc};
        std::allocator_traits<AllocNode>::deallocate(allocNode, static_cast<ListValueNode<T> *>(node), 1);
    }
public:
    List():m_size(0)
    {
        m_dummy.m_next= m_dummy.m_prev=&m_dummy;
    }

    List(List &&that):m_size(that.m_size),m_alloc(std::move(that.m_alloc)){
        m_dummy.m_next=that.m_dummy.m_next;
        m_dummy.m_prev=that.m_dummy.m_prev;
        m_dummy.m_next->m_prev = &m_dummy;
        m_dummy.m_prev->m_next = &m_dummy;
        that.m_dummy.m_next = that.m_dummy.m_prev = &that.m_dummy;
        that.m_size = 0;
    }

    List(List const &that):List(){
        for(T const &x : that){
            push_back(x);
        }
    }

    List &operator=(List const &that){
        if (this != &that) {
            clear();
            for (T const &x : that) push_back(x);
        }
        return *this;
    }

    bool empty(){
        return m_size==0;
    }

    T &front(){
        return m_dummy.m_next->value();
    }

    T &back(){
        return m_dummy.m_prev->value();
    }

    T const &front() const{ return m_dummy.m_next->value(); }

    T const &back() const{  return m_dummy.m_prev->value(); }

    explicit List(size_t n, Alloc const &alloc = Alloc()):m_size(0),m_alloc(alloc){
        m_dummy.m_next=m_dummy.m_prev=&m_dummy;
        for(size_t i=0;i<n;i++){
            push_back(T( ));
        }
    }

    List(size_t n, T const &val, Alloc const &alloc = Alloc()):m_size(0),m_alloc(alloc){
        m_dummy.m_next=m_dummy.m_prev=&m_dummy;
        for(size_t i=0;i<n;i++){
            push_back(val);
        }
    }

    template <std::input_iterator InputIt>
    List(InputIt first, InputIt last, Alloc const &alloc = Alloc()):m_size(0),m_alloc(alloc){
        m_dummy.m_next = m_dummy.m_prev = &m_dummy;
        while (first!=last)
        {
            push_back(*first);
            first++;
        }
        
    }

    List(std::initializer_list<T> ilist, Alloc const &alloc = Alloc()) : m_size(0), m_alloc(alloc) {
        m_dummy.m_next = m_dummy.m_prev = &m_dummy;
        for (const T &x : ilist) {push_back(x);}
    }

    List &operator=(std::initializer_list<T> ilist){
        clear();
        for (T const &x : ilist) {push_back(x);}
        return *this;
    }

    size_t size(){
        return m_size;
    }

    template <std::input_iterator InputIt>
    void assign(InputIt first, InputIt last){
        clear();
        while (first!=last)
        {
            push_back(*first);
            first++;
        }
    }

    void assign(std::initializer_list<T> ilist){
        clear();
        for (const T &x : ilist) {push_back(x);}
    }

    void assign(size_t n, T const &val){
        clear();
        for (size_t i = 0; i < n; ++i) {push_back(val);}
    }

    void push_back(T const &val) {
        ListNode *node = newNode(); 
        
        AllocNode allocNode{m_alloc};

        std::allocator_traits<AllocNode>::construct(allocNode, &static_cast<ListValueNode<T>*>(node)->m_value, val);
        
        ListNode *prev = m_dummy.m_prev;
        node->m_prev = prev;
        node->m_next = &m_dummy;
        prev->m_next = node;
        m_dummy.m_prev = node;
        
        ++m_size; 
    }

    void push_back(T &&val) {
        ListNode *node = newNode();

        AllocNode allocNode{m_alloc};

        std::allocator_traits<AllocNode>::construct(allocNode, &static_cast<ListValueNode<T>*>(node)->m_value, std::move(val));

        
        ListNode *prev = m_dummy.m_prev;
        node->m_prev = prev;
        node->m_next = &m_dummy;
        prev->m_next = node;
        m_dummy.m_prev = node;
        
        ++m_size;
    }


    void push_front(T const &val){
        ListNode *node = newNode();

        AllocNode allocNode{m_alloc};

        std::allocator_traits<AllocNode>::construct(allocNode, &static_cast<ListValueNode<T>*>(node)->m_value, val);

        ListNode *next = m_dummy.m_next;
        node->m_next = next;
        node->m_prev = &m_dummy;
        next->m_prev = node;
        m_dummy.m_next = node;
        
        ++m_size;
    }

    void push_front(T &&val){
        ListNode *node = newNode();

        AllocNode allocNode{m_alloc};

        std::allocator_traits<AllocNode>::construct(allocNode, &static_cast<ListValueNode<T>*>(node)->m_value, std::move(val));
        
        ListNode *next = m_dummy.m_next;
        node->m_next = next;
        node->m_prev = &m_dummy;
        next->m_prev = node;
        m_dummy.m_next = node;
        
        ++m_size;
    }

    ~List(){clear();}

    void clear(){
        while (!empty()) pop_back();
    }

    struct iterator {
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = ptrdiff_t;
        using pointer = T *;
        using reference = T &;

    private:
        ListNode *m_curr;

        friend List;

        explicit iterator(ListNode *curr):m_curr(curr){}

    public:
        iterator() = default;

        iterator &operator++(){
            m_curr=m_curr->m_next;
            return *this;
        }

        iterator operator++(int){
            auto temp = *this;
            ++*this;
            return temp;
        }

        iterator &operator--(){
            m_curr=m_curr->m_prev;
            return *this;
        }

        iterator operator--(int){
            auto temp = *this;
            --*this;
            return temp;
        }

        T &operator*(){
            return m_curr->value();
        }

        bool operator!=(iterator const &that) const{
            return m_curr != that.m_curr;
        }

        bool operator==(iterator const &that) const{
             return m_curr == that.m_curr; 
        }
    };

    struct const_iterator {
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = ptrdiff_t;
        using pointer = T const *;
        using reference = T const &;

    private:
        ListNode const *m_curr;

        friend List;

        explicit const_iterator(ListNode const *curr) : m_curr(curr) {}

    public:
        const_iterator()=default;

        const_iterator(iterator that):m_curr(that.m_curr){}

        explicit operator iterator(){
            return iterator{const_cast<ListNode *>(m_curr)};
        }

        const_iterator &operator++(){ 
            m_curr = m_curr->m_next;
            return *this;
        }

        const_iterator operator++(int){
            auto temp = *this;
            ++*this;
            return temp;
        }

        const_iterator &operator--(){
            m_curr = m_curr->m_prev;
            return *this;
        }

        const_iterator operator--(int){
            auto temp = *this;
            --*this;
            return temp;
        }

        T const &operator*() const {
            return m_curr->value();
        }

        bool operator!=(const_iterator const &that) const{
            return m_curr != that.m_curr;
        }

        bool operator==(const_iterator const &that) const{
            return m_curr == that.m_curr; 
        }
    };

    iterator begin(){
        return iterator{m_dummy.m_next};
    }

    iterator end(){
        return iterator{&m_dummy};
    }

    const_iterator cbegin() const{
        return const_iterator{m_dummy.m_next};
    }

    const_iterator cend() const{
        return const_iterator{&m_dummy};
    }
    const_iterator begin() const{
        return cbegin();
    }

    const_iterator end() const {
        return cend();
    }

    using reverse_iterator = std::reverse_iterator<iterator>;
    using reverse_const_iterator = std::reverse_iterator<const_iterator>;

    reverse_iterator rbegin() { return reverse_iterator(end()); }

    reverse_iterator rend(){ return reverse_iterator(begin()); }

    reverse_const_iterator crbegin() const { return reverse_const_iterator(cend()); } // 修正: 基于 cend
    reverse_const_iterator crend() const { return reverse_const_iterator(cbegin()); } // 修正: 基于 cbegin

    reverse_const_iterator rbegin() const { return crbegin(); }

    reverse_const_iterator rend() const{ return crend(); }

    iterator erase(const_iterator pos){
        ListNode *node = const_cast<ListNode *>(pos.m_curr);
        auto next = node->m_next;
        auto prev = node->m_prev;
        prev->m_next = next;
        next->m_prev = prev;
        std::destroy_at(&node->value());
        deleteNode(node);
        --m_size;
        return iterator{next};
    }

    iterator erase(const_iterator first, const_iterator last){
        auto it = first;
        while (it != last) it = erase(it);
        return iterator(const_cast<ListNode *>(last.m_curr));
    }

    void pop_front(){
        if (!empty()) erase(cbegin());
    }

    void pop_back(){
        if (!empty()) {erase(--cend());}
    }

    iterator insert(const_iterator pos, const T &val){
        ListNode *curr = newNode();

        AllocNode allocNode{m_alloc};

        std::allocator_traits<AllocNode>::construct(allocNode, &static_cast<ListValueNode<T>*>(curr)->m_value, val);

        ListNode *next = const_cast<ListNode *>(pos.m_curr);
        ListNode *prev = next->m_prev;

        curr->m_prev = prev;
        prev->m_next = curr;
        curr->m_next = next;
        next->m_prev = curr;
        
        ++m_size;
        return iterator{curr};
    }

    iterator insert(const_iterator pos, T &&val){
        ListNode *curr = newNode();
        
        AllocNode allocNode{m_alloc};

        std::allocator_traits<AllocNode>::construct(allocNode, &static_cast<ListValueNode<T>*>(curr)->m_value, std::move(val));

        ListNode *next = const_cast<ListNode *>(pos.m_curr);
        ListNode *prev = next->m_prev;

        curr->m_prev = prev;
        prev->m_next = curr;
        curr->m_next = next;
        next->m_prev = curr;
        
        ++m_size;
        return iterator{curr};
    }

    iterator insert(const_iterator pos, size_t n, T const &val){
        iterator ret = iterator(const_cast<ListNode *>(pos.m_curr));
        for (size_t i = 0; i < n; ++i) {
            iterator current_inserted = insert(pos, val);
            if (i == 0) ret = current_inserted;
        }
        return ret;
    }

    template <std::input_iterator InputIt>
    iterator insert(const_iterator pos, InputIt first, InputIt last){
        iterator ret = iterator(const_cast<ListNode *>(pos.m_curr));
        bool first_element = true;
        for (; first != last; ++first) {
            iterator current_inserted = insert(pos, *first);
            if (first_element) {
                ret = current_inserted;
                first_element = false;
            }
        }
        return ret;
    }

    iterator insert(const_iterator pos, std::initializer_list<T> ilist) {
        return insert(pos, ilist.begin(), ilist.end());
    }

    bool operator==(List const &that) const{
        if (m_size != that.m_size) return false;
        auto it1 = begin(), it2 = that.begin();
        for (; it1 != end(); ++it1, ++it2)
            if (!std::equal_to<T>{}(*it1, *it2)) return false;
        return true;
    }
};