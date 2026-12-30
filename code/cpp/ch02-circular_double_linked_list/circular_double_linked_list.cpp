#include <iostream>

// 2.3.4 循环双链表。最左和最右的 L 表示同一个头结点。
// L <-> 10 <-> 16 <-> 27 <-> L
struct DNode
{
    int data;
    DNode *prior;
    DNode *next;
};
using DLinkList = DNode *;

void InitDLinkList(DLinkList &L)
{
    L = new DNode{0, nullptr, nullptr};
    L->prior = L;
    L->next = L;
}

bool Empty(DLinkList L)
{
    return L && L->next == L;
}

bool isTail(DLinkList L, DNode *p)
{
    return L && p && p->next == L;  // 空表时，头结点也满足此条件
}

DNode *GetElem(DLinkList L, int i)
{
    if (!L || i < 0)
        return nullptr;
    DNode *p = L;
    for (int step = 0; step < i; ++step)
    {
        if (isTail(L, p))
            return nullptr;
        p = p->next;
    }
    return p;
}

DNode *LocateElem(DLinkList L, int data)
{
    if (!L)
        return nullptr;
    for (DNode *p = L->next; p != L; p = p->next)
        if (p->data == data)
            return p;
    return nullptr;
}

// p 为环内结点。尾插时原后继就是 L，第二步顺便更新尾指针 L->prior。
bool InsertNextDNode(DNode *p, int data)
{
    if (!p)
        return false;
    DNode *s = new DNode{data, nullptr, nullptr};
    s->next = p->next;              // ① 新结点指向原后继
    p->next->prior = s;             // ② 原后继向左指向新结点
    s->prior = p;                   // ③ 新结点向左指向 p
    p->next = s;                    // ④ 最后改 p 的右指针
    return true;
}

bool ListInsert(DLinkList L, int i, int data)
{
    return i >= 1 && InsertNextDNode(GetElem(L, i - 1), data);
}

// p 必须属于 L。若只检查 p->next 非空，就会把头结点当成数据删掉。
bool DeleteNextDNode(DLinkList L, DNode *p, int &data)
{
    if (!L || !p || isTail(L, p))
        return false;
    DNode *q = p->next;
    data = q->data;
    p->next = q->next;
    q->next->prior = p;             // 若 q 是尾结点，这一步令 L->prior = p
    delete q;
    return true;
}

bool DeleteDNode(DLinkList L, DNode *q, int &data)
{
    return q && q != L && DeleteNextDNode(L, q->prior, data);
}

bool ListDelete(DLinkList L, int i, int &data)
{
    return i >= 1 && DeleteNextDNode(L, GetElem(L, i - 1), data);
}

void PrintBothWays(DLinkList L)
{
    if (!L)
        return;
    for (DNode *p = L->next; p != L; p = p->next)
        std::cout << p->data << " -> ";
    std::cout << "HEAD\n";
    for (DNode *p = L->prior; p != L; p = p->prior)
        std::cout << p->data << " -> ";
    std::cout << "HEAD\n";
}

void DestroyList(DLinkList &L)
{
    int value;
    while (DeleteNextDNode(L, L, value))
    {
        // 反复删除首元，最后只剩头结点。
    }
    delete L;
    L = nullptr;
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
    DLinkList L = nullptr;
    InitDLinkList(L);
    int value = -1;
    check(Empty(L) && L->prior == L && isTail(L, L), "two self links");
    check(!ListDelete(L, 1, value) && !DeleteDNode(L, L, value), "protect empty head");
    check(!ListInsert(L, 0, 1) && !ListInsert(L, 2, 1), "invalid insert");
    check(ListInsert(L, 1, 10) && L->next == L->prior, "first node");
    DNode *a = L->next;
    check(InsertNextDNode(L->prior, 27) && L->prior->data == 27, "append via prior");
    DNode *c = L->prior;
    check(ListInsert(L, 2, 16) && isTail(L, c), "middle insert");
    DNode *b = LocateElem(L, 16);
    check(b && a->next == b && b->prior == a && b->next == c && c->prior == b, "four links");
    PrintBothWays(L);
    check(GetElem(L, 0) == L && !GetElem(L, -1) && !GetElem(L, 4) && !LocateElem(L, 0), "one lap");
    check(!DeleteNextDNode(L, c, value) && !ListDelete(L, 0, value) &&
          !ListDelete(L, 5, value) && value == -1, "no wraparound delete");
    check(ListDelete(L, 2, value) && value == 16 && a->next == c && c->prior == a, "join neighbors");
    check(ListInsert(L, 1, 0) && a->prior == L->next && L->next->prior == L, "new first");
    check(ListDelete(L, 1, value) && value == 0 && a->prior == L && L->next == a, "delete first");
    check(DeleteDNode(L, c, value) && value == 27 && L->prior == a && a->next == L, "delete tail");
    check(DeleteDNode(L, a, value) && value == 10 && Empty(L) && L->prior == L, "last node");
    ListInsert(L, 1, 42);
    DestroyList(L);
    check(!L, "destroy nonempty ring");
    std::cout << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
