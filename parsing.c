/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anlamber <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 12:23:00 by anlamber          #+#    #+#             */
/*   Updated: 2025/09/25 12:23:02 by anlamber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"

t_command	*tokenize_cmd(t_parser *parser, t_cmdlist *node)
{
	while (parser->current && is_cmd_token(parser->current->type))
	{
		if (parser->current->type == TOKEN_WORD)
		{
			if (handle_word(parser,
					node->command->args, &(node->command->argc)) != 0)
				return (NULL);
			node->command->cmd = parser->input;
		}
		else
		{
			if (process_token(parser, node))
				return (NULL);
		}
		parser->current = parser->current->next;
	}
	node->command->args[node->command->argc] = NULL;
	return (node->command);
}

t_command	*create_init_cmd(t_cmdlist *node)
{
	node->command = (t_command *)malloc(sizeof(t_command));
	if (!node->command)
	{
		free(node);
		return (NULL);
	}
	ft_memset(node->command, 0, sizeof(t_command));
	node->command->cmd = NULL;
	node->command->args = malloc(sizeof(char *) * 256);
	if (!node->command->args)
	{
		free(node->command);
		return (NULL);
	}
	node->command->argc = 0;
	node->command->infile = NULL;
	node->command->invalid_in = 0;
	node->command->outfile = NULL;
	node->command->here_doc = 0;
	node->command->limiter = NULL;
	return (node->command);
}

void	free_single_cmd_node(t_cmdlist *node)
{
	int	i;

	if (!node || !node->command)
		return ;
	i = 0;
	while (i < node->command->argc)
		free(node->command->args[i++]);
	free(node->command->args);
	free(node->command);
	free(node);
}

t_cmdlist	*parse_simple_cmd(t_parser *parser, t_varlist **head_var)
{
	t_cmdlist	*node;

	node = malloc(sizeof(*node));
	if (!node)
		return (NULL);
	ft_memset(node, 0, sizeof(*node));
	create_init_cmd(node);
	if (head_var && *head_var)
		node->var_list = *head_var;
	else
		node->var_list = NULL;
	if (!tokenize_cmd(parser, node))
	{
		free_single_cmd_node(node);
		return (NULL);
	}
	node->next = NULL;
	return (node);
}

t_cmdlist	*parse_pipeline(t_parser *parser, t_varlist **head_var)
{
	t_cmdlist	*head;
	t_cmdlist	*cmd_node;

	head = NULL;
	while (parser->current && parser->current->type != TOKEN_EOF)
	{
		cmd_node = parse_simple_cmd(parser, head_var);
		if (!cmd_node)
		{
			return (NULL);
		}
		add_cmdlist_back(&head, cmd_node);
		if (parser->current && parser->current->type == TOKEN_PIPE)
			parser->current = parser->current->next;
		else
			break ;
	}
	return (head);
}
