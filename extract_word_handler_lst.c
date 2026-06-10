/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_word_handler_lst.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hporta-c <hporta-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 12:21:03 by anlamber          #+#    #+#             */
/*   Updated: 2025/09/29 12:57:02 by hporta-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"

t_handle_qt	*new_handler_node(int start, int pos_len)
{
	t_handle_qt	*node;

	node = malloc(sizeof(t_handle_qt));
	if (!node)
		return (NULL);
	ft_memset(node, 0, sizeof(t_handle_qt));
	node->start_qt_input = start;
	node->end_qt_input = 0;
	node->start_qt_buf = pos_len;
	node->end_qt_buf = 0;
	node->dollar = 0;
	node->part = NULL;
	node->next = NULL;
	return (node);
}

void	add_handler_lst_back(t_handle_qt **handler, t_handle_qt *node)
{
	t_handle_qt	*cur;

	if (!*handler)
		*handler = node;
	else
	{
		cur = *handler;
		while (cur->next)
			cur = cur->next;
		cur->next = node;
	}
}

void	free_handler_lst(t_handle_qt **handler)
{
	t_handle_qt	*cur;
	t_handle_qt	*next;

	cur = *handler;
	while (cur)
	{
		next = cur->next;
		if (cur->part)
			free(cur->part);
		free(cur);
		cur = next;
	}
	handler = NULL;
}

char	*extract_if_single_quote(char *buf,
				t_parser *parser, int *len, t_handle_qt **handler)
{
	t_handle_qt	*node;

	node = new_handler_node(parser->pos, *len);
	if (!node)
		return (NULL);
	parser->pos++;
	while (parser->input[parser->pos]
		&& parser->input[parser->pos] != '\'')
		buf[(*len)++] = parser->input[parser->pos++];
	node->end_qt_buf = (*len) - 1;
	return (handler_end_single_quote_data(parser, node, handler, buf));
}

char	*extract_if_double_quote(char *b, t_parser *p, int *l, t_handle_qt **h)
{
	t_handle_qt	*node;

	node = new_handler_node(p->pos, *l);
	if (!node)
		return (NULL);
	p->pos++;
	while (p->input[p->pos] && p->input[p->pos] != '"')
	{
		if (p->input[p->pos] == '\\' && (p->input[p->pos + 1] == '"'
				|| p->input[p->pos + 1] == '\\' || p->input[p->pos + 1] == '$'))
		{
			p->pos++;
			b[(*l)++] = p->input[p->pos++];
		}
		else
		{
			if (p->input[p->pos] == '$')
				node->dollar++;
			b[(*l)++] = p->input[p->pos++];
		}
	}
	node->end_qt_buf = (*l) - 1;
	if (!handler_end_double_quote_data(p, node, h, b))
		return (NULL);
	return (b);
}

// void	double_quote_char(char *buf,
// 				t_parser *parser, int *len, t_handle_qt *node)
// {
// 	if (parser->input[parser->pos] == '\\'
// 		&& (parser->input[parser->pos + 1] == '"'
// 			|| parser->input[parser->pos + 1] == '\\'
// 			|| parser->input[parser->pos + 1] == '$'))
// 	{
// 		parser->pos++;
// 		buf[(*len)++] = parser->input[parser->pos++];
// 	}
// 	else
// 	{
// 		if (parser->input[parser->pos] == '$')
// 			node->dollar++;
// 		buf[(*len)++] = parser->input[parser->pos++];
// 	}
// }