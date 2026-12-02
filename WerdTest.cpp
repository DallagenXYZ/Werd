/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

// Core guess functionality tests
// True case
TEST(WerdTest, exact_guess_returns_true) {
	Werd game("Secret");
	EXPECT_TRUE(game.guess("Secret"));
}

// False case
TEST(WerdTest, wrong_guess_returns_false) {
	Werd game("Secret");
	EXPECT_FALSE(game.guess("Other"));
}

// Case sensitivity test
TEST(WerdTest, guess_with_different_caps_returns_false) {
	Werd game("Secret");
	EXPECT_FALSE(game.guess("secret"));
}

// Distance tests
// Exact match case
TEST(WerdTest, distance_eq_zero_for_match) {
	Werd game("Secret");
	EXPECT_EQ(0, game.distance("Secret"));
}

// One character off case
TEST(WerdTest, distance_eq_one_for_one_off) {
	Werd game("Secret");
	EXPECT_EQ(1, game.distance("Secreu"));
}

// Guess counting tests
// Counted guesses
TEST(WerdTest, number_of_guesses_counting) {
	Werd game("Secret");
	game.guess("Others");
	game.guess("Secree");
	EXPECT_EQ(2, game.guesses());
}

// Non-counted guesses
TEST(WerdTest, guesses_of_wrong_length_not_counted) {
	Werd game("Secret");
	game.guess("Other"); // wrong length, should not be counted
	game.guess("Secree"); // correct length, should be counted
	EXPECT_EQ(1, game.guesses());
}

// No guesses made
TEST(WerdTest, no_guesses_made) {
	Werd game("Secret");
	EXPECT_EQ(0, game.guesses());
}