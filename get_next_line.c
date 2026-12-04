#include "get_next_line.h"

char	*read_until_nl(int fd, char *str_nl)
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

/* '\n' dahil edilerek satir donduruluyor (42 normu geregi) */
char	*get_line(char *str_nl)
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

/* '\n' sonrasini ft_strdup ile kopyalayip eskiyi free ediyoruz */
char	*new_str_nl(char *str_nl)
{
	char	*new;
	char	*nl_pos;

	nl_pos = ft_strchr(str_nl, '\n');
	if (!nl_pos)
	{
		free(str_nl);
		return (NULL);
	}
	new = ft_strdup(nl_pos + 1);
	free(str_nl);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*str_nl = NULL;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	str_nl = read_until_nl(fd, str_nl);
	if (!str_nl || str_nl[0] == '\0')
	{
		free(str_nl);
		str_nl = NULL;
		return (NULL);
	}
	line = get_line(str_nl);
	str_nl = new_str_nl(str_nl);
	return (line);
}
