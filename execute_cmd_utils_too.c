/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_cmd_utils_too.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hporta-c <hporta-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 12:29:19 by anlamber          #+#    #+#             */
/*   Updated: 2025/09/29 12:39:03 by hporta-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"

// void	update_exit_status(int status, t_parser *parser)
// {
// 	if (WIFEXITED(status))
// 		*parser->g_exit_status = WEXITSTATUS(status);
// 	else if (WIFSIGNALED(status))
// 	{
// 		*parser->g_exit_status = 128 + WTERMSIG(status);
// 		if (*parser->g_exit_status == 130)
// 			ft_putchar_fd('\n', 1);
// 		if (*parser->g_exit_status == 131)
// 			ft_putstr_fd("Quit(core dumped)\n", 1);
// 	}
// 	else
// 		*parser->g_exit_status = 1;
// }

// t_cmdlist	*parse_cmd_line(t_parser *parser, t_varlist **head_var)
// {
// 	parser->tokens = tokenize(parser, head_var);
// 	if (!parser->tokens)
// 		return (NULL);
// 	parser->current = parser->tokens;
// 	if (parser->error || invalide_syntaxe_token(parser, parser->tokens))
// 		return (NULL);
// 	return (parse_pipeline(parser, head_var));
// }

// char	*extract_if_double_quote(char *buf,
// 			t_parser *parser, int *len, t_handle_qt **handler)
// {
// 	t_handle_qt	*node;

// 	node = new_handler_node(parser->pos, *len);
// 	if (!node)
// 		return (NULL);
// 	parser->pos++;
// 	while (parser->input[parser->pos] && parser->input[parser->pos] != '"')
// 		double_quote_char(buf, parser, len, node);
// 	node->end_qt_buf = (*len) - 1;
// 	if (!handler_end_double_quote_data(parser, node, handler, buf))
// 		return (NULL);
// 	return (buf);
// }
