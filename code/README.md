# 代码实现

各章节数据结构的手写实现，与 [`notes/`](../notes/) 的分节编号对应。

## 从哪里开始读

三个文件都可以独立运行。先看文件末尾的 `main`，再回到上面找它调用的函数。`check` 只检查结果，可以先跳过计数部分。

| 对应笔记 | 源码 | 跟着 10、16、27 做一次练习 |
| --- | --- | --- |
| 2.2.1–2.2.2.2 | [顺序表](<cpp/ch02-linear-list/sequence list.cpp>) | 在 10 和 27 中插入 16。为什么从右向左搬？删除时又为什么反过来？ |
| 2.3.1–2.3.2.3 | [单链表](<cpp/ch02-linked list/linked list.cpp>) | 画出头插、尾插的结果。跟踪 `Reverse` 中的 `next`，看剩下的结点是怎么保住的。 |
| 2.3.3 | [双链表](cpp/ch02-double_linked_list/double_linked_list.cpp) | 插入 16 时画四条箭头，删除后检查 27 的 `prior` 是否重新指向 10。 |

数据从第 1 位开始数。顺序表第 1 位对应数组下标 0，链表第 0 位留给头结点。链表的 `GetElem` 返回结点地址，顺序表的 `GetElem(i, value)` 用引用传回值。先检查操作是否成功，再读结果。

## 编译与运行

在项目根目录用 PowerShell 执行。每个文件都有自己的 `main`，请分别编译。

```powershell
g++ -std=c++17 -Wall -Wextra -O2 "code/cpp/ch02-linear-list/sequence list.cpp" -o seq.exe
.\seq.exe

g++ -std=c++17 -Wall -Wextra -O2 "code/cpp/ch02-linked list/linked list.cpp" -o single.exe
.\single.exe

g++ -std=c++17 -Wall -Wextra -O2 "code/cpp/ch02-double_linked_list/double_linked_list.cpp" -o double.exe
.\double.exe
```

预期分别通过 19、17、15 项检查，末行均有 `0 failed`。

想自己试试单链表？运行 `.\single.exe input`，输入一串整数，以 `9999` 结束。程序先打印尾插建表的结果，再打印原地逆置的结果。例如输入 `10 16 27 9999`，会看到以下两行。

```text
10 -> 16 -> 27 -> NULL
27 -> 16 -> 10 -> NULL
```

## 约定

| 项目 | 约定 |
| --- | --- |
| 语言标准 | C++17（`-std=c++17`） |
| 一个文件 | 只放一个数据结构，自带 `main` 测试（或先用 `-c` 编译） |
| 内存 | `new` / `delete` 配对；`new[]` 必须配 `delete[]` |
| 越界 | 插入、删除、查找前检查位序是否合法 |
| 提交前 | `-Wall -Wextra` 下零警告，正常路径和边界都测过 |

## 新增一章

```bash
mkdir code/cpp/ch03-stack-queue

# 新建 .cpp，写完自测
g++ -std=c++17 -Wall -Wextra -O2 -o test code/cpp/ch03-stack-queue/stack.cpp

# 更新根 README 的「代码索引」后提交
git add .
git commit -m "code: 新增顺序栈实现"
```
