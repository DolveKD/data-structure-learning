#include <iostream>
#include <limits>

// 2.2.1 动态顺序表。先看 main 中的例子，再回来跟踪每一步。
// 位序       1   2   3       用户从 1 开始数
// 下标       0   1   2       数组从 0 开始数
// content  [10][16][27][ ][ ]...  后面的空位不算元素
class sqList
{
    int length = 0;                        // 已经存了几个数
    int maxsize = 10;                      // 最多能放几个数
    int *content = new int[maxsize];       // 指向连续空间的起点

public:
    sqList() = default;                    // 创建对象时按上面的顺序初始化
    ~sqList() { delete[] content; }        // 离开作用域时自动释放整个数组

    // 默认复制只会复制地址，两张表会重复释放同一块空间。这里禁止复制。
    sqList(const sqList &) = delete;
    sqList &operator=(const sqList &) = delete;

    int Length() const { return length; }  // const 表示只读，不改变表
    bool Empty() const { return length == 0; }

    bool IncreaseList(int addLength);
    bool InsertList(int position, int data);
    bool DeleteList(int position, int &data);
    bool GetElem(int position, int &data) const;
    int LocateElem(int data) const;
    void Print() const;
};

// 扩容 O(n)。只增加空位，元素个数和顺序保持不变。
bool sqList::IncreaseList(int addLength)
{
    // 先检查相加是否会超出 int 能表示的范围。
    if (addLength <= 0 || addLength > std::numeric_limits<int>::max() - maxsize)
        return false;

    int *larger = new int[maxsize + addLength];
    for (int i = 0; i < length; ++i)       // 只复制已有元素
        larger[i] = content[i];
    delete[] content;                      // 复制完才能释放旧数组
    content = larger;
    maxsize += addLength;
    return true;
}

// 2.2.2.1 插入。允许插到最后一个元素之后，满表要先手动扩容。
bool sqList::InsertList(int position, int data)
{
    if (length == maxsize || position < 1 || position > length + 1)
        return false;

    // [10,27,30,_] 第 2 位插入 16：先搬 30，再搬 27。
    // 如果先搬 27，就会把还没搬走的 30 覆盖掉！
    for (int j = length; j >= position; --j)
        content[j] = content[j - 1];
    content[position - 1] = data;
    ++length;                              // 尾插搬 0 次，头插搬 n 次
    return true;
}

// & 表示引用。把删掉的值写回调用者的变量，返回值表示操作是否成功。
bool sqList::DeleteList(int position, int &data)
{
    if (position < 1 || position > length)
        return false;

    data = content[position - 1];          // 左移会覆盖这个位置，先保存
    for (int j = position - 1; j < length - 1; ++j)
        content[j] = content[j + 1];       // 从左往右填空，最多搬 n-1 次
    --length;                              // 旧末位已在有效范围外，无须清零
    return true;
}

// 2.2.2.2 按位查找 O(1)。用 bool 表示成败，这样 -1 也能作为普通数据。
bool sqList::GetElem(int position, int &data) const
{
    if (position < 1 || position > length)
        return false;
    data = content[position - 1];
    return true;
}

// 按值查找最坏 O(n)。有重复值时返回第一个匹配的位序，0 表示没找到。
int sqList::LocateElem(int data) const
{
    for (int i = 0; i < length; ++i)
        if (content[i] == data)
            return i + 1;
    return 0;
}

void sqList::Print() const
{
    for (int i = 0; i < length; ++i)
        std::cout << content[i] << ' ';
    std::cout << '\n';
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
    sqList L;
    int value = 0;
    check(L.Empty() && !L.DeleteList(1, value), "empty list");
    check(!L.InsertList(0, 1) && !L.InsertList(2, 1), "invalid insert");
    check(L.InsertList(1, 27), "first element");
    check(L.InsertList(1, 10), "insert at front");
    check(L.InsertList(2, 16), "insert in middle");
    L.Print();  // 10 16 27
    check(L.GetElem(2, value) && value == 16, "read position 2");
    check(!L.GetElem(0, value) && !L.GetElem(4, value), "invalid read");
    check(L.InsertList(4, 16) && L.LocateElem(16) == 2, "first match");
    check(L.LocateElem(99) == 0, "missing value");
    check(!L.DeleteList(0, value) && !L.DeleteList(5, value), "invalid delete");
    check(L.DeleteList(4, value) && value == 16, "delete tail");
    check(L.DeleteList(2, value) && value == 16 && L.LocateElem(27) == 2, "shift left");
    L.Print();  // 10 27
    check(L.DeleteList(1, value) && value == 10, "delete front");
    check(L.DeleteList(1, value) && value == 27 && L.Empty(), "delete last");
    for (int i = 1; i <= 10; ++i)
        L.InsertList(i, i);
    check(L.Length() == 10 && !L.InsertList(11, 11), "full list");
    check(!L.IncreaseList(-1) && !L.IncreaseList(0), "invalid growth");
    check(L.IncreaseList(5) && L.Length() == 10, "grow capacity only");
    check(L.GetElem(10, value) && value == 10, "keep old data");
    check(L.InsertList(11, -1) && L.GetElem(11, value) && value == -1, "append -1");
    std::cout << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
