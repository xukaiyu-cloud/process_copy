#include "process_copy.h"

int process_create(const char *srcfile, const char *destfile, int pronum, int blocksize)
{
    pid_t pid;
    int i;

    for (i = 0; i < pronum; i++) {
        pid = fork();  //创建子进程

        if (pid < 0) {
            perror("fork 失败");
            return -1;
        }
        else if (pid == 0) {
            // ===== 子进程执行的代码 =====
            int   offset = i * blocksize;
            //存整数的字符串
            char  str_blocksize[32];
            char  str_offset[32];

            // 将整数转为字符串（execl 只能传字符串参数）
            sprintf(str_blocksize, "%d", blocksize);
            sprintf(str_offset, "%d", offset);

            printf("[子进程 %d] 开始拷贝，偏移量=%d，块大小=%d\n",getpid(), offset, blocksize);

            //  用 execl 替换子进程映像，执行 Mod/copy 程序
            execl("./Mod/copy", "copy",
                  srcfile, destfile,
                  str_blocksize, str_offset, NULL);

            // 如果 execl 返回，说明出错了
            perror("execl 失败");
            exit(1);
        }
        // ===== 父进程继续循环创建下一个子进程 =====
    }

    // 父进程等待回收所有子进程（防止僵尸进程）
    printf("[父进程 %d] 等待所有子进程完成...\n", getpid());
    while (waitpid(-1, NULL, 0) > 0)
        ;

    return 0;
}
