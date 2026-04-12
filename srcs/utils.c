#include "ft_ls.h"

char	*path_join(char *dir, char *name)
{
	char	*tmp;
	char	*path;

	tmp = ft_strjoin(dir, "/");
	path = ft_strjoin(tmp, name);
	return (path);
}

void	print_error(char *path, char *context)
{
	ft_putstr_fd("ft_ls: ", 2);
	ft_putstr_fd(context, 2);
	ft_putstr_fd(" '", 2);
	ft_putstr_fd(path, 2);
	ft_putstr_fd("': ", 2);
	ft_putstr_fd(strerror(errno), 2);
	ft_putstr_fd("\n", 2);
}

int	num_len(long n)
{
	int	len;

	len = 0;
	if (n <= 0)
		len = 1;
	while (n)
	{
		n /= 10;
		len++;
	}
	return (len);
}

static int	ft_ltoa_len(long n)
{
	int	len;

	len = 0;
	if (n <= 0)
		len = 1;
	while (n)
	{
		n /= 10;
		len++;
	}
	return (len);
}

char	*ft_ltoa(long n)
{
	char	*str;
	int		len;

	len = ft_ltoa_len(n);
	str = ft_malloc(len + 1);
	if (!str)
		return (NULL);
	str[len] = '\0';
	if (n == 0)
		str[0] = '0';
	if (n < 0)
	{
		str[0] = '-';
		n = -n;
	}
	while (n > 0)
	{
		str[--len] = (n % 10) + '0';
		n /= 10;
	}
	return (str);
}

void	print_padded(char *str, int width, int left_align)
{
	int	len;
	int	pad;

	len = ft_strlen(str);
	pad = width - len;
	if (pad < 0)
		pad = 0;
	if (!left_align)
		while (pad-- > 0)
			write(1, " ", 1);
	ft_putstr_fd(str, 1);
	if (left_align)
		while (pad-- > 0)
			write(1, " ", 1);
}
