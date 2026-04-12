#include "ft_ls.h"

#define SIX_MONTHS 15778800

char	*format_time(time_t mtime)
{
	char	*ct;
	char	*result;
	time_t	now;
	long	diff;

	now = time(NULL);
	ct = ctime(&mtime);
	if (!ct)
		return (ft_strdup("            "));
	result = ft_malloc(13);
	if (!result)
		return (NULL);
	ft_memcpy(result, ct + 4, 7);
	diff = now - mtime;
	if (diff > SIX_MONTHS || diff < 0)
	{
		result[7] = ' ';
		ft_memcpy(result + 8, ct + 20, 4);
	}
	else
		ft_memcpy(result + 7, ct + 11, 5);
	result[12] = '\0';
	return (result);
}
