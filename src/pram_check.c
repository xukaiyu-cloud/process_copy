#include "process_copy.h"

int Pram_check(int argc, const char *srcfile, int pronum)
{
    // 检查参数个数（程序名 + srcfile + destfile 至少 3 个）
    if (argc < 3) {
        printf("用法: ./process_copy <源文件> <目标文件> [进程数]\n");
        printf("示例: ./process_copy src.txt dest.txt 5\n");
        return -1;
    }

    // 检查源文件是否存在
    if (access(srcfile, F_OK) != 0) {
        printf("错误: 源文件 '%s' 不存在！\n", srcfile);
        return -1;
    }

    // 校验进程数范围（0 < pronum <= 100）
    if (pronum <= 0 || pronum > 100) {
        printf("错误: 进程数必须在 1~100 之间！\n");
        return -1;
    }

    return 0;
}
