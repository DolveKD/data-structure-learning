# 代码实现

这里是各章节数据结构与算法的**手写实现**，与 [`notes/`](../notes/) 的章节编号一一对应。

## 目录

```text
code/
└── cpp/
    └── ch02-linear-list/          # 第 2 章：线性表
        ├── seq_list.cpp           # 顺序表（动态数组）
        └── singly_linked_list.cpp # 单链表（带头结点）
```

## 编译与运行

每份 `.cpp` 都是**自包含**的，结构定义 + 测试用例 + `main()` 在同一个文件里。

```bash
# 1. 进入对应章节目录
cd code/cpp/ch02-linear-list

# 2. 编译（学习阶段建议一直开 -Wall -Wextra）
g++ -std=c++17 -Wall -Wextra -O2 -o seq_list seq_list.cpp

# 3. 运行
./seq_list                 # Linux / macOS / Git Bash
.\seq_list.exe             # Windows PowerShell / cmd
```

想要附带调试信息，把 `-O2` 换成 `-g`，再用 gdb 调试：

```bash
g++ -std=c++17 -g -Wall -Wextra -o seq_list seq_list.cpp
gdb ./seq_list
```

## 约定

| 项目 | 约定 |
| --- | --- |
| 语言标准 | C++17（`-std=c++17`） |
| 一个文件 | 只放一个数据结构或一类算法，自带 `main()` |
| 命名 | 文件名小写下划线：`seq_list.cpp`、`dijkstra.cpp` |
| 异常 | 越界、空表等非法操作抛 `std::out_of_range`，不要静默返回错误值 |
| 内存 | 动态申请的内存优先用 `new`/`delete` 配对管理，并观察析构函数是否泄漏 |
| 注释 | 只写「为什么」和「易错点」，不写「这行在赋值」这种废话 |

## 新增一章的步骤

```bash
# 1. 建目录（编号与 notes 对应）
mkdir code/cpp/ch03-stack-queue

# 2. 新建 .cpp，写完自测
g++ -std=c++17 -Wall -Wextra -O2 -o test code/cpp/ch03-stack-queue/stack.cpp
./test

# 3. 更新根 README 的「代码索引」表格，然后提交
git add . && git commit -m "code: 新增顺序栈实现"
```

## 检查清单（提交前过一遍）

- [ ] `-Wall -Wextra` 下零警告
- [ ] 正常路径和边界情况（空表、单元素、越界）都测过
- [ ] 没有把 `.exe`、`build/` 之类的产物加进 Git（`.gitignore` 已处理）
- [ ] 根 README 的索引表已同步更新
