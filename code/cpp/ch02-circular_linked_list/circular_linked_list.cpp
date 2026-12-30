#include <iostream>

// 2.3.4 循环单链表。只保存尾指针 R，头结点 L 随时可由 R->next 取得。
// L -> 10 -> 16 -> 27 (= R) -> L。空表时 R 和 L 指向同一个头结点。
struct LNode
{
    int data;
    LNode *next;
};
using LinkList = LNode *;

void InitList(LinkList &R)
{
    R = new LNode{0, nullptr};
    R->next = R;
}

bool Empty(LinkList R)
{
    return R && R->next == R;
}

// 以下操作的第一个参数都是尾指针。第 0 位返回头结点，越界不能绕回去。
LNode *GetElem(LinkList R, int i)
{
    if (!R || i < 0)
        return nullptr;
    LNode *L = R->next;
    LNode *p = L;
    for (int step = 0; step < i; ++step)
    {
        if (p->next == L)
            return nullptr;
        p = p->next;
    }
    return p;
}

LNode *LocateElem(LinkList R, int data)
{
    if (!R)
        return nullptr;
    LNode *L = R->next;
    for (LNode *p = L->next; p != L; p = p->next)
        if (p->data == data)
            return p;
    return nullptr;
}

// 已知本表中的前驱 p，后插只需 O(1)。空表第一次插入也属于尾插。
bool InsertNextNode(LinkList &R, LNode *p, int data)
{
    if (!R || !p)
        return false;
    LNode *s = new LNode{data, p->next};  // 先接旧后继
    p->next = s;                          // 再从 p 指向 s
    if (p == R)
        R = s;                            // 此时 s->next 正好指回头结点
    return true;
}

bool ListInsert(LinkList &R, int i, int data)
{
    return i >= 1 && InsertNextNode(R, GetElem(R, i - 1), data);
}

// p 必须属于本表。p 是尾结点时，后继是头结点，不能删除。
bool DeleteNextNode(LinkList &R, LNode *p, int &data)
{
    if (!R || !p || p == R)
        return false;
    LNode *q = p->next;
    data = q->data;
    p->next = q->next;
    if (q == R)
        R = p;                            // 删掉唯一元素时，R 退回头结点
    delete q;
    return true;
}

bool ListDelete(LinkList &R, int i, int &data)
{
    return i >= 1 && DeleteNextNode(R, GetElem(R, i - 1), data);
}

void PrintList(LinkList R)
{
    if (!R)
        return;
    LNode *L = R->next;
    for (LNode *p = L->next; p != L; p = p->next)
        std::cout << p->data << " -> ";
    std::cout << "HEAD\n";
}

void DestroyList(LinkList &R)
{
    int value;
    while (R && !Empty(R))
        DeleteNextNode(R, R->next, value);  // 固定删首元，避免反复找尾结点的前驱
    delete R;
    R = nullptr;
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
    LinkList R = nullptr;
    InitList(R);
    LNode *L = R->next;
    int value = -1;
    check(Empty(R) && GetElem(R, 0) == L && !GetElem(R, 1), "empty ring");
    check(!ListDelete(R, 1, value) && !LocateElem(R, 0), "skip dummy head");
    check(!ListInsert(R, 0, 5) && !ListInsert(R, 2, 5), "invalid insert");
    check(InsertNextNode(R, R, 10) && L->next == R && R->next == L, "first append");
    check(InsertNextNode(R, R, 27) && R->data == 27 && R->next == L, "constant time append");
    check(ListInsert(R, 2, 16) && GetElem(R, 2)->data == 16, "middle");
    PrintList(R);
    check(!GetElem(R, -1) && !GetElem(R, 4) && !GetElem(R, 8), "no second lap");
    check(LocateElem(R, 27) == R && !LocateElem(R, 99), "search one lap");
    check(!DeleteNextNode(R, R, value) && !ListDelete(R, 0, value) &&
          !ListDelete(R, 5, value) && value == -1, "protect head and output");
    check(ListInsert(R, 1, 0) && LocateElem(R, 0) == L->next, "real zero");
    check(ListDelete(R, 1, value) && value == 0 && L->next->data == 10, "delete first");
    check(ListDelete(R, 2, value) && value == 16 && L->next->next == R, "delete middle");
    check(ListDelete(R, 2, value) && value == 27 && R == L->next && R->next == L, "delete tail");
    check(ListDelete(R, 1, value) && value == 10 && R == L && Empty(R), "back to empty");
    ListInsert(R, 1, 10);
    ListInsert(R, 2, 10);
    check(LocateElem(R, 10) == L->next, "first match");
    DestroyList(R);
    check(!R && !ListInsert(R, 1, 1), "destroy nonempty ring");
    std::cout << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
