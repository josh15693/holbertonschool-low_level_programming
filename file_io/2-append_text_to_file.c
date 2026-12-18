#include <fcntl.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
/**
 * append_text_to_file - appends text at the end of a file
 * @filename: name of the file to append to
 * @text_content: NULL terminated string to add at the end of the file
 *
 * Description: Does not create the file if it does not exist. If
 * text_content is NULL, nothing is added to the file.
 *
 * Return: 1 on success, -1 on failure (filename is NULL, the file does
 * not exist, or it cannot be written to)
 */
int append_text_to_file(const char *filename, char *text_content)
{
	int fd;

	if (filename == NULL)
		return (-1);

	fd = open(filename, O_APPEND | O_WRONLY);
	if (fd == -1)
		return (-1);

	if (text_content == NULL)
	{
		close(fd);
		return (1);
	}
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
