# 数据结构学习笔记

> 个人数据结构学习仓库：**王道数据结构视频**逐节笔记 + 手写代码实现。
> 笔记按视频分节编号（`x.x.x`），一节课一篇；代码以 **C++17** 为主。
>
> 视频：[王道计算机考研 数据结构](https://www.bilibili.com/video/BV1b7411N798/)

---

## 目录结构

```text
.
├── README.md                              # 本文件：总览 + 索引
├── .gitignore                             # 忽略编译产物、IDE 配置
├── notes/                                 # 视频逐节笔记（x.x.x 编号）
│   ├── 2.2.1-顺序表的定义.md
│   ├── 2.2.2.1-顺序表的插入和删除.md
│   └── 2.2.2.2-顺序表的查找.md
└── code/
    ├── README.md                          # 编译运行说明
    └── cpp/
        ├── linked list.cpp                # 单链表实现（练习中）
        └── ch02-linear-list/
            └── sequence list.cpp          # 顺序表 sqList 实现（含 main 测试）
```

## 笔记索引

| 编号 | 标题 | 视频 | 状态 |
| :--: | --- | :--: | :--: |
| 2.2.1 | [顺序表的定义](notes/2.2.1-顺序表的定义.md) | [P9](https://www.bilibili.com/video/BV1b7411N798/?p=9) | ✅ |
| 2.2.2.1 | [顺序表的插入和删除](notes/2.2.2.1-顺序表的插入和删除.md) | [P10](https://www.bilibili.com/video/BV1b7411N798/?p=10) | ✅ |
| 2.2.2.2 | [顺序表的查找](notes/2.2.2.2-顺序表的查找.md) | [P11](https://www.bilibili.com/video/BV1b7411N798/?p=11) | ✅ |

> 当前进度：2.2 顺序表。下一节 2.3 单链表——代码已开始写，笔记待补。

## 代码索引

| 章节 | 数据结构 | 文件 | 说明 |
| :--: | --- | --- | --- |
| 2.2 | 顺序表 | [sequence list.cpp](<code/cpp/ch02-linear-list/sequence list.cpp>) | `sqList` 类：动态数组、扩容、插入、删除、按位/按值查找；文件内有 `main` 自测 |
| 2.3 | 单链表 | [linked list.cpp](<code/cpp/linked list.cpp>) | 带头结点的单链表练习：初始化、插入、删除、头插法/尾插法建立（尚未加 `main`） |

---

## 快速开始

顺序表实现自带 `main`，可以直接编译运行：

```bash
cd code/cpp/ch02-linear-list

# 编译（-Wall -Wextra 打开警告，学习阶段建议一直开着）
g++ -std=c++17 -Wall -Wextra -O2 -o test "sequence list.cpp"

# 运行
./test                    # Linux / macOS / Git Bash
.\test.exe                # Windows PowerShell / cmd
```

单链表目前只有实现、没有 `main`，先只编译成目标文件：

```bash
cd code/cpp
g++ -std=c++17 -Wall -Wextra -c "linked list.cpp"
```

> 文件名带空格，命令行里一定要用引号把文件名包起来。
> 更多编译说明见 [code/README.md](code/README.md)。

---

## 学习路线

- [x] 2.2.1 顺序表的定义
- [x] 2.2.2.1 顺序表的插入和删除
- [x] 2.2.2.2 顺序表的查找
- [ ] 2.3.x 单链表（代码已有，笔记待写）
- [ ] 3.1.1 栈的基本概念及之后章节

---

## 写作约定

1. 笔记编号用视频的 `x.x.x`，文件名为 `编号-标题.md`。
2. 每篇写清：概念/定义 → 代码 → 复杂度 → 考点与易错点。
3. 代码先编译通过、测试通过，再提交。
4. 不提交 `.exe`、`.vscode/` 等本地产物（`.gitignore` 已处理）。

## Git 提交约定

提交信息用 `type: 简短说明`：

| type | 用途 |
| --- | --- |
| `note` | 新增/修改笔记 |
| `code` | 新增/修改代码实现 |
| `fix` | 修正笔误或代码 Bug |
| `chore` | 目录调整、忽略规则等杂项 |

## 备份说明

- 远端仓库：<https://github.com/DolveKD/data-structure-learning>
- `main` 分支为最新内容；本地提交后按需推送。
