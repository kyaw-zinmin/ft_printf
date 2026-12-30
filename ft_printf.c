/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 14:53:28 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/30 17:21:23 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_strlen(char *s)
{
	int	i;

	if (!s || !*s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

int	ft_chrstr(char c, char *s)
{
	char	*str;

	str = s;
	if (!str || !*str)
		return (0);
	while (*str)
	{
		if (*str == c)
			return (1);
		++str;
	}
	return (0);
}

static void	init_state(t_state *state, const char *f)
{
	state->f = f;
	state->base = 0;
	state->x_is_upper = 0;
	state->count = 0;
}

int	ft_printf(const char *f, ...)
{
	t_state	state;

	va_start(state.arg, f);
	init_state(&state, f);
	while (*state.f)
	{
		if (*state.f == '%' && *(state.f + 1))
		{
			++state.f;
			ft_convert(&state);
		}
		else
			state.count += write(1, state.f, 1);
		++state.f;
	}
	va_end(state.arg);
	return (state.count);
}
