#include <iostream>
#include <sstream>

// 2.3.1 带头结点的单链表。画图时把 Next 画成一条向右的箭头。
// 位序     0        1      2      3
// L -> [头结点] -> [10] -> [16] -> [27] -> nullptr
struct Node
{
    int Data;
    Node *Next;  // 保存下一个结点的地址。尾结点没有后继，存 nullptr。
};
using Linklist = Node *;  // 同一种指针类型，写 Linklist 时强调它代表整张表

void InitList(Linklist &L)
{
    // & 让调用者的头指针也指向这个新结点。只在建新表时调用一次。
    L = new Node{0, nullptr};  // 头结点的 0 只是占位，不参与查找和计数
}

bool Empty(Linklist L)
{
    return L != nullptr && L->Next == nullptr;  // 空表仍然有头结点
}

// 2.3.2.2 先写查找，后面的插入和删除都要用它来找前驱。
// p 从头结点出发，走 i 步就来到第 i 个结点。最坏 O(n)。
Node *GetElem(Linklist L, int i)
{
    if (i < 0)
        return nullptr;
    Node *p = L;
    for (int step = 0; step < i && p != nullptr; ++step)
        p = p->Next;
    return p;  // i == 0 返回头结点，走出表尾返回 nullptr
}

Node *LocateElem(Linklist L, int data)
{
    Node *p = GetElem(L, 1);  // 跳过头结点，从第一个数据结点开始
    while (p != nullptr && p->Data != data)
        p = p->Next;
    return p;                 // 找到时返回结点地址，没找到返回 nullptr
}

int Length(Linklist L)
{
    int count = 0;
    for (Node *p = GetElem(L, 1); p != nullptr; p = p->Next)
        ++count;
    return count;             // 没有单独存表长，要走完整张表，O(n)
}

// 2.3.2.1 已知 p，在它后面插入 s 只需 O(1)。
// 原来 p -> q，先让 s -> q，再让 p -> s，结果 p -> s -> q。
bool InsertNextNode(Node *p, int data)
{
    if (p == nullptr)
        return false;
    Node *s = new Node{data, p->Next};  // 先接好后半段，q 也可以是 nullptr
    p->Next = s;                       // 如果先改这里，就丢了原来的后继
    return true;
}

bool ListInsert(Linklist L, int i, int data)
{
    if (i < 1)
        return false;
    // 在第 i 位插入 = 在第 i-1 个结点后插。i=1 时前驱恰好是头结点。
    Node *p = GetElem(L, i - 1);
    return InsertNextNode(p, data);    // i > 表长+1 时找不到前驱
}

// 指定数据结点前插的技巧：先复制旧值到后面，再改写 p。
// 例如 p 原来存 27，操作后 p 存 16，新结点存 27。p 的地址没变！
bool InsertPriorNode(Linklist L, Node *p, int data)
{
    if (p == nullptr || p == L)        // p 必须是本表的数据结点
        return false;
    InsertNextNode(p, p->Data);
    p->Data = data;
    return true;
}

bool DeleteNextNode(Node *p, int &data)
{
    // || 从左向右判断。p 为空时会直接返回，避免访问空指针的 Next。
    if (p == nullptr || p->Next == nullptr)
        return false;
    Node *q = p->Next;                 // p -> q -> r，要删除 q
    data = q->Data;                    // 用引用把值带回给调用者
    p->Next = q->Next;                 // p -> r，先绕过 q
    delete q;                          // 再释放 q，此后不能再读 q->Next
    return true;
}

bool ListDelete(Linklist L, int i, int &data)
{
    if (i < 1)
        return false;
    return DeleteNextNode(GetElem(L, i - 1), data);
}

// 只知道 p 时，笔记里的 O(1) 方法用后继的值覆盖 p，实际释放后继。
// 尾结点没有后继，不能用这个技巧。调用者传入本表的数据结点。
bool DeleteNode(Linklist L, Node *p)
{
    if (p == nullptr || p == L || p->Next == nullptr)
        return false;
    Node *q = p->Next;
    p->Data = q->Data;
    p->Next = q->Next;
    delete q;
    return true;
}

// 要真正释放指定的 p（包括尾结点），从头寻找它的前驱，最坏 O(n)。
bool DeleteNodeSafe(Linklist L, Node *p)
{
    if (p == nullptr || p == L)
        return false;
    Node *prev = L;
    while (prev != nullptr && prev->Next != p)
        prev = prev->Next;
    int removed;
    return DeleteNextNode(prev, removed);
}

// 2.3.2.3 两种建表都从空表开始。默认从键盘读，也可像 main 那样传入样例。
// 输入 10 16 27 9999。9999 是结束标记，读到文件末尾也停止。
Linklist List_TailInsert(std::istream &input = std::cin)
{
    Linklist L;
    InitList(L);
    Node *r = L;                       // 空表的尾指针先指向头结点
    int x;
    while (input >> x && x != 9999)
    {
        InsertNextNode(r, x);
        r = r->Next;                   // 跟上新表尾，省去每次从头走一遍
    }
    return L;                          // 10 -> 16 -> 27，总时间 O(n)
}

Linklist List_HeadInsert(std::istream &input = std::cin)
{
    Linklist L;
    InitList(L);
    int x;
    while (input >> x && x != 9999)
        InsertNextNode(L, x);          // 每个新数都排到最前面
    return L;                          // 27 -> 16 -> 10，总时间 O(n)
}

void Reverse(Linklist L)
{
    if (L == nullptr)
        return;
    Node *p = L->Next;                 // p 指向还没处理的第一项
    L->Next = nullptr;                 // 头结点后面暂时清空，准备重新头插
    while (p != nullptr)
    {
        Node *next = p->Next;          // 先记下下一项，否则改箭头后会找不到它
        p->Next = L->Next;
        L->Next = p;                   // 把原结点接到最前，不申请新空间
        p = next;
    }
}

void Print(Linklist L)
{
    for (Node *p = GetElem(L, 1); p != nullptr; p = p->Next)
        std::cout << p->Data << " -> ";
    std::cout << "NULL\n";
}

void DestroyList(Linklist &L)
{
    while (L != nullptr)               // 连头结点一起释放
    {
        Node *next = L->Next;
        delete L;
        L = next;                      // 最后调用者的 L 也会变为 nullptr
    }
}

int main(int argc, char **)
{
    // 带参数运行时自由练习，输入任意个整数，以 9999 结束。
    if (argc > 1)
    {
        Linklist inputList = List_TailInsert();
        Print(inputList);
        Reverse(inputList);
        Print(inputList);
        DestroyList(inputList);
        return 0;
    }

    // check 只负责记录测试结果。[&] 让它能修改外面的两个计数器。
    int passed = 0, failed = 0;
    auto check = [&](bool ok, const char *name) {
        if (ok)
            ++passed;
        else
            ++failed;
        std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
    };
    // istringstream 像键盘一样逐个提供整数，每次运行都能复现笔记的例子。
    std::istringstream a("10 16 27 9999"), b("10 16 27 9999"), c("9999");
    Linklist L = List_TailInsert(a);
    Linklist H = List_HeadInsert(b);
    Linklist E = List_HeadInsert(c);
    Print(L);
    Print(H);
    check(Length(L) == 3 && GetElem(L, 1)->Data == 10 && GetElem(L, 3)->Data == 27, "tail insert");
    check(Length(H) == 3 && GetElem(H, 1)->Data == 27 && GetElem(H, 3)->Data == 10, "head insert");
    Reverse(L);
    Print(L);
    check(GetElem(L, 1)->Data == 27 && GetElem(L, 3)->Data == 10, "reverse");
    check(GetElem(L, 0) == L && !GetElem(L, -1) && !GetElem(L, 4), "position limits");
    check(LocateElem(L, 16) == GetElem(L, 2) && !LocateElem(L, 0), "search");
    int value = 0;
    Reverse(E);
    check(Empty(E) && !ListDelete(E, 1, value), "empty list");
    check(!ListInsert(E, 0, 1) && !ListInsert(E, 2, 1), "invalid insert");
    check(ListInsert(E, 1, 10) && ListInsert(E, 2, 27), "front and tail");
    check(ListInsert(E, 2, 16) && GetElem(E, 2)->Data == 16, "middle");
    check(!ListDelete(E, 0, value) && !ListDelete(E, 4, value) && !ListDelete(E, 5, value), "invalid delete");
    check(ListDelete(E, 2, value) && value == 16 && GetElem(E, 2)->Data == 27, "delete middle");
    Node *p = GetElem(E, 2);
    check(!DeleteNode(E, p), "no successor at tail");
    check(InsertPriorNode(E, p, 16) && p->Data == 16 && p->Next->Data == 27, "insert before");
    check(DeleteNode(E, p) && p->Data == 27, "copy successor");
    check(DeleteNodeSafe(E, p) && Length(E) == 1, "remove actual tail");
    check(ListDelete(E, 1, value) && value == 10 && Empty(E), "remove last");
    DestroyList(E);
    DestroyList(H);
    DestroyList(L);
    check(!L && !H && !E, "destroy");
    std::cout << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
