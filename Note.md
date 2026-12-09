# Gain From CS50

## lec1 C
- 代码质量评估：正确性、设计、风格

## lec2 Arrays
- string的本质是\0结尾的字符数组，在C中用char*（指向字符串第一位字符）或char[]表示
- 小黄鸭调试法：解释自己的代码逻辑

## lec4 Memory
- 内存分为：代码区，全局区，只读区，栈，堆
- 32位指针和64位指针的区别：能指向内存地址的总数量
- 存储元件：寄存器->CPU缓存->内存RAM->外存SSD
- &（取地址）表示变量的地址，\*（解引用）表示指针或者指针所指的变量，这些习惯上跟在类型后面，空格前面
- 0x前缀代表十六进制，优势在于能用更少位数表示二进制信息
- 动态内存分配应该检查分配失效情况（NULL）
- malloc后应该有free
- 缓冲区溢出会覆盖相邻内存，应该检查缓冲区内容长度
- 文件读写
    - 1.文件指针类型FILE;
    - 2.打开文件，返回指针`fopen(文件名,"r"/"w"/"a");`
    - 3.`fread/fwrite(变量地址,字节数,数量,指针)`，`fprintf(指针,"格式符",变量)`
    - 4.`fclose(指针)`
- 命令行参数会返回 1.argc参数个数（包括命令）2.argv具体参数

## lec6 Python
- `print(f"hello,{name}")`进行占位符形式的输出
- `print`中字符串可以+和*
- 命名参数:`end=""`取消默认换行
- python中单双引号都可以定义字符串，社区中倾向用单引号
- python中的数据类型有:bool,float,int,str
- 面向对象编程：`.lower()`，(类型、库)->对象，函数->方法
- 用不到的循环变量写成_
- `if __name__ == "__main__"` 避免导入库时执行main函数
- `//`用于进行整数除法
- 异常处理机制：`try-except`
- python对作用域的处理并不严格
- 列表:增加`.append()` 求和`sum()` 长度`len()`
- `for-else`遍历整个循环没有执行`break`，则执行`else`
- `if a in list`遍历list判断是否存在a
- 键值对定义:`dic={"key":"value",...}`
- csv:追加模式打开文件`with open("doc.csv","a") as filename:`，创建对象 `writername = csv.writer(filename)`，写入`writername.writerow([content])`，字典`writername = csv.DictWriter(filename,fieldnames=[])`，`writer.writerow({...})`，字典读写的健壮性比列表强

## lec7 SQL
- `sqlite3 DatabaseName`创建数据库
- `.mode csv`以csv格式进入数据库
- `.import FileName TableName`导入数据
- `.quit`退出
- `CREATE TABLE TableName (show_id DataType NOT NULL, PRIMARY KEY (column)...);`建表
- `NOT NULL`不能为空，`PRIMARY KEY`主键，`FOREIGN KEY() REFERENCES TableName (column)`外键
- `CREATE INDEX name ON table (column,...)`索引优化
- `SELECT */ColomnName FROM TableName;` 读取数据
- `SELECT COUNT(*/DISTINCE language) FROM TableName;`总数
- `SELECT DISTINCE ColomnName From favorites;`不同的量
- `SELECT ... TableName WHERE ColomnName = 'Name';`查询条件设置,
- `SELECT ... TableName GROUP BY ColomnName ORDER BY COUNT(*) DESC;`分组进行，按数量降序排列
- `SELECT COUNT(*) AS n FROM TableName;`别名设置
- `SELECT ... LIMIT Number`限制输出Number个
- `INSERT INTO TableName (column) VALUES(value);`写入
- `DELETE FROM TableName WHERE ...`删除一行
- `UPDATE TableName SET column = valse WHERE ...`修改
- `DROP TABLE TableName`删除表
- `SELECT * FROM TableName WHERE column IN(SELECT column FROM TableName WHERE ...);`多表嵌套查询
- `SELECT * FROM Table1 JOIN Table2 ON Table1.column1 = Table2.column2`多表连接查询
- 嵌套去重基于`IN`的存在性判断，连接的重复基于`JOIN ON`连接成宽表
- `AND`等价`&&`，`OR`等价`||`，`''`等价`\'`，`LIKE + %`通配符，`A, B`并列A和B
- `sorted()`python排序，可以设置key,reverse.Eg:`sorted(dic,key=dic.get,reverse=True)`按值从大到小排序
- 竞态条件：防止多线程同时操作同一个数据引发问题

## lec8 HTML, CSS, JavaScript
- 
    |名词|含义|
    |---|---|
    |TCP|传输控制协议，一种面向连接、可靠、基于字节流的传输层协议，保证数据按序、不丢不重地到达|
    |IP|互联网协议，负责给每台设备分配地址|
    |端口|传输层用来标识同一台主机上不同应用程序或服务的数字编号（0~65535）|
    |序列号|TCP 报文段中的一个字段，给字节流编号，用于保证数据按序到达、去重和确认|
    |DNS|域名系统，把人类易记的域名（如 www.example.com）解析成对应的 IP 地址|
    |DHCP|动态主机配置协议，自动给设备分配 IP 地址、子网掩码、网关和 DNS 等网络配置|
    |www|子域名/主机名，通常用来指向提供网站服务的服务器|
    |HTTP|超文本传输协议，请求网页并接受网页内容，默认返回根目录|
- `curl -I` 只显示网站的响应头部信息
- HTML:核心语法是标签和属性；图像标签一类不需要闭合标签
- 
    |标签|作用|
    |---|---|
    |<!DOCTYPE html>|声明文档类型为 HTML5|
    |`<html>`|根元素，包含整个页面|
    |`head`|存放元数据，如标题、编码、样式、脚本|
    |`<body>`|页面可见内容|
    |`<title>`|浏览器标签页标题|
    |`<p>`|段落|
    | `<h6>`|粗体标题1~6|
    |`ul`|无序列表|
    |`ol`|有序列表|
    |`li`|列表项|
    |`<table>`|表格|
    |`<tr>`|行|
    |`<td>`|数据单元格|
    |`<img alt="替代文本" src="地址">`|图片|
    |`<video>`|视频|
    |`<source src="地址" type=="类型/子类型">`|视频源|
    |`<a href="地址">`|超链接|
    |`<form>`|表单|
    |`<input>`|输入控件|
    |`<button>`|按钮|
    |`<select>`|下拉菜单|
    |`type="submit"`|提交表单|
    |`type="radio"`|单选按钮|
    |`type=checkbox`|复选框|
- css像具体美化，html像框架
- `class`类是运用一组封装好的属性的方法
- 单独的css文件通过link写在head处，eg：`<link href="" rel="stylesheet>"`
- html支持实体符号，eg：`&#169;`
- css使用驼峰命名法，用大写字母替代连字符
- 框架，类似第三方库，eg：bootstrap
- css语法：`tags{attribute:content;}`
- id：精确应用css属性
- **JS**
  - 监听事件，执行操作
  - 为避免竞态条件，将代码放在页面末尾
  - `if-else` 条件判断同 C
  - `let` 定义变量
  - `for` 循环同 C
  - `function`函数
  - `${}`类似f字符串
  - `document.querySelector()`找到页面元素
  - `addEventListener("click", ...)`监听事件
  - `.innerHTML=`` `修改html内容
  - `window.setInterval(function,time)`定时执行函数
  - 单双引号都可行，类python
  - `<script src="">`链接

## lec9 Flask
- `app = Flask(__name__)`创建一个名为app的变量并将当前文件转换成一个flask应用，`__name__`指的是当前文件的名称
- python装饰器是一种特殊函数，影响紧随其后的函数的行为
- `@app.route("/")`将下一行的函数与/路由
- `render_template("index.html")`返回templates文件夹中的index.html
- `request.args["name"]`返回url中key==name的value，request.arg是一个字典
- `request.args.get("name","world")`返回value，或者默认值world
- `{{}}`表示占位符，来自Jinja模板库
- `{% block name %}{% endblock %}`代码块的占位符，使用时在html首行加上`{% extends "layout.html" %}`，在目标代码块前后加上相同的内容
- `{% if %} ... {% else %} ... {% endif%}`Jinja支持在html中进行逻辑判断
- `{% for ... in ... %}...{% endfor %}`Jinja支持在html中进行循环
- `<form method="get">`将表单内容输入url中
- `post`方法可以将参数隐藏，但是默认路由是get，因此需要加上参数`methods=[POST]`，且`request.args.get`改为`request.form.get`来接受表单数据
- `request.method`返回http报文中的method
- `redirect("")`重定向
- 图片音视频等静态资源放在static文件夹
- MVC模型：model,viewer,controller
- session服务端存储和使用cookies，类似专属全局字典
- API只返回所需数据

# Gain From CPL

## Lesson1
- C语言的翻译：.c--预处理->.i--编译->.s--汇编->.o--链接->.exe

## Lesson2
- scanf的输入最好一一对应缓冲区输入
- scanf同时支持控制数量（数组），精度，printf用变量赋值的话，宽度或精度 \* 各取一个 int
- scanf不使用无宽度限制的%s，检查scanf的返回值，以防止缓冲区溢出
- `fgets(line, sizeof(line), stdin)`
- sscanf使用同scanf,第一个参数是字符串
- fgets+sscanf比scanf安全
- printf标识符
    -   |符号|作用|
        |---|---|
        |`%.Ns`|前N位|
        |`%.Nf`|小数|
        |`%.NG`|有效数字|
        |`%.NE`|小数|
        |`%0Nd`|N位，不足补0|
        |`%Nd`|右对齐补空格|
- pow在开负数的奇数次根时会出错

## Lesson3
- 输出失败要处理剩余字符，用 `%*` 赋值抑制符
- 或、与、非
- 三则表达式?:

## Lesson4
- `go-while`语句的使用

## Lesson5
排序|核心思想
---|---
冒泡排序|相邻元素比较交换，每轮把最大值移到末尾
选择排序|每轮从未排序部分找最小值，与第一个元素交换
插入排序|把当前元素插入到已有序部分的合适位置
归并排序|合并两个有序数组，逐层划分再合并
- 内存二维数组按行主序连续存放，最后一个下标变化最快
- 多维数组初始化只能省略第一维，eg:`int a[][3] = {1,2,3,4,5,6};`
- `const int n = 3; `在 C17 中不是整数常量表达式，不能用做数组长度，固定维度用 #define 或 enum

## Lesson6
- C中允许不含`\0`的字符数组初始化，但是不能用%f输出
- `exit(0)`终止整个程序
- `add(i++, i++);`对同一对象的两次修改没有先后关系，在 C17 中是未定义行为
- `[[nodiscard]]` 提醒调用者使用返回值，`[[noreturn]]` 承诺不返回到调用处
- 头文件用 `extern` 声明，源文件唯一真实定义，`#include "name.h"`实现多文件共享且防重定义
- `static`静态变量默认为0
- `const`限制通过数组指针修改元素
- 二维数组，数组名指向一行，作参数时需要指定列数
- `a[i][j]`等价`*(*(a + i) + j)`

## Lesson7
- 另一种理解补码的方式：最高位权重取负数
- 0 开头是八进制，0x 开头是十六进制
- U、L、LL影响常量类型
- 普通表达式的 sizeof 不执行自增
- 有符号和无符号混合运算：
    - 无符号高或等，优先用无符号
    - 有符号高，用有符号，不够就用有符号对应的无符号
- `strlen`返回无符号
- 浮点数值每翻一倍，它相邻两个数字之间的“间距（精度）”也就跟着翻一倍，eg:`float f = 16777217;`打印出来`16777216.000000`
- IEEE 就近舍入：等距时取最低保留位为 0 的一侧，eg:`float x = 16777216.0f;float rounded = x + 1.0f;  // 16777216.0f`
- 小项先合并，可能减少低位信息的损失，但不能保证逆序对任意数据都更好
- 浮点数相等要用`|a − b| ≤ max(abs_tol, rel_tol × max(|a|, |b|))`

## Lesson8
- 二维数组指针:`int (*whole)[3][4] = &matrix;`，声明这是一个指向多大的数组的指针
- 多维数组指针需要多次解引用:`*(*(matrix + 1) + 5) `读取 matrix[1][5]
- 指针数组:`int *q[3] = {&a, &b, &c};`
- 只读指针:`int *const p = &a;`指针不能改；`const int *p = &a`不能用指针改对象

## Lesson9
- 解引用`*`与前缀/后缀运算符`++`同时出现，谁在后面先谁优先级高
- `size_t`是无符号整数类型，大小自适应系统
- `free`后要将指针置为`NULL`
- `calloc`申请并且置为零，eg:`int *p = calloc(n, sizeof(*p));`
- `realloc`调整已有空间，eg:
    ```c
    int *temp = realloc(p, new_n * sizeof(*p));
    if (temp == NULL) {
        return 0;
    } else {
        p = temp;
    }

    ```
-   |目标|函数|返回值|
    |---|---|---|
    |首/末字符|strchr/strrchr|char*|
    |用分割符切开的下一个词|strtok|char*|
    |复制或追加|strcpy/strcat|?|

## Lesson10
- 函数指针
    ```c
    int Abs(int x) {
        return x < 0 ? -x : x;
    }
    int (*f)(int) = Abs;
    printf("%d\n", f(-100));
    printf("%d\n", (*f)(-100));//*f(x) 会先调用，再解引用返回值
    ```
- 函数指针数组
    ```c
    int x = 100, y = 200;
    int *fx1(void) { return &x; }
    int *fx2(void) { return &y; }
    int *(*g[])(void) = {fx1, fx2};
    printf("%d\n", *g[1]()); // 200
    ```
- 顺时针解读法
    - `void (*(*g(void))(int))(char);`
    - 1.这条是"函数返回函数指针"的经典套娃。从 g 出发：
    - 2.g 后紧跟 (void) → g 是函数，无参数；
    - 3.往外遇 * → 返回指针；
    - 4.遇 (int) → 指向接受 int 的函数；
    - 5.再遇 * → 该函数返回指针；
    - 6.再遇 (char) → 指向接受 char 的函数；
    - 7.最后 void → 返回 void
- `typedef 已有的类型  新名字;`注意新名字在"变量名该在的位置"上

## Lesson11
- 点号直接指定成员。未指定的下一项，从刚指定成员的后一个成员继续
    ```c
    struct A x = {.c = 5.5, .a = 'D', .b = 20};
    struct A y = {.b = 10, 5.5};
    struct A z = {.c = 5.5};
    ```
- 初始化列表要强转才能赋值
- `offsetof` 量成员相对对象起点的位置。`_Alignof` 量这个类型要求的对齐
- `union`所有成员共享同一块空间，按照什么类型去读，就会得到什么结果
- :位域
    ```c
    struct Fields {
        unsigned int rs : 2;
        unsigned int rt : 2;
        unsigned int op : 4;
    };
    ```

## Lesson11
- 链表要注意
    - 头尾特判，或者建立哨兵
    - 修改顺序，注意改后不再用
    - `free`要特别处理，比如逐个节点遍历free而不是free头

## Lesson 12
- 宏定义参数要加括号，否则只是简单替换，影响表达式
    ```c
    #define SQR(x) x * x
    SQR(1 + 2)
    // 展开后
    1 + 2 * 1 + 2
    ```
- `do-while`组成完整语句
    ```c
    #define INC_GOOD(x, y) \
        do { (x)++; (y)++; } while (0)
    ```
- #把参数转换成字符串，`printf`第一个参数可以是多个双引号组成的字符串
    ```c
    #define PRINT(x) \
        printf(#x " = %d\n", (x))
    PRINT(id1 / id2);
    //printf("id1 / id2" " = %d\n", (id1 / id2));
    ```
- `##`记号拼接
    ```c
    #define MK_ID(n) id##n
    int MK_ID(1) = 10;
    //int id1 = 10;
    ```
- `#undef`取消定义
- 调试信息
    |名称|	含义|
    |---|---|
    |__FILE__|	源文件名|
    |__LINE__|	源代码行号|
    |__DATE__|	翻译日期|
    |__TIME__|	翻译时间|
    |__STDC__|	标准 C 实现定义为 1|
- 条件宏定义
    ```c
    #define DEBUG 0
    //main()
    #if DEBUG //ifdef 判断已定义 #ifndef判断未定义
        puts("trace");
    #endif
    //值为 0，去掉这段源码
    ```
- `assert`用来在调试阶段检查必须成立的条件。如果条件不成立，程序中止
- `__VA_ARGS__`可变参数宏
    ```c
    #define LOG(...) \
    fprintf(stderr, __VA_ARGS__)
    LOG("ready\n");
    LOG("count=%d\n", count);
    //fprintf(stderr, "ready\n");
    //fprintf(stderr, "count=%d\n", count);
    ```
- `fopen`参数:`r+/w+`在基础上写入当前位置，`a+`写入末尾
- `fread/fwrite`二进制读写，`fscanf/fprintf`格式化读写
- `fseek`移动到指定位置，(指针，字节，SEEK_SET)
- `rewind`回到文件开头，(指针)
- `fflush`可以提前写出缓冲区，`fclose` 则写出余下内容并关闭流

# Gain From deepseek
- `#define A B`  宏定义，作用是把代码中的A替换成B
- `memset(a,-1,sizeof(a));`  初始化C++
- `strlen(a);`   字符串长度C
- `realloc(p,sizeof(int));` 重新分配内存
- `void *memcpy(void *dest, const void *src, size_t n);` 从 src 复制 n 个字节到 dest，返回 dest
- 学会读像上面一样的说明
- `static int` 函数内初始化一次，全局访问，或者是只读
- memset按字节填充,极大0x3f,
- 图和集合往往可以转化。
- 不确定数据组数时使用`while(cin)`
- 偏序是集合上满足自反性、反对称性和传递性的二元关系；它允许有些元素之间不可比较
- 建图虚拟节点优化NM->N+M
- 负进制转换和正进制的共同点：mod
- sort+unique去重
- 每个合数都有小于sqrt的最小质因子
- C的类型转换是(double)a
- enum整数常量表达式，eg:`enum { MAXN = 1000005 }; int a[MAXN];`
- `fflush`只能用来清空输出缓冲区，`fflush(stdout)`，清空输出缓冲区用`getchar`循环或`fgets`
- c语言支持`void qsort(void *base, size_t nmemb, size_t size,int (*compar)(const void *, const void *));`
- 快读模板
    ```c
    char buf[1 << 24];
    int buf_pos = 0, buf_len = 0;

    char get_char() {
        if(buf_pos == buf_len){
            buf_len = fread(buf, 1, sizeof(buf), stdin);
            buf_pos = 0;
            if(buf_len == 0)return EOF;
        }
        return buf[buf_pos++];
    }

    char read_nonspace() {
        char c = get_char();
        while(c != '*' && c != '?' && (c < '0' || c > '9'){
            if(c == EOF) return EOF;
            c = get_char();
        }
        return c;
    }
    ```
- 二维数组扁平化：`#define S(r, c) state[(r) * W + (c)]`
- 运算符重载：
    ```cpp
    bool operator<(const Node& o) const {
        if (val != o.val) return val > o.val;
        else return x > o.x;
    }
    ```
- 消除所有逆序对的过程就是排序的过程，逆序对数就是冒泡排序交换的次数