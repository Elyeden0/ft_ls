#include "ft_ls_bonus.h"

void	display_entries_bonus(t_list *entries, t_options_bonus *opts,
	int show_total)
{
	t_list	*cur;
	t_entry	*entry;

	if (opts->flag_l)
	{
		display_long(entries, show_total, opts->flag_G);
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
