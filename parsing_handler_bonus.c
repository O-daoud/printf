/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_handler_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:00 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 21:37:28 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static void	parse_flag(t_data *data)
{
	while (in(data->constants.flags, data->str[data->str_index]))
	{
		if (data->str[data->str_index] == '0')
			data->format.zero = 1;
		else if (data->str[data->str_index] == ' ')
			data->format.space = 1;
		else if (data->str[data->str_index] == '+')
			data->format.plus = 1;
		else if (data->str[data->str_index] == '-')
			data->format.minus = 1;
		else if (data->str[data->str_index] == '#')
			data->format.hash = 1;
		data->str_index++;
	}
}

static void	parse_precision_width(t_data *data, int *value)
{
	if (data->str[data->str_index] == '*')
	{
		*value = va_arg(data->ap, int);
		data->str_index++;
		return ;
	}
	*value = my_atoi(data->str, &data->str_index);
}

int	parse_format(t_data *data)
{
	ft_memset(&data->format, 0, sizeof(data->format));
	data->format.precision = -1;
	parse_flag(data);
	parse_precision_width(data, &data->format.width);
	if (data->str[data->str_index] == '.' && data->str[++data->str_index])
		parse_precision_width(data, &data->format.precision);
	if (!in(data->constants.specifiers, data->str[data->str_index]))
		return (-1);
	else
	{
		data->format.specifier = data->str[data->str_index];
		if (in("idu", data->format.specifier))
			data->format.base = 10;
		else if (in("xXp", data->format.specifier))
		{
			data->format.base = 16;
			if ('X' == data->format.specifier)
				data->format.is_upper = 1;
		}
	}
	return (1);
}
