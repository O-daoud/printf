/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_string_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:00 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 21:37:33 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	str_padding_spaces(t_data *data, char *str)
{
	int	len;

	len = ft_strlen(str);
	if (data->format.width > 0)
	{
		if (data->format.precision >= 0 && data->format.precision < len)
			len = data->format.precision;
	}
	return (data->format.width - len);
}

void	print_string(t_data *data, char *str)
{
	int	padding_spaces;

	if (!str)
		str = "(null)";
	padding_spaces = str_padding_spaces(data, str);
	if (data->format.minus)
	{
		if (data->format.precision >= 0)
			putnstr_in_buf(data, data->format.precision, str);
		else
			putnstr_in_buf(data, ft_strlen(str), str);
		putnchar_in_buf(data, padding_spaces, ' ');
	}
	else
	{
		putnchar_in_buf(data, padding_spaces, ' ');
		if (data->format.precision >= 0)
			putnstr_in_buf(data, data->format.precision, str);
		else
			putnstr_in_buf(data, ft_strlen(str), str);
	}
}
