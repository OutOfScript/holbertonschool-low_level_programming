#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include "main.h"

#define BUF_SIZE 1024

/**
 * close_fd - closes a file descriptor and exits on failure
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
 * read_error - prints the read error, closes both files and exits with 98
 * @name: name of the file that can't be read
 * @fd_from: file descriptor of the source file
 * @fd_to: file descriptor of the destination file, or -1 if not open
 */
void read_error(char *name, int fd_from, int fd_to)
{
	dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", name);
	if (fd_from != -1)
		close_fd(fd_from);
	if (fd_to != -1)
		close_fd(fd_to);
	exit(98);
}

/**
 * write_error - prints the write error, closes both files and exits with 99
 * @name: name of the file that can't be written
 * @fd_from: file descriptor of the source file
 * @fd_to: file descriptor of the destination file, or -1 if not open
 */
void write_error(char *name, int fd_from, int fd_to)
{
	dprintf(STDERR_FILENO, "Error: Can't write to %s\n", name);
	if (fd_from != -1)
		close_fd(fd_from);
	if (fd_to != -1)
		close_fd(fd_to);
	exit(99);
}

/**
 * main - copies the content of a file to another file
 * @argc: number of arguments
 * @argv: array of arguments
 *
 * Return: 0 on success, exits with 97, 98, 99 or 100 on failure
 */
int main(int argc, char *argv[])
{
	int fd_from, fd_to;
	ssize_t r, w;
	char buf[BUF_SIZE];

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}

	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
		read_error(argv[1], -1, -1);

	fd_to = open(argv[2], O_CREAT | O_WRONLY | O_TRUNC, 0664);
	if (fd_to == -1)
		write_error(argv[2], fd_from, -1);

	while ((r = read(fd_from, buf, BUF_SIZE)) > 0)
	{
		w = write(fd_to, buf, r);
		if (w == -1 || w != r)
			write_error(argv[2], fd_from, fd_to);
	}
	if (r == -1)
		read_error(argv[1], fd_from, fd_to);

	close_fd(fd_from);
	close_fd(fd_to);
	return (0);
}
