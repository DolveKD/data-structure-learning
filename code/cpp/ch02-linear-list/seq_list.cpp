// ============================================================================
// 顺序表（动态数组实现）
// ----------------------------------------------------------------------------
// 编译: g++ -std=c++17 -Wall -Wextra -O2 -o seq_list seq_list.cpp
// 运行: ./seq_list            (Windows PowerShell: .\seq_list.exe)
//
// 要点:
//   1. 底层是一块连续的动态数组，支持 O(1) 随机访问;
//   2. 容量不足时按「倍数」扩容，push_back 均摊 O(1)（详见 notes/1.2.2-算法的时间复杂度.md）;
//   3. 中间插入/删除要搬移元素，最坏 O(n);
//   4. 拷贝必须是深拷贝，否则两个对象会 delete 同一块内存。
// ============================================================================

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

template <typename T>
class SeqList {
public:
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    SeqList() = default;

    explicit SeqList(std::size_t capacity) { reserve(capacity); }

    // 深拷贝：新开一块内存，逐个复制元素
    SeqList(const SeqList& other) { copy_from(other); }

    // 拷贝赋值用「复制并交换」：复制失败时原对象仍完好
    SeqList& operator=(const SeqList& other) {
        if (this != &other) {
            SeqList tmp(other);
            swap(tmp);
        }
        return *this;
    }

    SeqList(SeqList&& other) noexcept
        : data_(other.data_), cap_(other.cap_), size_(other.size_) {
        other.data_ = nullptr;
        other.cap_ = 0;
        other.size_ = 0;
    }

    SeqList& operator=(SeqList&& other) noexcept {
        if (this != &other) {
            SeqList tmp(std::move(other));
            swap(tmp);
        }
        return *this;
    }

    ~SeqList() { delete[] data_; }

    void swap(SeqList& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(cap_, other.cap_);
        std::swap(size_, other.size_);
    }

    // ---------------- 基本状态 ----------------
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return cap_; }
    bool empty() const { return size_ == 0; }

    // 只清元素、不释放内存（与 STL 容器行为一致）
    void clear() { size_ = 0; }

    // ---------------- 扩容 ----------------
    // 按倍数扩容是摊还 O(1) 的关键；每次只加固定大小会退化成均摊 O(n)
    void reserve(std::size_t new_cap) {
        if (new_cap <= cap_) return;
        T* fresh = new T[new_cap];
        for (std::size_t i = 0; i < size_; ++i) fresh[i] = std::move(data_[i]);
        delete[] data_;
        data_ = fresh;
        cap_ = new_cap;
    }

    // ---------------- 元素访问 ----------------
    T& operator[](std::size_t index) { return data_[index]; }
    const T& operator[](std::size_t index) const { return data_[index]; }

    T& at(std::size_t index) {
        if (index >= size_) throw std::out_of_range("SeqList::at: 下标越界");
        return data_[index];
    }

    const T& at(std::size_t index) const {
        if (index >= size_) throw std::out_of_range("SeqList::at: 下标越界");
        return data_[index];
    }

    T& front() { return at(0); }
    T& back() { return at(size_ - 1); }

    // ---------------- 插入 ----------------
    void push_back(const T& value) {
        if (size_ == cap_) reserve(cap_ == 0 ? 1 : cap_ * 2);
        data_[size_++] = value;
    }

    // 在 index 处插入，index 取值范围 [0, size_]
    void insert(std::size_t index, const T& value) {
        if (index > size_) throw std::out_of_range("SeqList::insert: 位置非法");
        if (size_ == cap_) reserve(cap_ == 0 ? 1 : cap_ * 2);
        // 从后往前搬移，避免覆盖尚未移动的元素
        for (std::size_t i = size_; i > index; --i) data_[i] = std::move(data_[i - 1]);
        data_[index] = value;
        ++size_;
    }

    // ---------------- 删除 ----------------
    void pop_back() {
        if (size_ == 0) throw std::out_of_range("SeqList::pop_back: 表为空");
        --size_;
    }

    void erase(std::size_t index) {
        if (index >= size_) throw std::out_of_range("SeqList::erase: 位置非法");
        for (std::size_t i = index; i + 1 < size_; ++i) data_[i] = std::move(data_[i + 1]);
        --size_;
    }

    // ---------------- 查找与就地操作 ----------------
    std::size_t find(const T& value) const {
        for (std::size_t i = 0; i < size_; ++i)
            if (data_[i] == value) return i;
        return npos;
    }

    void reverse() {
        for (std::size_t i = 0, j = size_; i + 1 < j; ++i, --j)
            std::swap(data_[i], data_[j - 1]);
    }

    void sort() {
        if (size_ > 1) std::sort(data_, data_ + size_);
    }

private:
    void copy_from(const SeqList& other) {
        T* fresh = nullptr;
        if (other.cap_ > 0) {
            fresh = new T[other.cap_];
            for (std::size_t i = 0; i < other.size_; ++i) fresh[i] = other.data_[i];
        }
        delete[] data_;
        data_ = fresh;
        cap_ = other.cap_;
        size_ = other.size_;
    }

    T* data_ = nullptr;     // 动态数组首地址
    std::size_t cap_ = 0;   // 已申请的容量
    std::size_t size_ = 0;  // 当前元素个数
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const SeqList<T>& list) {
    os << '[';
    for (std::size_t i = 0; i < list.size(); ++i) {
        if (i > 0) os << ", ";
        os << list[i];
    }
    return os << "] (size=" << list.size() << ", capacity=" << list.capacity() << ')';
}

int main() {
    std::cout << "==== 1. 尾插：观察容量按倍数增长 ====" << std::endl;
    SeqList<int> nums;
    for (int i = 1; i <= 5; ++i) {
        nums.push_back(i * 10);
        std::cout << "push_back(" << i * 10 << ") -> " << nums << '\n';
    }

    std::cout << "\n==== 2. 按下标插入 ====" << std::endl;
    nums.insert(2, 99);
    std::cout << "insert(2, 99) -> " << nums << '\n';

    std::cout << "\n==== 3. 删除 ====" << std::endl;
    nums.erase(0);
    std::cout << "erase(0)      -> " << nums << '\n';
    nums.pop_back();
    std::cout << "pop_back()    -> " << nums << '\n';

    std::cout << "\n==== 4. 查找（未找到时返回 npos） ====" << std::endl;
    std::cout << "find(30)         = " << nums.find(30) << '\n';
    std::cout << "find(31) 找到了吗? " << (nums.find(31) == SeqList<int>::npos ? "没有，返回 npos" : "找到了") << '\n';

    std::cout << "\n==== 5. 就地逆置 ====" << std::endl;
    nums.reverse();
    std::cout << "reverse()     -> " << nums << '\n';

    std::cout << "\n==== 6. 拷贝是深拷贝，副本改动不影响原表 ====" << std::endl;
    SeqList<int> copy = nums;
    copy.push_back(777);
    std::cout << "原表 : " << nums << '\n';
    std::cout << "副本 : " << copy << '\n';

    SeqList<int> moved = std::move(copy);  // 移动后 copy 处于有效但未指定状态，不应再读
    std::cout << "移动 : " << moved << '\n';

    std::cout << "\n==== 7. 越界访问抛异常而不是读脏内存 ====" << std::endl;
    try {
        nums.at(100) = 0;
    } catch (const std::out_of_range& e) {
        std::cout << "捕获异常: " << e.what() << '\n';
    }

    std::cout << "\n==== 8. 模板对 std::string 同样适用 ====" << std::endl;
    SeqList<std::string> words;
    words.push_back("data");
    words.push_back("structure");
    words.push_back("learning");
    words.insert(1, "and");
    std::cout << words << '\n';

    return 0;
}
