#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <pwd.h>
#include <limits.h>

// 命令行参数的最大数量
#define MAX_ARGS 64

// 命令行最大长度
#define MAX_CMD_LEN 1024
//提取路径的最后一个文件名
#define skip_cwd(p) do {p+=strlen(p)-1;while(*p!='/'&& p!= cwd)p--;}while(0)
/*
 * 打印命令行提示符
 * 格式：
 * [用户名@主机名 当前路径]$
 */
void print_prompt()
{
    char hostname[HOST_NAME_MAX + 1];
    char cwd[PATH_MAX];
    char *username;

    // 获取用户名
    username = getenv("USER");
    if (username == NULL)
    {
        username = (char*)"unknown";
    }

    // 获取主机名
    if (gethostname(hostname, sizeof(hostname)) != 0)
    {
        strcpy(hostname, "unknown");
    }

    // 获取当前工作目录
    if (getcwd(cwd, sizeof(cwd)) == NULL)
    {
        strcpy(cwd, "unknown");
    }
    char* p=cwd;
    skip_cwd(p);
    if(*p=='/'&&p!=cwd)
      p++;
    printf("[%s@%s %s]$ ", username, hostname, p);

    // 保证提示符立即显示
    fflush(stdout);
}

/*
 * 读取命令行
 *
 * 返回值：
 * 0  -> 正常读取
 * -1 -> 出错或者遇到 EOF
 */
int get_command(char *cmd, int size)
{
    if (fgets(cmd, size, stdin) == NULL)
    {
        return -1;
    }

    // 去掉 fgets 读取到的换行符
    cmd[strcspn(cmd, "\n")] = '\0';

    return 0;
}

/*
 * 将命令行字符串分割成 argv 参数表
 *
 * 例如：
 * "ls -l -a"
 *
 * 分割后：
 * argv[0] = "ls"
 * argv[1] = "-l"
 * argv[2] = "-a"
 * argv[3] = NULL
 *
 * execvp() 就需要这样的参数表
 */
int parse_command(char *cmd, char *argv[])
{
    int argc = 0;

    // 使用空格、Tab 作为分隔符
    char *token = strtok(cmd, " \t");

    while (token != NULL && argc < MAX_ARGS - 1)
    {
        argv[argc++] = token;

        token = strtok(NULL, " \t");
    }

    // execvp 要求 argv 最后一个元素必须是 NULL
    argv[argc] = NULL;

    return argc;
}

/*
 * 处理内建命令
 *
 * 返回：
 * 1 -> 是内建命令，并且已经处理
 * 0 -> 不是内建命令
 */
int handle_builtin(char *argv[])
{
    if (argv[0] == NULL)
    {
        return 1;
    }

    /*
     * 内建命令 pwd
     */
    if (strcmp(argv[0], "pwd") == 0)
    {
        char cwd[PATH_MAX];

        if (getcwd(cwd, sizeof(cwd)) == NULL)
        {
            perror("getcwd");
            return 1;
        }

        printf("%s\n", cwd);

        return 1;
    }

    /*
     * 内建命令 cd
     *
     * 这里顺便实现一下，帮助你理解：
     * cd 必须由 shell 自己执行，
     * 不能放到子进程里。
     */
    if (strcmp(argv[0], "cd") == 0)
    {
        if (argv[1] == NULL)
        {
            /*
             * 没有参数时进入 HOME 目录
             */
            char *home = getenv("HOME");

            if (home == NULL)
            {
                fprintf(stderr, "cd: HOME not set\n");
            }
            else if (chdir(home) != 0)
            {
                perror("cd");
            }
        }
        else
        {
            if (chdir(argv[1]) != 0)
            {
                perror("cd");
            }
        }

        return 1;
    }

    /*
     * exit 退出 shell
     */
    if (strcmp(argv[0], "exit") == 0)
    {
        exit(0);
    }

    return 0;
}

/*
 * 执行外部命令
 *
 * fork 创建子进程
 * 子进程调用 execvp
 * 父进程调用 waitpid 等待子进程结束
 */
void execute_command(char *argv[])
{
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return;
    }

    /*
     * 子进程
     */
    if (pid == 0)
    {
        /*
         * execvp：
         * argv[0] 作为程序名
         * argv 作为参数表
         */
        execvp(argv[0], argv);

        /*
         * 如果 execvp 执行成功，
         * 后面的代码永远不会执行。
         *
         * 如果执行到这里，说明 execvp 失败。
         */
        perror("execvp");

        // 子进程执行失败后退出
        exit(1);
    }

    /*
     * 父进程
     */
    else
    {
        int status;

        if (waitpid(pid, &status, 0) < 0)
        {
            perror("waitpid");
        }
    }
}

int main()
{
    char cmd[MAX_CMD_LEN];
    char *argv[MAX_ARGS];

    while (1)
    {
        /*
         * 1. 打印提示符
         */
        print_prompt();

        /*
         * 2. 获取命令行
         */
        if (get_command(cmd, sizeof(cmd)) != 0)
        {
            /*
             * Ctrl + D
             * 会导致 fgets 返回 NULL
             */
            printf("\n");
            break;
        }

        /*
         * 空命令直接继续
         */
       // if (strlen(cmd) == 0)
       // {
       //     continue;
       // }

        /*
         * 3. 分割命令行
         */
        int argc = parse_command(cmd, argv);

        if (argc == 0)
        {
            continue;
        }

        /*
         * 4. 处理内建命令
         *
         * pwd / cd / exit
         */
        if (handle_builtin(argv))
        {
            continue;
        }

        /*
         * 5. 外部命令：
         * fork + execvp + waitpid
         */
        execute_command(argv);
    }



}
