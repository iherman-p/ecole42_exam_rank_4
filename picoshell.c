
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int    picoshell(char** cmds[])
{
	int	fd[2] = {0,0};
	int	i = 0;
	int	pid;
	int	prev_fd = 0;

	if (cmds == NULL)
		return (-1);
	while (*cmds)
	{
		if (pipe(fd) < 0)
			return -1;
		pid = fork();
		if (pid < 0)
		{
			close(fd[0]);
			close(fd[1]);
			if (prev_fd > 0)
				close(prev_fd);
			return (-1);
		}
		else if (pid == 0)
		{
			if (prev_fd != 0)
			{
				dup2(prev_fd, 0); // should probably check for errors
				close(prev_fd);
			}
			if (*(cmds + 1))
				dup2(fd[1], 1);
			close(fd[1]);
			execvp(**cmds, *cmds);
		}
		if (prev_fd > 0)
			close(prev_fd);
		prev_fd = fd[0];
		close(fd[1]);
		cmds++;
	}
	while (wait(NULL) > 0);
	return 0;
}


int main(void)
{
    char *cmd1[] = {"ls", "-l", NULL};
    char *cmd2[] = {"grep", ".c", NULL};
    char *cmd3[] = {"wc", "-l", NULL};

    char **cmds[] = {cmd1, cmd2, cmd3, NULL};

    if (picoshell(cmds) < 0)
    {
        perror("picoshell");
        return (1);
    }

    return (0);
}
