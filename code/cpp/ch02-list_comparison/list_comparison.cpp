#include <algorithm>
#include <iostream>

// 2.3.6 对同一张表做相同操作。只数旧元素搬移和找前驱的步数，不测耗时。
// 用固定的 4 个元素和 1 个备用位置，排除扩容和内存分配的影响。
constexpr int n = 4;
struct Node
{
    int data;
    Node *next;
};

// 每组实验都从 10, 16, 27, 35 开始。用局部结点模拟分散存储，离开函数自动回收。
bool CompareAt(int i, bool insert, int &moves, int &steps)
{
    int a[n + 1] = {10, 16, 27, 35};
    Node d{35, nullptr}, c{27, &d}, b{16, &c}, first{10, &b};
    Node head{0, &first}, extra{20, nullptr};
    moves = steps = 0;
    if (i < 1 || i > (insert ? n + 1 : n))
        return false;

    Node *p = &head;
    for (int j = 0; j < i - 1; ++j)
    {
        p = p->next;                  // 走到第 i-1 位
        ++steps;
    }
    if (insert)
    {
        for (int j = n; j >= i; --j)
        {
            a[j] = a[j - 1];          // 从右向左，给 a[i-1] 腾位置
            ++moves;
        }
        a[i - 1] = extra.data;
        extra.next = p->next;
        p->next = &extra;
    }
    else
    {
        if (a[i - 1] != p->next->data)
            return false;             // 两边应该删掉同一个值
        for (int j = i; j < n; ++j)
        {
            a[j - 1] = a[j];          // 从左向右填空
            ++moves;
        }
        p->next = p->next->next;       // 本例结点不是 new 出来的，只需断开
    }

    // 核对整表，检查过程不计入实验步数。
    Node *q = head.next;
    int length = insert ? n + 1 : n - 1;
    for (int j = 0; j < length; ++j)
    {
        if (!q || q->data != a[j])
            return false;
        q = q->next;
    }
    return q == nullptr;
}

int main()
{
    int passed = 0, failed = 0;
    auto check = [&](bool ok, const char *name) {
        if (ok)
            ++passed;
        else
            ++failed;
        std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
    };
    for (bool insert : {true, false})
    {
        int count = insert ? n + 1 : n;  // 合法位序数
        int totalMoves = 0, totalSteps = 0;
        std::cout << (insert ? "insert" : "delete") << "  i  moves  steps\n";
        for (int i = 1; i <= count; ++i)
        {
            int moves, steps;
            bool same = CompareAt(i, insert, moves, steps);
            std::cout << "        " << i << "    " << moves << "      " << steps << "  ";
            check(same && moves == count - i && steps == i - 1, "contents and counts");
            totalMoves += moves;
            totalSteps += steps;
        }
        int expected = count * (count - 1) / 2;
        check(totalMoves == expected && totalSteps == expected, "totals");
        std::cout << "mean moves = " << double(totalMoves) / count
                  << ", mean steps = " << double(totalSteps) / count << '\n';
        int moves, steps;
        check(!CompareAt(0, insert, moves, steps) && !CompareAt(count + 1, insert, moves, steps),
              "invalid positions");
    }

    // 按位和按值是两个问题。下面的数据已排好序，才能使用折半查找。
    const int a[n] = {10, 16, 27, 35};
    Node d{35, nullptr}, c{27, &d}, b{16, &c}, first{10, &b}, head{0, &first};
    Node *p = &head;
    for (int i = 1; i <= n; ++i)
    {
        p = p->next;
        check(a[i - 1] == p->data, "direct indexing versus walking from head");
    }
    for (int key : {10, 27, 28, 35, 42})
    {
        bool found = std::binary_search(a, a + n, key);
        p = head.next;
        while (p && p->data < key)
            p = p->next;              // 有序时可以提前停止，最坏仍需走完整条链
        check(found == (p && p->data == key), "binary versus ordered linear search");
    }
    std::cout << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
