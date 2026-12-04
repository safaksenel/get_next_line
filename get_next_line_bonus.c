#include "get_next_line_bonus.h"

static char	*read_until_nl(int fd, char *str_nl)
{
	char	*buffer;
	int		count;

	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	count = 1;
	while (!ft_strchr(str_nl, '\n') && count > 0)
	{
		count = read(fd, buffer, BUFFER_SIZE);
		if (count == -1)
		{
			free(buffer);
			free(str_nl);
			return (NULL);
		}
		if (count == 0)
			break ;
		buffer[count] = '\0';
		str_nl = ft_strjoin(str_nl, buffer);
		if (!str_nl)
		{
			free(buffer);
			return (NULL);
		}
	}
	free(buffer);
	return (str_nl);
}

static char	*extract_line(char *str_nl)
{
	int		i;
	char	*str;

	i = 0;
	while (str_nl[i] != '\n' && str_nl[i] != '\0')
		i++;
	if (str_nl[i] == '\n')
		i++;
	str = malloc(i + 1);
	if (!str)
		return (NULL);
	i = 0;
	while (str_nl[i] != '\n' && str_nl[i] != '\0')
	{
		str[i] = str_nl[i];
		i++;
	}
	if (str_nl[i] == '\n')
	{
		str[i] = '\n';
		i++;
	}
	str[i] = '\0';
	return (str);
}

static char	*save_remainder(char *str_nl)
{
	char	*remainder;
	char	*nl_pos;

	nl_pos = ft_strchr(str_nl, '\n');
	if (!nl_pos)
	{
		free(str_nl);
		return (NULL);
	}
	remainder = ft_strdup(nl_pos + 1);
	free(str_nl);
	return (remainder);
}

char	*get_next_line(int fd)
{
	static char	*str_nl[FD_MAX];
	char		*line;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	str_nl[fd] = read_until_nl(fd, str_nl[fd]);
	if (!str_nl[fd] || str_nl[fd][0] == '\0')
	{
		free(str_nl[fd]);
		str_nl[fd] = NULL;
		return (NULL);
	}
	line = extract_line(str_nl[fd]);
	str_nl[fd] = save_remainder(str_nl[fd]);
	return (line);
}
