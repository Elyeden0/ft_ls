#include "ft_ls.h"

static void	update_max(int *current, int value)
{
	if (value > *current)
		*current = value;
}

static int	get_size_width(t_entry *e)
{
	if (S_ISCHR(e->st.st_mode) || S_ISBLK(e->st.st_mode))
		return (num_len(major(e->st.st_rdev))
			+ num_len(minor(e->st.st_rdev)) + 2);
	return (num_len((long)e->st.st_size));
}

t_format	compute_format(t_list *entries)
{
	t_format	fmt;
	t_list		*cur;
	t_entry		*e;

	ft_bzero(&fmt, sizeof(t_format));
	cur = entries;
	while (cur)
	{
		e = (t_entry *)cur->content;
		update_max(&fmt.nlink_width, num_len((long)e->st.st_nlink));
		update_max(&fmt.owner_width, (int)ft_strlen(e->owner));
		update_max(&fmt.group_width, (int)ft_strlen(e->group));
		update_max(&fmt.size_width, get_size_width(e));
		cur = cur->next;
	}
	return (fmt);
}
