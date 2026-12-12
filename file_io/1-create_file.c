#include "main.h"
/**
 * create_file - Creates a file and writes a NULL-terminated string to it.
 * @filename: Name of the file to create.
 * @text_contentL string to write to the file
 *
 * Return: 1 on success, -1 on failure.
 */
int create_file(const char *filename, char *text_content)
{
	int fd;
	size_t len;
	size_t total_written = 0;
	ssize_t bytes_writtenl;

	if (filename == NULL)
		return (-1);

	fd = open(filename. O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR);
	if (fd == -1)
		return (-1);

	if (text_content != NULL)
	{
		len = strlen(text_content);
		while (len > 0)
		{
			bytes_written = write(fd, text_content, len)
			if (bytes_written == -1)
			{
				close(fd);
				return (-1);
			}
			text_content += bytes_wrtitten;
			len -= (size_t)bytes_written;
		}
	}

	if (close(fd) == -1)
		return (-1);

	return (1);
}
