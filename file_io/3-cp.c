#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUF_SIZE 1024

/**
 * close_fd - closes a file descriptor, exits with 100 on failure
 * @fd: the file descriptor to close
 */
void close_fd(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * copy_content - copies from one fd to another, 1024 bytes at a time
 * @from: the source file descriptor
 * @to: the destination file descriptor
 * @argv: the program arguments (for the file names in errors)
 */
void copy_content(int from, int to, char **argv)
{
	ssize_t r, w;
	char buf[BUF_SIZE];

	while ((r = read(from, buf, BUF_SIZE)) > 0)
	{
		w = write(to, buf, r);
		if (w != r)
		{
			dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
			close_fd(from);
			close_fd(to);
			exit(99);
		}
	}
	if (r == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
		close_fd(from);
		close_fd(to);
		exit(98);
	}
}

/**
 * main - copies the content of a file to another file
 * @argc: the number of arguments
 * @argv: the arguments
 *
 * Return: 0 on success
 */
int main(int argc, char **argv)
{
	int from, to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}
	from = open(argv[1], O_RDONLY);
	if (from == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}
	to = open(argv[2], O_CREAT | O_WRONLY | O_TRUNC, 0664);
	if (to == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
		close_fd(from);
		exit(99);
	}
	copy_content(from, to, argv);
	close_fd(from);
	close_fd(to);
	return (0);
}
