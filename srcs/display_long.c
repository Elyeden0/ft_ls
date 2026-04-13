#include "ft_ls.h"

static void	print_total(t_list *entries)
{
	t_list	*cur;
	t_entry	*entry;
	long	total;
	char	*str;

	total = 0;
	cur = entries;
	while (cur)
	{
		entry = (t_entry *)cur->content;
		total += entry->st.st_blocks;
		cur = cur->next;
	}
	str = ft_ltoa(total / 2);
	ft_printf("total %s\n", str);
}

static void	print_size(t_entry *e, t_format *fmt)
{
	char	*str;

	if (S_ISCHR(e->st.st_mode) || S_ISBLK(e->st.st_mode))
	{
		str = ft_ltoa(major(e->st.st_rdev));
		print_padded(str, fmt->size_width
			- num_len(minor(e->st.st_rdev)) - 2, 0);
		ft_printf(", ");
		str = ft_ltoa(minor(e->st.st_rdev));
		print_padded(str, num_len(minor(e->st.st_rdev)), 0);
	}
	else
	{
		str = ft_ltoa((long)e->st.st_size);
		print_padded(str, fmt->size_width, 0);
	}
}

static void	print_meta(t_entry *e, t_format *fmt, int hide_group)
{
	char	perm[11];
	char	*nlink;

	get_permissions(e->st.st_mode, perm);
	ft_printf("%s ", perm);
	nlink = ft_ltoa((long)e->st.st_nlink);
	print_padded(nlink, fmt->nlink_width, 0);
	ft_printf(" ");
	print_padded(e->owner, fmt->owner_width, 1);
	if (!hide_group)
	{
		ft_printf(" ");
		print_padded(e->group, fmt->group_width, 1);
	}
	ft_printf(" ");
}

static void	print_entry_long(t_entry *e, t_format *fmt, int hide_group)
{
	char	*timestr;

	print_meta(e, fmt, hide_group);
	print_size(e, fmt);
	timestr = format_time(e->st.st_mtime);
	ft_printf(" %s %s", timestr, e->name);
	if (e->link_target)
		ft_printf(" -> %s", e->link_target);
	ft_printf("\n");
}

void	display_long(t_list *entries, int show_total, int hide_group)
{
	t_format	fmt;
	t_list		*cur;

	if (!entries)
	{
		if (show_total)
			ft_printf("total 0\n");
		return ;
	}
	if (show_total)
		print_total(entries);
	fmt = compute_format(entries);
	cur = entries;
	while (cur)
	{
		print_entry_long((t_entry *)cur->content, &fmt, hide_group);
		cur = cur->next;
	}
}
