// 子进程实际的拷贝程序
// 参数: srcfile destfile blocksize offset
#include "process_copy.h"

#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    const char *srcfile  = argv[1];   // 源文件路径
    const char *destfile = argv[2];   // 目标文件路径
    int blocksize = atoi(argv[3]);    // 当前进程要拷贝的字节数
    int offset    = atoi(argv[4]);    // 拷贝起始偏移量

    int sfd, dfd;
    int total = 0;   // 已拷贝字节数
    int nread;
    char buf[BUF_SIZE];

    // 1. 以只读方式打开源文件
    sfd = open(srcfile, O_RDONLY);
    if (sfd < 0) {
        perror("子进程 open 源文件失败");
        return 1;
    }

    // 2. 打开（或创建）目标文件
    dfd = open(destfile, O_CREAT | O_WRONLY, 0644);
    if (dfd < 0) {
        perror("子进程 open 目标文件失败");
        close(sfd);
        return 1;
    }

    // 3. 偏移到当前进程负责的位置（断点续传核心）
    lseek(sfd, offset, SEEK_SET);
    lseek(dfd, offset, SEEK_SET);

    // 4. 循环拷贝，每次读 BUF_SIZE 字节，直到完成分配的任务
    while (total < blocksize) {
        int remain = blocksize - total;
        int to_read = (remain < BUF_SIZE) ? remain : BUF_SIZE;

        nread = read(sfd, buf, to_read);
        if (nread <= 0)  // 读到文件末尾或出错
            break;

        write(dfd, buf, nread);
        total += nread;
    }

    printf("[子进程 %d] 拷贝完毕，共写入 %d 字节\n", getpid(), total);

    close(sfd);
    close(dfd);
    return 0;
}
