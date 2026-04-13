#include "ft_ls.h"

void	display_entries(t_list *entries, t_options *opts,
	int show_total)
{
	t_list	*cur;
	t_entry	*entry;

	if (opts->flag_l)
	{
		display_long(entries, show_total, 0);
		return ;
	}
	cur = entries;
	while (cur)
	{
		entry = (t_entry *)cur->content;
		ft_printf("%s\n", entry->name);
		cur = cur->next;
	}
}
