#include <fcntl.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
	const char *file_from;
	const char *file_to;
	int fd_file_from;
	int fd_file_to;
	ssize_t bytes_read;
	ssize_t bytes_written;
	char *buf;

	if (argc != 3)
	{
		dprintf(2, "Usage: cp file_from file_to\n");
		return (97);
	}

	file_from = argv[1];
	file_to = argv[2];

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
		close(fd_file_from);
		close(fd_file_to);
		return (-1);
	}
	while ((bytes_read = read(fd_file_from, buf, 1024)) != 0)
	{
		if (bytes_read == -1)
		{
			dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
			close(fd_file_from);
			close(fd_file_to);
			free(buf);
			return (98);
		}
		if ((bytes_written = write(fd_file_to, buf, bytes_read)) == -1)
		{
			dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
			close(fd_file_from);
			close(fd_file_to);
			free(buf);
			return (99);
		}
		if (bytes_read == bytes_written)
			continue;
		else
		{
			dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
			close(fd_file_from);
			close(fd_file_to);
			free(buf);
			return (99);
		}
	}
	if (close(fd_file_from) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd_file_from);
		free(buf);
		return (100);
	}
	if (close(fd_file_to) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd_file_to);
		free(buf);
		return (100);
	}
	free(buf);
	return (0);
}
