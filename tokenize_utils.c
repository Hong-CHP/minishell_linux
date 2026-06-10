/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hporta-c <hporta-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 12:27:13 by anlamber          #+#    #+#             */
/*   Updated: 2025/09/29 12:37:52 by hporta-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"

int	if_quote(char *str)
{
	int		i;
	char	ch;

	i = 0;
	while (str[i] && str[i] != '\'' && str[i] != '"')
		i++;
	if (str[i] == '\'' || str[i] == '"')
	{
		ch = str[i];
		i++;
	}
	else
		return (0);
	while (str[i] && str[i] != ch)
		i++;
	if (str[i] == ch)
		return ((int)ch);
	if (!str[i])
		return (-1);
	return (0);
}

void	free_token_list(t_token **head)
{
	t_token	*cur;
	t_token	*next;

	cur = *head;
	while (cur)
	{
		next = cur->next;
		if (cur->value)
			free(cur->value);
		free(cur);
		cur = next;
	}
	*head = NULL;
}

void	add_token(t_token **head, t_token *new_token)
{
	t_token	*current;

	if (!*head)
	{
		*head = new_token;
		return ;
	}
	current = *head;
	while (current->next)
		current = current->next;
	current->next = new_token;
}

t_cmdlist	*parse_cmd_line(t_parser *parser, t_varlist **head_var)
{
	parser->tokens = tokenize(parser, head_var);
	if (!parser->tokens)
		return (NULL);
	parser->current = parser->tokens;
	if (parser->error || invalide_syntaxe_token(parser, parser->tokens))
		return (NULL);
	return (parse_pipeline(parser, head_var));
}
