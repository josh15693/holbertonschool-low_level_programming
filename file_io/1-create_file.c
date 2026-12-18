#include <fcntl.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
/**
 * create_file - creates a file and writes text to it
 * @filename: name of the file to create
 * @text_content: NULL terminated string to write to the file
 *
 * Description: Creates the file with rw------- permissions. If the file
 * already exists, it is truncated and its permissions are left unchanged.
 * If text_content is NULL, an empty file is created.
 *
 * Return: 1 on success, -1 on failure
 */
int create_file(const char *filename, char *text_content)
{
	int fd;

	if (filename == NULL)
		return (-1);

	fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, 0600);
	if (fd == -1)
		return (-1);
	if (text_content != NULL)
	{
		if (write(fd, text_content, strlen(text_content)) == -1)
		{	
			close(fd);
			return (-1);
		}
		else
		{
			close(fd);
			return (1);
		}
	}
	close(fd);
	return (1);
}
