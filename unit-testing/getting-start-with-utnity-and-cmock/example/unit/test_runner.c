#include "unity.h"
#include "unity_fixture.h"

TEST_GROUP_RUNNER(SUM_FUNC)
{
  RUN_TEST_CASE(SUM_FUNC, test_sum_withValidInputs);
  RUN_TEST_CASE(SUM_FUNC, test_sum_withOverflow);
}