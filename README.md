# 数据结构学习笔记

> 个人数据结构学习仓库：教材/网课笔记整理 + 手写代码实现 + 复盘总结。
> 代码以 **C++17** 为主，每份实现都自带 `main()`，用 `g++` 一条命令即可编译运行。

<!-- 徽章区可以按需替换成你自己的统计 -->
![Language](https://img.shields.io/badge/language-C%2B%2B17-blue)
![Status](https://img.shields.io/badge/status-learning-brightgreen)

---

## 目录结构

```text
.
├── README.md                      # 本文件：仓库总览 + 索引
├── .gitignore                     # 忽略编译产物、IDE 配置等
├── notes/                         # 理论笔记（按章节编号）
│   ├── README.md                  # 笔记索引
│   ├── 00-template.md             # 笔记模板，新建一章时复制它
│   └── 01-complexity.md           # 第 1 章：绪论与复杂度分析
└── code/                          # 代码实现（章节编号与 notes 对应）
    ├── README.md                  # 编译运行说明
    └── cpp/
        └── ch02-linear-list/      # 第 2 章：线性表
            ├── seq_list.cpp       # 顺序表（动态数组实现）
            └── singly_linked_list.cpp  # 单链表（带头结点）
```

**命名约定**

| 对象 | 规则 | 示例 |
| --- | --- | --- |
| 笔记文件 | `notes/NN-topic.md` | `notes/02-stack-queue.md` |
| 代码目录 | `code/cpp/chNN-topic/` | `code/cpp/ch03-stack-queue/` |
| 代码文件 | 小写下划线，一个数据结构一个文件 | `seq_list.cpp` |
| 章内标题 | 文件第一行 `# 第 N 章 ...` | 见各笔记 |

目录与文件名统一用 **ASCII**（中文标题写在文档里头），这样在 Windows、Linux、macOS 之间迁移或克隆都不会乱码。

---

## 笔记索引

| 章节 | 主题 | 笔记 | 状态 |
| :--: | --- | --- | :--: |
| 01 | 绪论与复杂度分析 | [notes/01-complexity.md](notes/01-complexity.md) | ✅ 已完成 |
| 02 | 线性表 | `notes/02-linear-list.md` | ⬜ 待写 |
| 03 | 栈、队列和数组 | `notes/03-stack-queue.md` | ⬜ 待写 |
| 04 | 串 | `notes/04-string.md` | ⬜ 待写 |
| 05 | 树与二叉树 | `notes/05-tree.md` | ⬜ 待写 |
| 06 | 图 | `notes/06-graph.md` | ⬜ 待写 |
| 07 | 查找 | `notes/07-search.md` | ⬜ 待写 |
| 08 | 排序 | `notes/08-sort.md` | ⬜ 待写 |

## 代码索引

| 章节 | 数据结构 / 算法 | 文件 | 语言 |
| :--: | --- | --- | :--: |
| 02 | 顺序表（动态数组） | [seq_list.cpp](code/cpp/ch02-linear-list/seq_list.cpp) | C++17 |
| 02 | 单链表（带头结点） | [singly_linked_list.cpp](code/cpp/ch02-linear-list/singly_linked_list.cpp) | C++17 |

> 目录名里的 `chNN` 对应教材章节号，不是代码文件数量；第 1 章（绪论）没有独立的数据结构，代码示例借用第 2 章顺序表的扩容部分。

---

## 快速开始

每份 `.cpp` 都是**自包含**的：结构定义、测试用例、`main()` 写在同一个文件里，方便单文件复制和调试。

```bash
# 编译（-Wall -Wextra 打开警告，学习阶段建议一直开着）
g++ -std=c++17 -Wall -Wextra -O2 -o seq_list seq_list.cpp

# 运行（Windows PowerShell / cmd）
.\seq_list.exe
# 运行（Linux / macOS / Git Bash）
./seq_list
```

> Windows 上如果 `.\seq_list.exe` 被安全软件拦截，把输出文件名改成 `test.exe` 之类即可。
> 更多编译选项、调试建议见 [code/README.md](code/README.md)。

---

## 学习路线（打勾即表示该章笔记 + 代码都完成）

- [x] 绪论：数据结构三要素、时间复杂度与空间复杂度
- [ ] 线性表：顺序表、单链表、双链表、循环链表、静态链表
- [ ] 栈与队列：顺序栈、链栈、循环队列、双端队列、栈的应用（括号匹配、表达式求值）
- [ ] 串：朴素模式匹配、KMP
- [ ] 树与二叉树：遍历（前/中/后/层）、线索二叉树、并查集、哈夫曼树、二叉排序树、平衡树
- [ ] 图：邻接矩阵/邻接表、BFS/DFS、最小生成树、最短路径、拓扑排序、关键路径
- [ ] 查找：顺序/折半查找、分块查找、B 树、散列表
- [ ] 排序：插入、交换、选择、归并、基数，以及稳定性与复杂度对比

---

## 写作约定

1. **笔记只记自己的话**：概念用自己的表述重写一遍，比抄书有用。
2. **每章固定结构**：要点 → 概念 → 实现思路 → 操作复杂度表 → 代码 → 易错点 → 待办（模板见 [notes/00-template.md](notes/00-template.md)）。
3. **代码必须能跑**：写完先编译，把输出结果一并记在笔记里；错的版本不要留在仓库里。
4. **一个文件一个结构**：不要把多个数据结构塞进同一个 `.cpp`，复习时不好定位。
5. **易错点单独记**：错误往往集中出现在几个点上（比如链表断链、循环队列判空判满），单独列出来反复看。

## Git 提交约定

提交信息用 `type: 简短说明` 的形式，方便日后翻历史：

| type | 用途 |
| --- | --- |
| `note` | 新增/修改笔记 |
| `code` | 新增/修改代码实现 |
| `fix` | 修正笔误或代码 Bug |
| `chore` | 目录调整、忽略规则等杂项 |

```bash
git add .
git commit -m "code: 完成顺序表插入删除与扩容实现"
git push
```

## 备份说明

本仓库通过 GitHub 远程仓库备份，`main` 分支即最新内容：

- 每写完一章（笔记 + 代码 + 自测通过）就提交并推送一次；
- 推送前用 `git status` 确认没有混入编译产物（`.exe`、`build/` 已被 `.gitignore` 忽略）；
- 只提交自己写的笔记和代码，不提交教材 PDF、课件等大文件或有版权的资料。
