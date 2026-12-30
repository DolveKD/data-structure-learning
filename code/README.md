# 代码实现

各章节数据结构的手写实现，与 [`notes/`](../notes/) 的分节编号对应。

## 从哪里开始读

七个文件都可以独立运行。先看文件末尾的 `main`，再回到上面找它调用的函数。`check` 只检查结果，可以先跳过计数部分。

| 对应笔记 | 源码 | 练习 |
| --- | --- | --- |
| 2.2.1–2.2.2.2 | [顺序表](<cpp/ch02-linear-list/sequence list.cpp>) | 在 10 和 27 中插入 16。为什么从右向左搬？删除时又为什么反过来？ |
| 2.3.1–2.3.2.3 | [单链表](<cpp/ch02-linked list/linked list.cpp>) | 画出头插、尾插的结果。跟踪 `Reverse` 中的 `next`，看剩下的结点是怎么保住的。 |
| 2.3.3 | [双链表](cpp/ch02-double_linked_list/double_linked_list.cpp) | 插入 16 时画四条箭头，删除后检查 27 的 `prior` 是否重新指向 10。 |
| [2.3.4](../notes/2.3.4-循环链表.md) | [循环单链表](cpp/ch02-circular_linked_list/circular_linked_list.cpp) | 从尾指针走几步能到头结点？删掉唯一元素后，尾指针指向谁？ |
| [2.3.4](../notes/2.3.4-循环链表.md) | [循环双链表](cpp/ch02-circular_double_linked_list/circular_double_linked_list.cpp) | 在尾部插入 27，跟踪头结点的 `prior`。正反各走一圈。 |
| [2.3.5](../notes/2.3.5-静态链表.md) | [静态链表](cpp/ch02-static_linked_list/static_linked_list.cpp) | 在 10、27 之间插入 16，观察位序 2 为什么落在 3 号槽。 |
| [2.3.6](../notes/2.3.6-顺序表和链表的比较.md) | [顺序表和链表的比较](cpp/ch02-list_comparison/list_comparison.cpp) | 逐位插入与删除，分别数顺序表搬移次数和链表找前驱的步数。 |

数据从第 1 位开始数。顺序表第 1 位对应下标 0，`GetElem(i, value)` 通过引用传值。带头结点的链表把第 0 位留给头结点。指针实现的 `GetElem` 返回结点地址，静态链表返回物理下标，失败返回 -1。

循环单链表的入口 `R` 指向尾结点，`R->next` 是头结点。循环双链表的入口 `L` 指向头结点，`L->prior` 是尾结点。传入结点指针时要确保它仍在该表中。两种环的遍历都在回到头结点时停止。

## 编译与运行

在项目根目录用 PowerShell 执行。每个文件都有自己的 `main`，请分别编译。

```powershell
g++ -std=c++17 -Wall -Wextra -O2 "code/cpp/ch02-linear-list/sequence list.cpp" -o seq.exe
.\seq.exe

g++ -std=c++17 -Wall -Wextra -O2 "code/cpp/ch02-linked list/linked list.cpp" -o single.exe
.\single.exe

g++ -std=c++17 -Wall -Wextra -O2 "code/cpp/ch02-double_linked_list/double_linked_list.cpp" -o double.exe
.\double.exe

g++ -std=c++17 -Wall -Wextra -O2 "code/cpp/ch02-circular_linked_list/circular_linked_list.cpp" -o ring.exe
.\ring.exe

g++ -std=c++17 -Wall -Wextra -O2 "code/cpp/ch02-circular_double_linked_list/circular_double_linked_list.cpp" -o dring.exe
.\dring.exe

g++ -std=c++17 -Wall -Wextra -O2 "code/cpp/ch02-static_linked_list/static_linked_list.cpp" -o static_list.exe
.\static_list.exe

g++ -std=c++17 -Wall -Wextra -O2 "code/cpp/ch02-list_comparison/list_comparison.cpp" -o compare.exe
.\compare.exe
```

| 程序 | seq | single | double | ring | dring | static_list | compare |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 通过项数 | 19 | 17 | 15 | 16 | 15 | 16 | 22 |

合计 120 项，每个程序末行都应有 `0 failed`。`static_list` 输出的方括号表示物理下标。`compare` 用四个元素逐位实验，插入的平均搬移次数和平均走步数均为 2，删除时均为 1.5。它不测运行时间。

想自己试试单链表？运行 `.\single.exe input`，输入一串整数，以 `9999` 结束。程序先打印尾插建表的结果，再打印原地逆置的结果。例如输入 `10 16 27 9999`，会看到以下两行。

```text
10 -> 16 -> 27 -> NULL
27 -> 16 -> 10 -> NULL
```

## 约定

| 项目 | 约定 |
| --- | --- |
| 语言标准 | C++17（`-std=c++17`） |
| 一个文件 | 实现一种数据结构或一个对比实验，自带 `main` 测试（或先用 `-c` 编译） |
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
