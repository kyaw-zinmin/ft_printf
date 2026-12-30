/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_convert.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 15:00:57 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/30 17:21:29 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static void	ft_write_c(t_state *state, char c)
{
	state->count += write(1, &c, 1);
}

//	Even if there is nothing in `s`, change it to "(null)" and write.
static void	ft_write_s(t_state *state, char *s)
{
	int		slen;
	char	*str;

	str = s;
	if (!str)
		str = "(null)";
	slen = ft_strlen(str);
	while (slen--)
		state->count += write(1, str++, 1);
}

static void	ft_parse_n(t_state *state)
{
	if (ft_chrstr(*state->f, "diu"))
	{
		state->base = 10;
		ft_write_b10(state);
	}
	else if (ft_chrstr(*state->f, "pxX"))
	{
		state->base = 16;
		if (*state->f == 'X')
			state->x_is_upper = 1;
		ft_write_b16(state);
		state->x_is_upper = 0;
	}
}

void	ft_convert(t_state *state)
{
	if (!ft_chrstr(*state->f, SPECIFIER))
		return ;
	else
	{
		if (*state->f == '%')
			state->count += write(1, state->f, 1);
		else if (*state->f == 'c')
			ft_write_c(state, (char)va_arg(state->arg, int));
		else if (*state->f == 's')
			ft_write_s(state, va_arg(state->arg, char *));
		else
			ft_parse_n(state);
	}
}
