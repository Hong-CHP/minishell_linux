/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollar_sign_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hporta-c <hporta-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 12:17:27 by anlamber          #+#    #+#             */
/*   Updated: 2025/09/29 12:48:12 by hporta-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"

int	is_varname_format_brackets(char *str, int i)
{
	i++;
	if (!ft_isalpha(str[i]) && str[i] != '_')
		return (0);
	i++;
	while (str[i] && str[i] != '}')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	if (str[i] == '}')
		return (i);
	else
		return (0);
}

int	is_varname_format(char *str)
{
	int	i;

	i = 0;
	if (!str || !*str)
		return (0);
	if (str[i] == '{')
		return (is_varname_format_brackets(str, i) - 1);
	if (!ft_isalpha(str[i]) && str[i] != '_')
		return (0);
	i++;
	while (str[i] && str[i] != ' ' && str[i] != ',' && str[i] != '$'
		&& str[i] != '\\' && str[i] != '\'' && str[i] != '"')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (i);
		i++;
	}
	return (i);
}

void	handle_dollar_sequence(char *str, char **vars, char **vals, t_fill *ctx)
{
	int	o;

	o = 0;
	ctx->i++;
	if (str[ctx->i] == '{')
		ctx->i++;
	if (vars[ctx->k])
	{
		while (vals[ctx->k][o])
			ctx->word[ctx->j++] = vals[ctx->k][o++];
		ctx->i += ft_strlen(vars[ctx->k]);
		if (str[ctx->i] == '}')
		{
			ctx->word[ctx->j++] = '}';
			ctx->i++;
		}
		ctx->k++;
	}
	else
		ctx->word[ctx->j++] = '$';
}

char	*fill_words_with_real_vals(char *str, char **vars, char **vals, int len)
{
	t_fill	ctx;
	char	*word;

	word = malloc(sizeof(char) * (len + 1));
	if (!word)
		return (NULL);
	ctx.i = 0;
	ctx.j = 0;
	ctx.k = 0;
	ctx.word = word;
	while (ctx.j < len)
	{
		if (str[ctx.i] == '$' && str[ctx.i + 1] && str[ctx.i + 1] != '$')
			handle_dollar_sequence(str, vars, vals, &ctx);
		else
			word[ctx.j++] = str[ctx.i++];
	}
	word[ctx.j] = '\0';
	return (ctx.word);
}

char	*replace_by_real_val(t_varlist **head,
							t_parser *p, t_varvals *varvals, char *str)
{
	char	*word;
	int		t_len;

	varvals->vars = malloc(sizeof(char *) * (varvals->nb_vars + 1));
	if (!varvals->vars)
		return (NULL);
	find_dollar_sign(str, varvals->vars);
	varvals->vals = malloc(sizeof(char *) * (varvals->nb_vars + 1));
	if (!varvals->vals)
	{
		free_vars_vals(varvals->vars, varvals->vals);
		return (NULL);
	}
	t_len = get_vals_and_tot_len(str, varvals, head, p);
	word = fill_words_with_real_vals(str, varvals->vars, varvals->vals, t_len);
	if (!word)
	{
		free_vars_vals(varvals->vars, varvals->vals);
		return (NULL);
	}
	free_vars_vals(varvals->vars, varvals->vals);
	return (word);
}

// char	*replace_by_real_val(t_varlist **head, t_parser *p, int nb_v, char *str)
// {
// 	char		*word;
// 	int			t_len;
// 	char		**vars;
// 	char		**vals;
// 	t_val_ctx	ctx;

// 	vars = allocate_and_fill_vars(nb_v, str);
// 	if (!vars)
// 		return (NULL);
// 	vals = allocate_vals(nb_v, vars);
// 	if (!vals)
// 		return (NULL);
// 	ctx.head_var = head;
// 	ctx.parser = p;
// 	t_len = get_vals_and_tot_len(str, vals, vars, &ctx);
// 	word = fill_words_with_real_vals(str, vars, vals, t_len);
// 	if (!word)
// 	{
// 		free_vars_vals(vars, vals);
// 		return (NULL);
// 	}
// 	free_vars_vals(vars, vals);
// 	return (word);
// }
