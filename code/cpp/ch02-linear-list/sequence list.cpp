#include <iostream>
#include <string>

// dynamic allocation sequence list
#define initial_size 10

class sqList
{
private:
    int length;
    int maxsize;
    int *content;

public:
    sqList();
    ~sqList();
    void IncreaseList(int addLength);
    void InsertList(int position, int data);
    void DeleteList(int position);
    int GetElem(int position); // search by position
    int LocateElem(int data);  // search by data
    void checkError(int flag);
};

int main()
{
    sqList L;
    int len = 0; // 测试里自己记录当前表长
    int passed = 0, failed = 0;

    auto check = [&](bool ok, const char *name)
    {
        if (ok)
        {
            ++passed;
            std::cout << "[PASS] " << name << std::endl;
        }
        else
        {
            ++failed;
            std::cout << "[FAIL] " << name << std::endl;
        }
    };

    std::cout << "===== 1. 空表 =====" << std::endl;
    check(L.LocateElem(10) == -1, "空表按值查找返回 -1");

    std::cout << "\n===== 2. 插入 =====" << std::endl;
    L.InsertList(1, 10);
    ++len;
    check(L.GetElem(1) == 10, "空表第 1 个位置插入 10");
    L.InsertList(2, 20);
    ++len;
    L.InsertList(3, 30);
    ++len;
    check(L.GetElem(1) == 10 && L.GetElem(2) == 20 && L.GetElem(3) == 30,
          "尾插 20、30");
    L.InsertList(2, 15);
    ++len;
    check(L.GetElem(1) == 10 && L.GetElem(2) == 15 &&
              L.GetElem(3) == 20 && L.GetElem(4) == 30,
          "第 2 个位置插入 15");
    L.InsertList(1, 5);
    ++len;
    check(L.GetElem(1) == 5 && L.GetElem(2) == 10 && L.GetElem(5) == 30,
          "表头插入 5");

    std::cout << "\n===== 3. 按值查找 =====" << std::endl;
    check(L.LocateElem(20) == 4, "LocateElem(20) == 4");
    check(L.LocateElem(99) == -1, "LocateElem(99) == -1（未找到）");

    std::cout << "\n===== 4. 删除 =====" << std::endl;
    L.DeleteList(3);
    --len; // 删掉 15
    check(L.GetElem(1) == 5 && L.GetElem(2) == 10 &&
              L.GetElem(3) == 20 && L.GetElem(4) == 30,
          "删除中间第 3 个元素");
    L.DeleteList(1);
    --len; // 删掉 5
    check(L.GetElem(1) == 10 && L.GetElem(2) == 20 && L.GetElem(3) == 30,
          "删除表头");
    L.DeleteList(len);
    --len; // 删掉表尾 30
    check(L.GetElem(1) == 10 && L.GetElem(2) == 20, "删除表尾");

    std::cout << "\n===== 5. 扩容 =====" << std::endl;
    L.IncreaseList(5); // 容量 10 -> 15
    for (int v = 30; v <= 150; v += 10)
    {
        L.InsertList(++len, v); // 追加，最终 length = 15
    }
    check(len == 15 && L.GetElem(15) == 150, "扩容后能存到第 15 个元素");

    std::cout << "\n===== 6. 表满 =====" << std::endl;
    L.InsertList(16, 999); // 应打印 sqlist is full
    check(L.GetElem(15) == 150, "表满时插入被拒绝，原数据不变");

    std::cout << "\n===== 7. 删除后再插入 =====" << std::endl;
    L.DeleteList(15);
    --len; // 删掉 150
    L.InsertList(15, 999);
    ++len; // 再把 999 补回第 15 个位置
    check(L.GetElem(15) == 999, "删除表尾后重新插入");

    std::cout << "\n===== 8. 非法位置 =====" << std::endl;
    L.InsertList(0, 1);       // 应打印 insert position is illegal
    L.InsertList(len + 2, 1); // 应打印 insert position is illegal
    L.DeleteList(0);          // 应打印 delet position is illegal
    L.DeleteList(len + 1);    // 应打印 delet position is illegal
    L.IncreaseList(-1);       // 应打印 addlength is not allowed...
    check(L.GetElem(0) == -1, "GetElem(0) 返回 -1");
    check(L.GetElem(len + 1) == -1, "GetElem(len+1) 返回 -1");

    std::cout << "\n===== 9. 查找 =====" << std::endl;
    check(L.GetElem(1) == 10, "GetElem(1) == 10");
    check(L.GetElem(15) == 999, "GetElem(15) == 999");
    check(L.LocateElem(140) == 14, "LocateElem(140) == 14");
    check(L.LocateElem(150) == -1, "LocateElem(150) == -1（已被删）");

    std::cout << "\n===== 结果 =====" << std::endl;
    std::cout << "通过 " << passed << " 项，失败 " << failed << " 项" << std::endl;
    return failed == 0 ? 0 : 1;
}

sqList::sqList()
    : length(0), maxsize(initial_size), content(new int[initial_size])
{
}

sqList::~sqList()
{
    delete[] content;
}

void sqList::IncreaseList(int addLength)
{
    if (addLength < 0)
    {
        checkError(5);
        return;
    }
    int *temp = content;
    content = new int[maxsize + addLength];
    for (int i = 0; i < length; i++)
        content[i] = temp[i];
    maxsize += addLength;
    delete[] temp;
}

void sqList::InsertList(int position, int data)
{
    // check opration legality
    if (position < 1 || position > length + 1)
    {
        checkError(1);
        return;
    }
    if (length >= maxsize)
    {
        checkError(2);
        return;
    }

    // loop content from length to position , each repalce last element
    for (int j = length; j >= position; j--)
        content[j] = content[j - 1];
    // then insert data into content[position - 1]
    content[position - 1] = data;
    length++;
}

void sqList::DeleteList(int position)
{
    // check opration legality
    if (position < 1 || position > length)
    {
        checkError(3);
        return;
    }

    // loop content from position - 1 to length - 1,each replace next element
    for (int j = position - 1; j < length - 1; j++)
        content[j] = content[j + 1];
    length--;
}

int sqList::GetElem(int position)
{
    if (position < 1 || position > length)
    {
        checkError(4);
        return -1;
    }
    return content[position - 1];
}

int sqList::LocateElem(int data)
{
    // loop content from 0 to length, if one is matched then return its postion
    for (int i = 0; i < length; i++)
        if (content[i] == data)
            return i + 1;
    checkError(0);
    return -1;
}

void sqList::checkError(int flag)
{
    switch (flag)
    {
    case 0:
        std::cout << "do not found the data" << std::endl;
        break;
    case 1:
        std::cout << "insert position is illegal" << std::endl;
        break;
    case 2:
        std::cout << "sqlist is full" << std::endl;
        break;
    case 3:
        std::cout << "delet position is illegal" << std::endl;
        break;
    case 4:
        std::cout << "search position is illegal" << std::endl;
        break;
    case 5:
        std::cout << "addlength is not allowed to be less than zero" << std::endl;
    default:
        break;
    }
}
