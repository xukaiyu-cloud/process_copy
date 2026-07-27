#include "process_copy.h"

int main(int argc, char *argv[])
{
    // 默认进程数为 5
    int pronum = 5;
    int blocksize;

    // 如果用户传入了进程数参数
    if (argc == 4)
        pronum = atoi(argv[3]);

    // 1. 参数校验
    if (Pram_check(argc, argv[1], pronum) < 0)
        return 1;

    // 2. 计算每个进程分配的拷贝块大小
    blocksize = busines_cur(argv[1], pronum);
    printf("文件总大小已计算，每个进程拷贝 %d 字节\n", blocksize);

    // 3. 创建多进程开始拷贝
    process_create(argv[1], argv[2], pronum, blocksize);

    printf("拷贝完成！\n");
    return 0;
}
