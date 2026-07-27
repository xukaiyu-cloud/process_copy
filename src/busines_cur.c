#include "process_copy.h"

int busines_cur(const char *srcfile, int pronum)
{
    int fd;
    int size;
    int blocksize;

    // 用系统调用 open 打开源文件
    fd = open(srcfile, O_RDONLY);
    if (fd < 0) {
        perror("open 失败");
        return -1;
    }

    // lseek 到文件末尾获取文件总大小
    size = lseek(fd, 0, SEEK_END);
    close(fd);

    // 计算每个进程分配的字节数（向上取整，防止漏拷贝）
    if (size % pronum == 0)
        blocksize = size / pronum;
    else
        blocksize = size / pronum + 1;

    return blocksize;
}
