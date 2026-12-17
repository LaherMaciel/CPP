/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lahermaciel <lahermaciel@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/10 16:26:33 by lahermaciel       #+#    #+#             */
/*   Updated: 2026/07/10 16:59:00 by lahermaciel      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include "Intern.hpp"
#include <cstdlib>
#include <ctime>

int main()
{
	std::srand(std::time(NULL));
	Intern		someRandomIntern;
	Bureaucrat	boss("Boss", 1);
	std::string	names[4] = {"shrubbery creation", "robotomy request",
		"presidential pardon", "coffee form"};
	AForm*		form;

	for (int i = 0; i < 4; i++)
	{
		form = someRandomIntern.makeForm(names[i], "Bender");
		if (form)
		{
			boss.signForm(*form);
			boss.executeForm(*form);
			delete form;
		}
		std::cout << std::endl;
	}
	return (0);
}