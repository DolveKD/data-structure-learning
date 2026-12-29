#include <iostream>

// 2.3.3 带头结点的双链表。每对相邻结点都有两条方向相反的箭头。
// nullptr <- [头结点] <-> [10] <-> [16] <-> [27] -> nullptr
//             位序 0       1        2        3
struct DNODE
{
    int data;
    DNODE *prior;  // 向左找前驱
    DNODE *next;   // 向右找后继
};
using DLinkList = DNODE *;

void InitList(DLinkList &L)
{
    // L 是头指针，& 让新地址传回 main。空表的头结点左右都没有邻居。
    L = new DNODE{0, nullptr, nullptr};
}

bool Empty(DLinkList L)
{
    return L != nullptr && L->next == nullptr;
}

// 按位查找：从头结点开始，走 i 步。找不到就返回 nullptr。
DNODE *GetElem(DLinkList L, int i)
{
    if (i < 0)
        return nullptr;
    DNODE *p = L;
    for (int step = 0; step < i && p != nullptr; ++step)
        p = p->next;
    return p;
}

// 按值查找：跳过头结点。即使能向左走，也不能直接算出某个值的地址。
DNODE *LocateElem(DLinkList L, int data)
{
    DNODE *p = GetElem(L, 1);
    while (p != nullptr && p->data != data)
        p = p->next;
    return p;                          // 最坏要看完 n 个数据结点
}

// 已知 p，在它后面插入新结点 s。原来 p <-> q，目标 p <-> s <-> q。
// 例：p 存 10，q 存 27，插入 16。在纸上画出下面四条箭头。
bool InsertNextDNode(DNODE *p, int data)
{
    if (p == nullptr)
        return false;
    DNODE *q = p->next;                // 先保存旧后继，防止改完 p 后找不到 q
    DNODE *s = new DNODE;
    s->data = data;
    s->prior = p;                      // ① s 向左指向 p
    s->next = q;                       // ② s 向右指向 q
    if (q != nullptr)                  // 表尾插入时右边没人，跳过第 ③ 步
        q->prior = s;                  // ③ q 的左邻居改为 s
    p->next = s;                       // ④ p 的右邻居改为 s
    return true;
}

bool InsertBeforeDNode(DNODE *p, int data)
{
    if (p == nullptr || p->prior == nullptr)
        return false;                  // 不能插在头结点之前
    return InsertNextDNode(p->prior, data);  // 在左邻居后插，O(1)
}

bool ListInsert(DLinkList L, int i, int data)
{
    if (i < 1)
        return false;
    // 第 1 位的前驱是头结点。按位插入要先找前驱，最坏 O(n)。
    return InsertNextDNode(GetElem(L, i - 1), data);
}

// 删除 p 的后继 q：p <-> q <-> r 变成 p <-> r。
bool DeleteNextDNode(DNODE *p, int &data)
{
    if (p == nullptr || p->next == nullptr)
        return false;                  // p 不存在或 p 已经是表尾
    DNODE *q = p->next;
    DNODE *r = q->next;
    data = q->data;                    // 用引用把被删的值传回去
    p->next = r;                       // 修好向右的箭头
    if (r != nullptr)
        r->prior = p;                  // 修好向左的箭头，否则反向走会访问已释放的 q
    delete q;                          // 若 q 原来是表尾，现在 p->next 已经为空
    return true;
}

bool DeleteDNode(DNODE *p, int &data)
{
    if (p == nullptr || p->prior == nullptr)
        return false;                  // 保护头结点
    return DeleteNextDNode(p->prior, data);  // 有 prior，删除指定尾结点也是 O(1)
}

bool ListDelete(DLinkList L, int i, int &data)
{
    if (i < 1)
        return false;
    return DeleteNextDNode(GetElem(L, i - 1), data);
}

// 从头到尾打印，顺便记下尾结点，反向遍历就不用重新寻找起点。
DNODE *PrintForward(DLinkList L)
{
    DNODE *p = L;
    while (p != nullptr && p->next != nullptr)
    {
        p = p->next;                   // 先走一步，跳过头结点
        std::cout << p->data << ' ';
    }
    std::cout << '\n';
    return p;                          // 空表时返回头结点
}

void PrintBackward(DNODE *p)
{
    while (p != nullptr && p->prior != nullptr)
    {
        std::cout << p->data << ' ';
        p = p->prior;                  // 到头结点就停，不能打印它的占位值
    }
    std::cout << '\n';
}

void DestroyList(DLinkList &L)
{
    int removed;
    while (DeleteNextDNode(L, removed))  // 每次删第一个数据结点，总共 O(n)
    {
        // 删除动作已经在循环条件里完成。
    }
    delete L;                            // 最后释放头结点
    L = nullptr;
}

int main()
{
    // check 只负责记录测试结果。[&] 让它能修改外面的两个计数器。
    int passed = 0, failed = 0;
    auto check = [&](bool ok, const char *name) {
        if (ok)
            ++passed;
        else
            ++failed;
        std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
    };
    DLinkList L;
    InitList(L);
    int value = 0;
    check(Empty(L) && !L->prior && GetElem(L, 0) == L, "empty list");
    check(!DeleteNextDNode(L, value) && !DeleteDNode(L, value), "protect head");
    check(!InsertBeforeDNode(L, 1) && !ListInsert(L, 0, 1) && !ListInsert(L, 2, 1), "invalid insert");
    check(ListInsert(L, 1, 10) && ListInsert(L, 2, 27), "front and tail");
    DNODE *a = GetElem(L, 1);
    DNODE *c = GetElem(L, 2);
    check(ListInsert(L, 2, 16), "insert in middle");
    DNODE *b = LocateElem(L, 16);
    check(b && a->next == b && b->prior == a && b->next == c && c->prior == b, "four links");
    DNODE *tail = PrintForward(L);      // 10 16 27
    PrintBackward(tail);               // 27 16 10
    check(tail == c && !c->next && a->prior == L, "ends");
    check(!GetElem(L, -1) && !GetElem(L, 4) && !LocateElem(L, 0), "missing elements");
    check(!DeleteNextDNode(c, value) && !ListDelete(L, 0, value) && !ListDelete(L, 5, value), "invalid delete");
    check(ListDelete(L, 2, value) && value == 16 && a->next == c && c->prior == a, "join neighbors");
    check(InsertBeforeDNode(a, 5) && a->prior == L->next && L->next->data == 5, "before first");
    check(ListDelete(L, 1, value) && value == 5 && a->prior == L, "delete first");
    check(DeleteDNode(c, value) && value == 27 && !a->next, "delete tail");
    check(DeleteDNode(a, value) && value == 10 && Empty(L), "delete last");
    ListInsert(L, 1, 10);
    ListInsert(L, 2, 16);
    DestroyList(L);
    check(L == nullptr, "destroy nonempty list");
    std::cout << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
