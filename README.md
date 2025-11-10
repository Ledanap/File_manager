# 文件管理工具
这是一个用C语言写的命令行文件管理工具。

## 怎么编译

输入命令：
make

## 怎么使用

复制文件：
./filemanager -c 原文件.txt 新文件.txt

移动文件：
./filemanager -m 旧名字.txt 新名字.txt

删除文件：
./filemanager -d 要删除的文件.txt

搜索文件内容：
./filemanager -s 文件.txt "要找的文字"

显示帮助：
./filemanager -h
