#include <iostream>

// 2.3.5 用数组下标代替指针。0 号槽是头结点，最多存 9 个数据元素。
constexpr int MaxSize = 10;
constexpr int End = -1;   // 已在链中，后面没有结点
constexpr int Free = -2;  // 还未使用或已被回收
struct Node
{
    int data;
    int next;
};
using SLinkList = Node[MaxSize];

void InitList(SLinkList &a)
{
    a[0].next = End;
    for (int k = 1; k < MaxSize; ++k)
        a[k].next = Free;  // 只看游标判断空闲，不读取空位的 data
}

bool Empty(const SLinkList &a)
{
    return a[0].next == End;
}

// 返回第 i 个结点的物理下标。位序 0 对应头结点，失败返回 -1。
int GetElem(const SLinkList &a, int i)
{
    if (i < 0)
        return End;
    int p = 0;
    for (int step = 0; step < i && p != End; ++step)
        p = a[p].next;
    return p;
}

int LocateElem(const SLinkList &a, int data)
{
    for (int p = a[0].next; p != End; p = a[p].next)
        if (a[p].data == data)
            return p;
    return End;
}

bool ListInsert(SLinkList &a, int i, int data)
{
    if (i < 1)
        return false;
    int p = GetElem(a, i - 1);        // 先确认前驱存在，避免失败时占用空位
    if (p == End)
        return false;
    int s = 1;
    while (s < MaxSize && a[s].next != Free)
        ++s;
    if (s == MaxSize)
        return false;                 // 没找到空位，不能访问 a[MaxSize]
    a[s].data = data;
    a[s].next = a[p].next;            // 保住原后继
    a[p].next = s;                    // 再接入新结点，其他元素不动
    return true;
}

bool ListDelete(SLinkList &a, int i, int &data)
{
    if (i < 1)
        return false;
    int p = GetElem(a, i - 1);
    if (p == End || a[p].next == End)
        return false;                 // 前驱不存在，或前驱已经是尾结点
    int q = a[p].next;
    data = a[q].data;
    a[p].next = a[q].next;            // 让前驱跳过 q
    a[q].next = Free;                 // 最后才回收，否则会把 -2 接进链里
    return true;
}

void PrintList(const SLinkList &a)
{
    std::cout << "HEAD[0]";
    for (int p = a[0].next; p != End; p = a[p].next)
        std::cout << " -> " << a[p].data << '[' << p << ']';
    std::cout << " -> END\n";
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
    SLinkList a;
    InitList(a);
    int value = 99;
    std::cout << "Node = " << sizeof(Node) << ", array = " << sizeof(a) << '\n';
    check(Empty(a) && a[1].next == Free && a[MaxSize - 1].next == Free, "initialize");
    check(GetElem(a, 0) == 0 && GetElem(a, 1) == End && !ListDelete(a, 1, value), "empty list");
    check(!ListInsert(a, 0, 1) && !ListInsert(a, 2, 1) && a[1].next == Free, "no lost slot");
    check(ListInsert(a, 1, 10) && ListInsert(a, 2, 27) && ListInsert(a, 2, 16), "insert");
    PrintList(a);                     // 10[1] -> 16[3] -> 27[2]
    check(GetElem(a, 2) == 3 && LocateElem(a, 27) == 2, "position versus index");
    check(GetElem(a, -1) == End && GetElem(a, 4) == End && LocateElem(a, 0) == End, "missing");
    check(!ListDelete(a, 0, value) && !ListDelete(a, 4, value) &&
          !ListDelete(a, 5, value) && value == 99, "invalid delete");
    check(ListDelete(a, 2, value) && value == 16 && a[3].next == Free && a[1].next == 2, "recycle");
    check(ListInsert(a, 1, -2) && a[0].next == 3 && LocateElem(a, -2) == 3, "reuse for real data");
    check(ListDelete(a, 1, value) && value == -2 && a[0].next == 1, "delete first");
    check(ListDelete(a, 2, value) && value == 27 && a[1].next == End, "delete tail");
    check(ListDelete(a, 1, value) && value == 10 && Empty(a), "last node");

    // 复现课件的 0 -> 2 -> 1 -> 6 -> 3，数据 1 至 4 分别代表 e1 至 e4。
    a[0].next = 2;
    a[2] = {1, 1};
    a[1] = {2, 6};
    a[6] = {3, 3};
    a[3] = {4, End};
    check(ListInsert(a, 5, 5) && a[3].next == 4 && a[4].next == End, "slide: append e5");
    PrintList(a);
    check(ListDelete(a, 3, value) && value == 3 && a[1].next == 3 && a[6].next == Free, "slide: delete e3");

    InitList(a);
    bool filled = true;
    for (int i = 1; i < MaxSize; ++i)
        filled = filled && ListInsert(a, i, i);
    check(filled && !ListInsert(a, 1, 0) && GetElem(a, 9) == 9, "full array");
    check(ListDelete(a, 4, value) && value == 4 && ListInsert(a, 9, -1) &&
          LocateElem(a, -1) == 4 && GetElem(a, 9) == 4, "reuse after full");
    std::cout << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
