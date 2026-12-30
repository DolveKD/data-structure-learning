# 数据结构学习笔记

> 个人数据结构学习仓库：**王道数据结构视频**逐节笔记 + 手写代码实现。
> 笔记按视频分节编号（`x.x.x`），一节课一篇；代码以 **C++17** 为主。
>
> 视频：[王道计算机考研 数据结构](https://www.bilibili.com/video/BV1b7411N798/)

---

## 目录结构

```text
.
├── README.md            # 总览与索引
├── .gitignore           # 忽略编译产物、IDE 配置
├── notes/               # 2.2 顺序表、2.3 链表，逐节笔记
└── code/
    ├── README.md        # 编译、练习与测试结果
    ├── question/        # 单链表问答与 C++ 输入输出流专题
    └── cpp/             # 每个子目录包含一个独立的 C++17 程序
```

## 笔记索引

| 编号 | 标题 | 视频 | 状态 |
| :--: | --- | :--: | :--: |
| 2.2.1 | [顺序表的定义](notes/2.2.1-顺序表的定义.md) | [P9](https://www.bilibili.com/video/BV1b7411N798/?p=9) | ✅ |
| 2.2.2.1 | [顺序表的插入和删除](notes/2.2.2.1-顺序表的插入和删除.md) | [P10](https://www.bilibili.com/video/BV1b7411N798/?p=10) | ✅ |
| 2.2.2.2 | [顺序表的查找](notes/2.2.2.2-顺序表的查找.md) | [P11](https://www.bilibili.com/video/BV1b7411N798/?p=11) | ✅ |
| 2.3.1 | [单链表的定义](notes/2.3.1-单链表的定义.md) | [P12](https://www.bilibili.com/video/BV1b7411N798/?p=12) | 部分核对 |
| 2.3.2.1 | [单链表的插入和删除](notes/2.3.2.1-单链表的插入和删除.md) | [P13](https://www.bilibili.com/video/BV1b7411N798/?p=13) | 部分核对 |
| 2.3.2.2 | [单链表的查找](notes/2.3.2.2-单链表的查找.md) | [P14](https://www.bilibili.com/video/BV1b7411N798/?p=14) | 部分核对 |
| 2.3.2.3 | [单链表的建立](notes/2.3.2.3-单链表的建立.md) | [P15](https://www.bilibili.com/video/BV1b7411N798/?p=15) | 部分核对 |
| 2.3.3 | [双链表](notes/2.3.3-双链表.md) | [P16](https://www.bilibili.com/video/BV1b7411N798/?p=16) | 部分核对 |
| 2.3.4 | [循环链表](notes/2.3.4-循环链表.md) | [P17](https://www.bilibili.com/video/BV1b7411N798/?p=17) | 音画已核对 |
| 2.3.5 | [静态链表](notes/2.3.5-静态链表.md) | [P18](https://www.bilibili.com/video/BV1b7411N798/?p=18) | 音画已核对 |
| 2.3.6 | [顺序表和链表的比较](notes/2.3.6-顺序表和链表的比较.md) | [P19](https://www.bilibili.com/video/BV1b7411N798/?p=19) | 音画已核对 |

> 当前已整理至 2.3.6，下一节是 3.1.1 栈的基本概念。P12–P16 已有笔记，原音尚待逐段核听，各篇文末列出核对范围。

## 代码索引

| 章节 | 数据结构 | 文件 | 说明 |
| :--: | --- | --- | --- |
| 2.2 | 顺序表 | [sequence list.cpp](<code/cpp/ch02-linear-list/sequence list.cpp>) | `sqList` 类：动态数组、扩容、插入、删除、按位/按值查找；文件内有 `main` 自测 |
| 2.3.1–2.3.2.3 | 单链表 | [linked list.cpp](<code/cpp/ch02-linked list/linked list.cpp>) | 头插、尾插、增删查找、逆置和输入练习 |
| 2.3.3 | 双链表 | [double_linked_list.cpp](code/cpp/ch02-double_linked_list/double_linked_list.cpp) | 前插、后插、指定结点删除和双向遍历 |
| 2.3.4 | 循环单链表 | [circular_linked_list.cpp](code/cpp/ch02-circular_linked_list/circular_linked_list.cpp) | 从尾指针走几步能到头结点？删掉唯一元素后，尾指针指向谁？ |
| 2.3.4 | 循环双链表 | [circular_double_linked_list.cpp](code/cpp/ch02-circular_double_linked_list/circular_double_linked_list.cpp) | 在尾部插入 27，跟踪头结点的 `prior`。正反各走一圈。 |
| 2.3.5 | 静态链表 | [static_linked_list.cpp](code/cpp/ch02-static_linked_list/static_linked_list.cpp) | 在 10、27 之间插入 16，观察位序 2 为什么落在 3 号槽。 |
| 2.3.6 | 顺序表和链表的比较 | [list_comparison.cpp](code/cpp/ch02-list_comparison/list_comparison.cpp) | 逐位插入与删除，分别数顺序表搬移次数和链表找前驱的步数。 |

另见[单链表代码问答](code/question/2.3-单链表.md)和[字符串流与 C++ 输入输出流](code/question/2.3-sstream与C++输入输出流.md)。

## 快速开始

在项目根目录用 PowerShell 运行循环单链表示例。

```powershell
g++ -std=c++17 -Wall -Wextra -O2 "code/cpp/ch02-circular_linked_list/circular_linked_list.cpp" -o ring.exe
.\ring.exe
```

程序会打印 `10 -> 16 -> 27 -> HEAD`，末行应为 `16 passed, 0 failed`。七个程序各有自己的 `main`，详见[逐个编译与运行说明](code/README.md)。

## 学习路线

- [x] 2.2 顺序表
- [x] 2.3 单链表、双链表、循环链表、静态链表及顺序表和链表的比较
- [ ] 3.1.1 栈的基本概念及之后章节

## 写作约定

1. 笔记编号用视频的 `x.x.x`，文件名为 `编号-标题.md`。
2. 按视频顺序写清概念、代码和复杂度，考点与易错点随知识点说明。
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
