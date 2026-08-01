# processbar

Linux下实现的命令行进度条。


## 项目功能

实现类似：

[#####-----] 50%

的动态进度显示。


## 项目结构
```
processbar
├── main.c
├── processbar.c
├── processbar.h
└── Makefile
```

## 编译运行

make

./Myprocessbar


## 使用技术

- C语言
- stdout缓冲区
- 回车换行控制
- Makefile自动化编译


## 效果展示

<img width="1281" height="509" alt="image" src="https://github.com/user-attachments/assets/b2fdb954-c86d-41aa-a1cc-59881bb5d039" />



## 后续优化

- 增加颜色
- 增加速度显示
- 支持文件下载进度
