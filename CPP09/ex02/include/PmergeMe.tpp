/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.tpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lahermaciel <lahermaciel@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/22 23:05:00 by lahermaciel       #+#    #+#             */
/*   Updated: 2026/08/22 23:05:00 by lahermaciel      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_TPP
# define PMERGEME_TPP

# include "PmergeMe.hpp"

template <typename T>
void	printContainer(std::string const& label, T const& container)
{
	typename T::const_iterator	it;

	std::cout << label;
	for (it = container.begin(); it != container.end(); ++it)
		std::cout << " " << *it;
	std::cout << std::endl;
}

template <typename T>
void	PmergeMe::parse(T& container, int argc, char **argv)
{
	for (int i = 1; i < argc; i++)
		container.push_back(parseToken(argv[i]));
}

#endif
