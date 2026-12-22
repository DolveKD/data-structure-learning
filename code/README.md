# 代码实现

各章节数据结构的手写实现，与 [`notes/`](../notes/) 的分节编号对应。

## 目录

```text
code/
├── README.md
└── cpp/
    ├── linked list.cpp                 # 单链表（带头结点，练习中）
    └── ch02-linear-list/
        └── sequence list.cpp           # 顺序表（动态数组，含 main 测试）
```

## 编译与运行

### 顺序表 — `sequence list.cpp`

```bash
cd code/cpp/ch02-linear-list

g++ -std=c++17 -Wall -Wextra -O2 -o test "sequence list.cpp"

./test                # Linux / macOS / Git Bash
.\test.exe            # Windows PowerShell / cmd
```

`main` 里是自测：插入、删除、查找、扩容、非法位置等 19 项检查。

### 单链表 — `linked list.cpp`

目前只有实现（初始化、插入、删除、头插法/尾插法建立），还没有 `main`：

```bash
cd code/cpp
g++ -std=c++17 -Wall -Wextra -c "linked list.cpp"
```

> 文件名里带空格，命令行一定要加引号。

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
