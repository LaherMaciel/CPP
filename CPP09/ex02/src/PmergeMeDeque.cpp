/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMeDeque.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lahermaciel <lahermaciel@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/22 23:05:00 by lahermaciel       #+#    #+#             */
/*   Updated: 2026/12/15 12:00:00 by lahermaciel      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

#include <algorithm>

// Same algorithm as PmergeMeVector.cpp, written again for std::deque on
// purpose: the subject advises one implementation per container, so the
// timing compares two real implementations, not one template instantiated twice.
// A block is a deque<int>; its LAST element is its maximum and its key.
typedef std::deque<int>		Block;
typedef std::deque<Block>	Blocks;

static bool	keyLess(Block const& left, Block const& right)
{
	return (left.back() < right.back());
}

// The chain under construction holds pointers, not blocks: inserting in the
// middle then shifts pointers instead of deep-copying every block after it
// (C++98 has no move). The pointers only borrow -- losers, winners and the
// straggler own the blocks and are not resized while the chain exists.
typedef std::deque<Block const*>	Chain;

static bool	pointedKeyLess(Block const* left, Block const* right)
{
	return (keyLess(*left, *right));
}

// Jacobsthal insertion order for pend[1 .. count-1], 1-based: b3 b2 b5 b4 ...
static std::deque<std::size_t>	jacobsthalOrder(std::size_t count)
{
	std::deque<std::size_t>	order;
	std::size_t				prev = 1;
	std::size_t				curr = 1;
	std::size_t				done = 1;

	while (done < count)
	{
		std::size_t	next = curr + 2 * prev;

		prev = curr;
		curr = next;
		std::size_t	top = std::min(curr, count);
		for (std::size_t b = top; b > done; b--)
			order.push_back(b);
		done = top;
	}
	return (order);
}

static void	insertBounded(Chain& chain, std::deque<std::size_t>& winnerPos,
				Block const* block, std::size_t bound)
{
	Chain::iterator	at = std::upper_bound(chain.begin(),
						chain.begin() + bound, block, pointedKeyLess);
	std::size_t		index = at - chain.begin();

	chain.insert(at, block);
	for (std::size_t w = 0; w < winnerPos.size(); w++)
		if (winnerPos[w] >= index)
			winnerPos[w]++;
}

static Blocks	sortBlocks(Blocks const& blocks)
{
	// 1. Base case.
	if (blocks.size() < 2)
		return (blocks);

	// 2. Straggler.
	bool	hasStraggler = (blocks.size() % 2 != 0);
	Block	straggler;
	if (hasStraggler)
		straggler = blocks.back();

	// 3. Pair and merge: loser + winner in one block.
	Blocks	merged;
	for (std::size_t i = 0; i + 1 < blocks.size(); i += 2)
	{
		Block const&	first = blocks[i];
		Block const&	second = blocks[i + 1];
		bool			firstWins = keyLess(second, first);
		Block			pair = firstWins ? second : first;
		Block const&	winner = firstWins ? first : second;

		pair.insert(pair.end(), winner.begin(), winner.end());
		merged.push_back(pair);
	}

	// 4. Recurse.
	merged = sortBlocks(merged);

	// 5. Split into losers (front half) and winners (back half).
	Blocks	losers;
	Blocks	winners;
	for (std::size_t j = 0; j < merged.size(); j++)
	{
		std::size_t	half = merged[j].size() / 2;

		losers.push_back(Block(merged[j].begin(), merged[j].begin() + half));
		winners.push_back(Block(merged[j].begin() + half, merged[j].end()));
	}

	// 6. Insert: b1 free, the rest in Jacobsthal order, each bounded by its
	//    partner. The straggler searches the whole chain.
	Chain					chain;
	std::deque<std::size_t>	winnerPos;
	chain.push_back(&losers[0]);
	for (std::size_t j = 0; j < winners.size(); j++)
	{
		chain.push_back(&winners[j]);
		winnerPos.push_back(j + 1);
	}

	std::size_t						pendCount = losers.size() + hasStraggler;
	std::deque<std::size_t> const	order = jacobsthalOrder(pendCount);
	for (std::size_t k = 0; k < order.size(); k++)
	{
		std::size_t	p = order[k] - 1;

		if (p < losers.size())
			insertBounded(chain, winnerPos, &losers[p], winnerPos[p]);
		else
			insertBounded(chain, winnerPos, &straggler, chain.size());
	}

	// Each block is copied exactly once, into its final place.
	Blocks	sorted;
	for (std::size_t i = 0; i < chain.size(); i++)
		sorted.push_back(*chain[i]);
	return (sorted);
}

// Same clock rules as runVector. No "Before:" here -- it is printed once.
double	PmergeMe::runDeque(int argc, char **argv)
{
	double	start = nowMicroseconds();

	parse(_deque, argc, argv);
	sortDeque();
	return (nowMicroseconds() - start);
}

void	PmergeMe::sortDeque(void)
{
	Blocks	blocks;

	for (std::size_t i = 0; i < _deque.size(); i++)
		blocks.push_back(Block(1, _deque[i]));
	blocks = sortBlocks(blocks);
	for (std::size_t i = 0; i < blocks.size(); i++)
		_deque[i] = blocks[i][0];
}
