# 顶层 Makefile
CC = gcc
CFLAGS = -Wall -I./include

all:
	# 1. 编译主程序
	$(CC) $(CFLAGS) src/main.c src/pram_check.c src/busines_cur.c src/process_create.c -o process_copy
	# 2. 编译子进程拷贝程序
	$(CC) $(CFLAGS) Mod/copy.c -o Mod/copy

clean:
	rm -f process_copy Mod/copy *.o
