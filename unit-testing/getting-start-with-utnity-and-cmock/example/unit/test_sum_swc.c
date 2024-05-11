#include "unity.h"
#include "unity_fixture.h"
#include "MockDet.c"

#include "sum.h"

TEST_GROUP(SUM_FUNC);

TEST_SETUP(SUM_FUNC)
{
    MockDet_Init();
}

TEST_TEAR_DOWN(SUM_FUNC)
{
    MockDet_Verify();
    MockDet_Destroy();
}

TEST(SUM_FUNC, test_sum_withValidInputs)
{
    uint16_t sum = 0 ;
    uint8_t a = 5 , b = 7 ;
    sum = unsigned_sum(a,b);
    TEST_ASSERT_EQUAL(12,sum); 
}
TEST(SUM_FUNC, test_sum_withOverflow)
{
    uint16_t sum = 0 ;
    uint8_t a = 5 , b = 7 ;
    sum = unsigned_sum(a,b);
    TEST_ASSERT_EQUAL(12,sum); 
}