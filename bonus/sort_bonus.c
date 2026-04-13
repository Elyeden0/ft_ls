#include "ft_ls_bonus.h"

static int	cmp_alpha(t_entry *a, t_entry *b)
{
	return (ft_strcmp(a->name, b->name));
}

static int	cmp_time(t_entry *a, t_entry *b)
{
	if (b->st.st_mtime > a->st.st_mtime)
		return (1);
	if (b->st.st_mtime < a->st.st_mtime)
		return (-1);
	if (b->st.st_mtim.tv_nsec > a->st.st_mtim.tv_nsec)
		return (1);
	if (b->st.st_mtim.tv_nsec < a->st.st_mtim.tv_nsec)
		return (-1);
	return (cmp_alpha(a, b));
}

static int	cmp_size(t_entry *a, t_entry *b)
{
	if (b->st.st_size > a->st.st_size)
		return (1);
	if (b->st.st_size < a->st.st_size)
		return (-1);
	return (cmp_alpha(a, b));
}

static t_list	*split_list(t_list *head)
{
	t_list	*slow;
	t_list	*fast;
	t_list	*mid;

	if (!head || !head->next)
		return (NULL);
	slow = head;
	fast = head->next;
	while (fast && fast->next)
	{
		slow = slow->next;
		fast = fast->next->next;
	}
	mid = slow->next;
	slow->next = NULL;
	return (mid);
}

static t_list	*merge(t_list *a, t_list *b, t_cmp cmp, int rev)
{
	t_list	dummy;
	t_list	*tail;
	int		v;

	tail = &dummy;
	dummy.next = NULL;
	while (a && b)
	{
		v = cmp(a->content, b->content);
		if (rev)
			v = -v;
		if (v <= 0)
		{
			tail->next = a;
			a = a->next;
		}
		else
		{
			tail->next = b;
			b = b->next;
		}
		tail = tail->next;
	}
	if (a)
		tail->next = a;
	else
		tail->next = b;
	return (dummy.next);
}

static t_list	*merge_sort(t_list *lst, t_cmp cmp, int rev)
{
	t_list	*second;

	if (!lst || !lst->next)
		return (lst);
	second = split_list(lst);
	lst = merge_sort(lst, cmp, rev);
	second = merge_sort(second, cmp, rev);
	return (merge(lst, second, cmp, rev));
}

t_list	*sort_entries_bonus(t_list *entries, t_options_bonus *opts)
{
	t_cmp	cmp;

	cmp = cmp_alpha;
	if (opts->flag_t)
		cmp = cmp_time;
	if (opts->flag_S)
		cmp = cmp_size;
	return (merge_sort(entries, cmp, opts->flag_r));
}
