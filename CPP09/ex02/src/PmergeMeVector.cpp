/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMeVector.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lahermaciel <lahermaciel@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/22 23:05:00 by lahermaciel       #+#    #+#             */
/*   Updated: 2026/12/15 12:00:00 by lahermaciel      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

#include <algorithm>

// A block is a vector<int>. Invariant: its LAST element is its maximum, and
// that element is its key. block.back() is the only thing ever compared.
typedef std::vector<int>	Block;
typedef std::vector<Block>	Blocks;

static bool	keyLess(Block const& left, Block const& right)
{
	return (left.back() < right.back());
}

// The chain under construction holds pointers, not blocks: inserting in the
// middle then shifts pointers instead of deep-copying every block after it
// (C++98 has no move). The pointers only borrow -- losers, winners and the
// straggler own the blocks and are not resized while the chain exists.
typedef std::vector<Block const*>	Chain;

static bool	pointedKeyLess(Block const* left, Block const* right)
{
	return (keyLess(*left, *right));
}

// Order in which pend[1 .. count-1] go into the chain. pend[0] (b1) is free.
// Group boundaries are the Jacobsthal numbers 3, 5, 11, 21, 43 ...
// from J(n) = J(n-1) + 2 * J(n-2). Inside a group walk DOWNWARD, and clamp
// the last group to count. Indices here are 1-based b's: b3 b2 b5 b4 b11 ...
static std::vector<std::size_t>	jacobsthalOrder(std::size_t count)
{
	std::vector<std::size_t>	order;
	std::size_t					prev = 1;
	std::size_t					curr = 1;
	std::size_t					done = 1;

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

// Step 6 helper. Inserts block into chain, searching only below bound.
// Every winner sitting at or after the insertion point moves one to the right,
// so their tracked positions move with them.
static void	insertBounded(Chain& chain, std::vector<std::size_t>& winnerPos,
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
	// 1. Base case: zero or one block is already sorted.
	if (blocks.size() < 2)
		return (blocks);

	// 2. Straggler: an odd count leaves the last block without a partner.
	bool	hasStraggler = (blocks.size() % 2 != 0);
	Block	straggler;
	if (hasStraggler)
		straggler = blocks.back();

	// 3. Pair and merge: one key comparison per pair, then loser + winner
	//    concatenated. The loser now lives inside the winner's block.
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

	// 4. Recurse: the merged blocks come back ordered by key.
	merged = sortBlocks(merged);

	// 5. Split: front half of each block is the loser (b), back half the
	//    winner (a). losers[j] is the partner of winners[j] by construction.
	Blocks	losers;
	Blocks	winners;
	for (std::size_t j = 0; j < merged.size(); j++)
	{
		std::size_t	half = merged[j].size() / 2;

		losers.push_back(Block(merged[j].begin(), merged[j].begin() + half));
		winners.push_back(Block(merged[j].begin() + half, merged[j].end()));
	}

	// 6. Insert. b1 <= a1 <= every other a, so b1 goes in front for free.
	//    winnerPos[j] tracks where winners[j] currently sits in the chain.
	Chain						chain;
	std::vector<std::size_t>	winnerPos;
	chain.push_back(&losers[0]);
	for (std::size_t j = 0; j < winners.size(); j++)
	{
		chain.push_back(&winners[j]);
		winnerPos.push_back(j + 1);
	}

	// The straggler is one extra pend element with no partner: it takes its
	// Jacobsthal turn like the others, but searches the whole chain.
	std::size_t						pendCount = losers.size() + hasStraggler;
	std::vector<std::size_t> const	order = jacobsthalOrder(pendCount);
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

// The clock covers parsing AND sorting -- "both the sorting part and the data
// management part" -- but NOT the printing. Writing 3000 numbers to a terminal
// costs far more than the sort and would drown the measurement.
double	PmergeMe::runVector(int argc, char **argv)
{
	double	start = nowMicroseconds();

	parse(_vector, argc, argv);
	double	elapsed = nowMicroseconds() - start;

	printContainer("Before:", _vector);

	start = nowMicroseconds();
	sortVector();
	elapsed += nowMicroseconds() - start;
	return (elapsed);
}

// Every number becomes a block of one, so level 0 is the same shape as every
// level above it. Unwrapping reads the single element back out.
void	PmergeMe::sortVector(void)
{
	Blocks	blocks;

	for (std::size_t i = 0; i < _vector.size(); i++)
		blocks.push_back(Block(1, _vector[i]));
	blocks = sortBlocks(blocks);
	for (std::size_t i = 0; i < blocks.size(); i++)
		_vector[i] = blocks[i][0];
}
