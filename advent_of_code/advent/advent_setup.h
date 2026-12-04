#pragma once

#include "advent_testcase_setup.h"
#include "advent_test_inputs.h"
#include "advent_headers.h"
#include "advent_solutions.h"

static const verification_test tests[] =
{
	TESTCASE(testcase_one_a, 186276),
	TESTCASE(testcase_one_b, 193050),
	DAY(one,DAY_01_1_SOLUTION,DAY_01_2_SOLUTION),
	TESTCASE_WITH_ARG(testcase_two_a, "roygbv", 11),
	TESTCASE_WITH_ARG(testcase_two_a, "vbgyor", 30),
	TESTCASE_WITH_ARG(testcase_two_a, "vvvvvv", 35),
	TESTCASE_WITH_ARG(testcase_two_b, "vrvbvg", 33),
	TESTCASE_WITH_ARG(testcase_two_b, "rvvvbg", 33),
	TESTCASE_WITH_ARG(testcase_two_b, "groovyyoyo", 55),
	TESTCASE_WITH_ARG(testcase_two_b, "roygbvroygbvroygbv", 103),
	DAY(two,DAY_02_1_SOLUTION,DAY_02_2_SOLUTION),
	TESTCASE_WITH_ARG(testcase_three_a, TEST_THREE_A, 1),
	TESTCASE_WITH_ARG(testcase_three_a, TEST_THREE_B, 1),
	TESTCASE_WITH_ARG(testcase_three_a, TEST_THREE_C, 1),
	TESTCASE_WITH_ARG(testcase_three_a, TEST_THREE_D, 1),
	TESTCASE_WITH_ARG(testcase_three_a, TEST_THREE_E, 2),
	TESTCASE_WITH_ARG(testcase_three_a, TEST_THREE_F, 2),
	TESTCASE_WITH_ARG(testcase_three_a, TEST_THREE_G, 2),
	TESTCASE_WITH_ARG(testcase_three_a, TEST_THREE_H, 2),
	TESTCASE_WITH_ARG(testcase_three_a, TEST_THREE_I, 5),
	TESTCASE_WITH_ARG(testcase_three_a, TEST_THREE_J, 30),
	TESTCASE_WITH_ARG(testcase_three_b, TEST_THREE_K, 1),
	TESTCASE_WITH_ARG(testcase_three_b, TEST_THREE_L, 1),
	TESTCASE_WITH_ARG(testcase_three_b, TEST_THREE_M, 1),
	TESTCASE_WITH_ARG(testcase_three_b, TEST_THREE_N, 1),
	TESTCASE_WITH_ARG(testcase_three_b, TEST_THREE_O, 6),
	TESTCASE_WITH_ARG(testcase_three_b, TEST_THREE_P, 6),
	TESTCASE_WITH_ARG(testcase_three_b, TEST_THREE_Q, 5),
	TESTCASE_WITH_ARG(testcase_three_b, TEST_THREE_R, 196),
	DAY(three,DAY_03_1_SOLUTION,DAY_03_2_SOLUTION),
	TESTCASE_WITH_ARG(testcase_four_a, "b?r", 3),
	TESTCASE_WITH_ARG(testcase_four_a, TEST_FOUR_A, 3),
	TESTCASE_WITH_ARG(testcase_four_a, TEST_FOUR_B, 2),
	TESTCASE_WITH_ARG(testcase_four_a, TEST_FOUR_C, 5),
	TESTCASE_WITH_ARG(testcase_four_a, TEST_FOUR_D, 4),
	TESTCASE_WITH_ARG(testcase_four_a, TEST_FOUR_E, 1),
	TESTCASE_WITH_ARG(testcase_four_a, TEST_FOUR_F, 1),
	TESTCASE_WITH_ARG(testcase_four_a, TEST_FOUR_G, 16),
	TESTCASE_WITH_ARG(testcase_four_b, TEST_FOUR_H, 16),
	DAY(four,DAY_04_1_SOLUTION,DAY_04_2_SOLUTION),
	DAY(five,DAY_05_1_SOLUTION,DAY_05_2_SOLUTION),
	DAY(six,DAY_06_1_SOLUTION,DAY_06_2_SOLUTION),
	DAY(seven,DAY_07_1_SOLUTION,DAY_07_2_SOLUTION),
	DAY(eight,DAY_08_1_SOLUTION,DAY_08_2_SOLUTION),
	DAY(nine,DAY_09_1_SOLUTION,DAY_09_2_SOLUTION),
	DAY(ten, DAY_10_1_SOLUTION, DAY_10_2_SOLUTION),
	DAY(eleven, DAY_11_1_SOLUTION, DAY_11_2_SOLUTION),
	DAY(twelve, DAY_12_1_SOLUTION, DAY_12_2_SOLUTION)
};

#undef ARG
#undef TESTCASE
#undef FUNC_NAME
#undef TEST_DECL
#undef DAY
#undef DUMMY
#undef DUMMY_DAY
