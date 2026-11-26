// ============================================================================
// 单链表（带头结点 / 哑结点）
// ----------------------------------------------------------------------------
// 编译: g++ -std=c++17 -Wall -Wextra -O2 -o singly_linked_list singly_linked_list.cpp
// 运行: ./singly_linked_list     (Windows PowerShell: .\singly_linked_list.exe)
//
// 为什么带头结点:
//   1. 空表和非空表的处理统一了 —— 不用为「在第一个位置插入/删除」写特判;
//   2. 头指针永远不为空，指针操作少一类边界错误。
// 代价: 多一个结点（几个字节），但换来代码简单，考试和工程里都值得。
//
// 要点:
//   1. 按下标访问是 O(n)，不能随机访问;
//   2. 已知前驱时插入/删除是 O(1)，但「找到前驱」本身是 O(n);
//   3. 尾插不维护尾指针就是 O(n) —— 这就是为什么实际实现常额外存一个 tail。
// ============================================================================

#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

template <typename T>
class SinglyLinkedList {
private:
    struct Node {
        T value;
        Node* next;
    };

public:
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    SinglyLinkedList() : head_(new Node{T{}, nullptr}) {}

    SinglyLinkedList(std::initializer_list<T> init) : SinglyLinkedList() {
        for (const T& value : init) push_back(value);
    }

    SinglyLinkedList(const SinglyLinkedList& other) : head_(new Node{T{}, nullptr}) {
        Node* tail = head_;
        for (const Node* p = other.head_->next; p != nullptr; p = p->next) {
            tail->next = new Node{p->value, nullptr};
            tail = tail->next;
            ++size_;
        }
    }

    SinglyLinkedList& operator=(const SinglyLinkedList& other) {
        if (this != &other) {
            SinglyLinkedList tmp(other);
            swap(tmp);
        }
        return *this;
    }

    SinglyLinkedList(SinglyLinkedList&& other) noexcept : head_(other.head_), size_(other.size_) {
        other.head_ = nullptr;  // 防止被移走的对象析构时把整条链表删掉
        other.size_ = 0;
    }

    SinglyLinkedList& operator=(SinglyLinkedList&& other) noexcept {
        if (this != &other) {
            SinglyLinkedList tmp(std::move(other));
            swap(tmp);
        }
        return *this;
    }

    ~SinglyLinkedList() {
        clear();
        delete head_;  // 哑结点本身
    }

    void swap(SinglyLinkedList& other) noexcept {
        std::swap(head_, other.head_);
        std::swap(size_, other.size_);
    }

    // ---------------- 基本状态 ----------------
    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    // ---------------- 插入 ----------------
    void push_front(const T& value) {
        head_->next = new Node{value, head_->next};  // O(1)
        ++size_;
    }

    // 没有尾指针，尾插只能从头走一遍 -> O(n)
    void push_back(const T& value) {
        Node* tail = head_;
        while (tail->next != nullptr) tail = tail->next;
        tail->next = new Node{value, nullptr};
        ++size_;
    }

    // 在第 index 个位置插入，index ∈ [0, size_]；index == 0 等价于头插
    void insert(std::size_t index, const T& value) {
        if (index > size_) throw std::out_of_range("insert: 位置非法");
        Node* prev = head_;
        for (std::size_t i = 0; i < index; ++i) prev = prev->next;
        prev->next = new Node{value, prev->next};
        ++size_;
    }

    // ---------------- 删除 ----------------
    void pop_front() { erase(0); }

    void erase(std::size_t index) {
        if (index >= size_) throw std::out_of_range("erase: 位置非法");
        Node* prev = head_;
        for (std::size_t i = 0; i < index; ++i) prev = prev->next;
        Node* victim = prev->next;
        prev->next = victim->next;  // 先把链接上，再释放结点
        delete victim;
        --size_;
    }

    void clear() {
        if (head_ == nullptr) {  // 被 move 走的对象只剩下空壳
            size_ = 0;
            return;
        }
        Node* p = head_->next;
        while (p != nullptr) {
            Node* next = p->next;
            delete p;
            p = next;
        }
        head_->next = nullptr;
        size_ = 0;
    }

    // ---------------- 查找与就地操作 ----------------
    std::size_t find(const T& value) const {
        std::size_t index = 0;
        for (const Node* p = head_->next; p != nullptr; p = p->next, ++index)
            if (p->value == value) return index;
        return npos;
    }

    // 就地逆置（三指针法）：把每个结点的 next 指向前驱，最后让哑结点指向新的首结点
    void reverse() {
        Node* prev = nullptr;
        Node* cur = head_->next;
        while (cur != nullptr) {
            Node* next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }
        head_->next = prev;
    }

    template <typename U>
    friend std::ostream& operator<<(std::ostream& os, const SinglyLinkedList<U>& list);

private:
    Node* head_ = nullptr;  // 永远指向哑结点
    std::size_t size_ = 0;
};

template <typename U>
std::ostream& operator<<(std::ostream& os, const SinglyLinkedList<U>& list) {
    os << '[';
    bool first = true;
    for (const auto* p = list.head_->next; p != nullptr; p = p->next) {
        if (!first) os << ", ";
        os << p->value;
        first = false;
    }
    return os << "] (size=" << list.size_ << ')';
}

int main() {
    std::cout << "==== 1. 尾插 ====" << std::endl;
    SinglyLinkedList<int> list;
    for (int i = 1; i <= 5; ++i) list.push_back(i * 10);
    std::cout << list << '\n';

    std::cout << "\n==== 2. 头插 O(1) ====" << std::endl;
    list.push_front(5);
    std::cout << "push_front(5)  -> " << list << '\n';

    std::cout << "\n==== 3. 中间插入 ====" << std::endl;
    list.insert(3, 99);
    std::cout << "insert(3, 99)  -> " << list << '\n';

    std::cout << "\n==== 4. 删除 ====" << std::endl;
    list.erase(0);
    std::cout << "erase(0)       -> " << list << '\n';
    list.pop_front();
    std::cout << "pop_front()    -> " << list << '\n';

    std::cout << "\n==== 5. 查找（未找到时返回 npos） ====" << std::endl;
    std::cout << "find(30)         = " << list.find(30) << '\n';
    std::cout << "find(31) 找到了吗? " << (list.find(31) == SinglyLinkedList<int>::npos ? "没有，返回 npos" : "找到了") << '\n';

    std::cout << "\n==== 6. 就地逆置 ====" << std::endl;
    list.reverse();
    std::cout << "reverse()      -> " << list << '\n';

    std::cout << "\n==== 7. 拷贝是深拷贝 ====" << std::endl;
    SinglyLinkedList<int> copy = list;
    copy.push_back(888);
    std::cout << "原链表 : " << list << '\n';
    std::cout << "副本   : " << copy << '\n';

    SinglyLinkedList<int> moved = std::move(copy);
    std::cout << "移动后 : " << moved << '\n';

    std::cout << "\n==== 8. 越界操作抛异常 ====" << std::endl;
    try {
        list.erase(100);
    } catch (const std::out_of_range& e) {
        std::cout << "捕获异常: " << e.what() << '\n';
    }

    std::cout << "\n==== 9. 模板对 std::string 同样适用 ====" << std::endl;
    SinglyLinkedList<std::string> words{"data", "structure"};
    words.push_back("learning");
    words.insert(1, "and");
    std::cout << words << '\n';

    return 0;
}
