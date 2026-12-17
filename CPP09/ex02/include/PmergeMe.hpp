/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lahermaciel <lahermaciel@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/22 19:05:00 by lahermaciel       #+#    #+#             */
/*   Updated: 2026/08/22 21:43:56 by lahermaciel      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <vector>
# include <deque>
# include <string>
# include <iostream>
# include <cstddef>

// ex00 burned std::map, ex01 burned std::stack.
// The subject wants TWO containers and says to write the algorithm
// separately for each rather than one generic version.

// Validation is container-independent, so it lives in one plain function.
// Only the ALGORITHM has to be written twice -- the subject's "avoid a generic
// function" line is about the sort, not about data management.
int		parseToken(std::string const& token);
double	nowMicroseconds(void);
void	printTime(std::string const& name, std::size_t count, double us);

// The subject permits function templates in headers (p.70).
template <typename T>
void	printContainer(std::string const& label, T const& container);

class PmergeMe
{
	public:
		PmergeMe(void);
		PmergeMe(PmergeMe const& other);
		~PmergeMe(void);
		PmergeMe&	operator=(PmergeMe const& other);

		// Prints the four lines the subject asks for:
		// Before, After, time with the first container, time with the second.
		void	run(int argc, char **argv);

	private:
		std::vector<int>	_vector;
		std::deque<int>		_deque;

		// Each returns the microseconds spent on parse + sort, nothing printed
		// inside the timed region.
		double	runVector(int argc, char **argv);
		double	runDeque(int argc, char **argv);

		void	sortVector(void);
		void	sortDeque(void);

		// Generic over the container, and PRIVATE. A member may already
		// name _vector and _deque, so nothing needs a getter.
		// Parsing is data management, not the algorithm, so one template is fine.
		template <typename T>
		void	parse(T& container, int argc, char **argv);
};


# include "PmergeMe.tpp"

#endif
