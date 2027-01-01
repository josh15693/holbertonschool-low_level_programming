#include <fcntl.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

/**
 * close_fds - closes one or two file descriptors
 * @fd1: first fd, or -1 to skip
 * @fd2: second fd, or -1 to skip
 */
void close_fds(int fd1, int fd2, char *buf)
{
	free(buf);
	if (fd1 >= 0 && close(fd1) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd1);
		exit(100);
	}
	if (fd2 >= 0 && close(fd2) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd2);
		exit(100);
	}
}
/**
 * main - copies the content of one file to another
 * @argc: number of command line arguments
 * @argv: array of command line arguments
 *
 * Return: 0 on success, 97 on wrong argument count, 98 if file_from can't
 * be read, 99 if file_to can't be written, 100 if a close fails
 */
int main(int argc, char *argv[])
{
	const char *file_from = argv[1];
	const char *file_to = argv[2];
	int fd_file_from = -1;
	int fd_file_to = -1;
	ssize_t bytes_read;
	ssize_t bytes_written;
	char *buf = NULL;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		return (97);
	}
	fd_file_from = open(file_from, O_RDONLY);
	if (fd_file_from == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
		return (98);
	}
	fd_file_to = open(file_to, O_TRUNC | O_WRONLY | O_CREAT, 0664);
	if (fd_file_to == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
		close(fd_file_from);
		return (99);
	}
	buf = malloc(1024);
	if (buf == NULL)
	{
		close_fds(fd_file_from, fd_file_to, buf);
		return (-1);
	}
	while ((bytes_read = read(fd_file_from, buf, 1024)) != 0)
	{
		if (bytes_read == -1)
		{
			dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
			close_fds(fd_file_from, fd_file_to, buf);
			return (98);
		}
		if (((bytes_written = write(fd_file_to, buf, bytes_read)) == -1) || bytes_read != bytes_written)
		{
			dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
			close_fds(fd_file_from, fd_file_to, buf);
			return (99);
		}
	}
	if (close(fd_file_from) == -1)
	{
		close_fds(fd_file_from, -1, buf);
		return (100);
	}
	if (close(fd_file_to) == -1)
	{
		close_fds(-1, fd_file_to, buf);
		return (100);
	}
	free(buf);
	return (0);
}
