#ifndef _PROCESS_COPY_H_
#define _PROCESS_COPY_H_

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

// 参数校验：argc, 源文件路径, 进程数
int Pram_check(int argc, const char *srcfile, int pronum);

// 计算每个进程需要拷贝的字节数（blocksize）
int busines_cur(const char *srcfile, int pronum);

// 多进程创建与回收
int process_create(const char *srcfile, const char *destfile, int pronum, int blocksize);

#endif
