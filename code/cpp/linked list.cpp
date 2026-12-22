#include <iostream>

struct Node
{
    int Data;
    Node *Next;
};

bool InitList();
bool Incertlist();
bool Deletelist();
Node *IncertAtHead();
Node *IncertAtHail();

bool InitList(Node *headpointer)
{
    headpointer = new Node;
    if (headpointer == nullptr)
        return false;
    headpointer->Next = nullptr;
    return true;
}

bool Incertlist(Node *List, int length, int data)
{
    // check the legality whether length is effective or effectless
    if (length < 1)
        return false;
    Node *position = List;
    int point = length;

    // limit while condition is temporaray pointer position not equal null and temporaray point is less than the last length
    while (position != nullptr && point < length - 1)
    {
        position = position->Next;
        point++;
    }
    // limit when loop
    if (position == nullptr)
        return false;
    Node *newnode = new Node;
    newnode->Data = data;
    newnode->Next = position->Next;
    position->Next = newnode;
}

bool Deletelist(Node *List, int length, int data)
{
    if (length < 1)
        return false;
    Node *position = List;
    int point = length;

    while (position != nullptr && point < length - 1)
    {
        position = position->Next;
        point++;
    }
    if (position == nullptr)
        return false;
    Node *deletenode = new Node;
    deletenode = position->Next;
    data = deletenode->Data;
    position->Next = deletenode->Next;
    delete (deletenode);
}

// 2.3.2.3 单链表的建立
Node *IncertAtHead(Node *headpointer)
{
    // Initializing head node
    Node *headnode;
    bool flag = InitList(headnode);
    if (flag == false)
        return;
    // Set data and loop
    int data;
    std::cin >> data;
    while (data != 9999)
    {
        Node *newnodeHead = new Node;
        newnodeHead->Data = data;
        newnodeHead->Next = headnode->Next;
        headnode->Next = newnodeHead;
        std::cin >> data;
    }
    return headnode;
}

Node *IncertAtHail(Node *headpointer)
{
    Node *headnode;
    bool flag = InitList(headnode);
    if (flag == false)
        return;
    // set hail element
    Node *hailpointer = headnode;
    // set data and loop
    int data;
    std::cin >> data;
    while (data != 9999)
    {
        Node *newnodeHail = new Node;
        newnodeHail->Data = data;
        hailpointer->Next = newnodeHail;
        hailpointer = newnodeHail;
        std::cin >> data;
    }
    // set the final element next pointer to null
    hailpointer->Next = nullptr;
    return headnode;
}
