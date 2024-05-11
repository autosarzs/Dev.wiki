## Table of Contents
- [Prerequisites](#prerequisites)
- [Introduction](#introduction)
- [Getting Start with Unit test](#getting-start-with-unit-test)
- [Getting Start with unity](#getting-start-with-unity)
- [Getting Start with CMock](#getting-start-with-cmock)
- [Run test suit](#run-the-test-suit)
- [CMock Config file](#cmock-config-file)
- [Resoources](#resources)

## Prerequisites
 * [Developing with Devcontainers](../getting-started/Developing-with-Devcontainers.md)

## Introduction 
We chose the `throwtheswitch` tools for its robustness in unit testing. Being open-source, it offers powerful capabilities and flexibility. You can find the tools on [GitHub](https://github.com/ThrowTheSwitch).  
Here’s a brief overview of what we have to out project  
[Unity](https://www.throwtheswitch.org/unity) — Curiously Powerful Unit Testing in C for C.  
[Cmock](https://www.throwtheswitch.org/cmock) — Automagical generation of stubs and mocks for Unity Tests.

## Getting Start with Unit test
In this section, we'll present a simple example demonstrating how to use the Unity framework in a straightforward way.  
Let us assume we have this Software Design Document [(SWDD)](https://www.opfro.org/Components/WorkProducts/DesignSet/SoftwareDesignDocument/SoftwareDesignDocument.html)

### Software Detailed Design (SWDD)

#### Function: `unsigned_sum`

**Description:**  
The `unsigned_sum` function takes two unsigned integer arguments and returns their summation.

**Inputs:**  
- `uint8 a`: First unsigned integer.
- `uint8 b`: Second unsigned integer.

**Output:**  
- `uint16 int`: Sum of the two input integers.

**Algorithm:**
1. Declare a variable `sum` of type `unsigned int`.
2. Assign the sum of `a` and `b` to `sum`.
3. Return `sum`.

**Pseudocode:**
```c
function unsigned_sum(a, b):
sum = a + b
return sum
```
and here is the written code 
```c
uint16 unsigned_sum(uint8 a, uint8 b)
{
    uint16 sum = (a+b) ; 
    return sum;
}
```
We perform unit tests based on the Software Detailed Design `(SWDD)` rather than code because the code itself may contain issues. so we can test these scenarios 
#### Test Cases:

**Test Case 1:**
- **Description:** Test with positive integers.
- **Input:** `a = 5`, `b = 7`
- **Expected Output:** `Sum = 12`

**Test Case 2:**
- **Description:** Test with zeros.
- **Input:** `a = 0`, `b = 0`
- **Expected Output:** `Sum = 0`

**Test Case 3:**
- **Description:** Test with maximum unsigned integer.
- **Input:** `a = 65535` (UINT16_MAX), `b = 1`
- **Expected Output:** `Sum = 0` (Overflow, wraps around to 0)

## Getting Start with unity
For any component to perform unit testing using `Unity`, it must include the following:  
1- Test main function: It contains the various test runners `RUN_TEST_GROUP(group)`.  
2- Test runner: It encompasses different test cases `RUN_TEST_CASE(group, name)`.  
3- The tests themselves. `TEST(group, name)`.  

![TestGroups](images/Test_Groups.png)

Let us try with `Test Case 1`:

> Test main 

```c
#include "unity_fixture.h"

static void RunAllTests(void)
{
  RUN_TEST_GROUP(SUM_FUNC);
}

int main(int argc, const char * argv[])
{
  return UnityMain(argc, argv, RunAllTests);
}
```
> Test Runner 

```c
#include "unity.h"
#include "unity_fixture.h"

TEST_GROUP_RUNNER(SUM_FUNC)
{
  RUN_TEST_CASE(SUM_FUNC, test_sum_withValidInputs);
}
```

> Test file 

```c
#include "unity.h"
#include "unity_fixture.h"

#include "sum.h"

TEST_GROUP(SUM_FUNC);

TEST_SETUP(SUM_FUNC)
{
}

TEST_TEAR_DOWN(SUM_FUNC)
{
}

TEST(SUM_FUNC, test_sum_withValidInputs)
{
    uint16_t sum = 0 ;
    uint8_t a = 5 , b = 7 ;
    sum = unsigned_sum(a,b);
    TEST_ASSERT_EQUAL(12,sum); 
}
```
`unity` provides a header functions of unity framework.  
`unity_fixture` provides a defined, reliable and consistent context for the tests.   
`TEST_GROUP` provides a pointer to test group. 

**But, What are `TEST_SETUP` and `TEST_TEAR_DOWN` macros used for?**  
- They serve as pre- and post-functions for the test case `TEST`.  
- Therefore, the sequence of executing any test case is as follows:  
```cpp
 TEST_SETUP();
 TEST(SUM_FUNC, test_sum_withValidInputs);
 TEST_TEAR_DOWN();
```
It's highly beneficial to initialize any necessary resources before a test case using `TEST_SETUP`, and to clean up any allocated memory operations in `TEST_TEAR_DOWN`.

## Getting Start with CMock
Imagine this scenario 
```c
#include "Det.h"

static bool CheckOverflow(uint8 a, uint8 b)
{
    if ((UINT8_MAX - a) < b) {
        return 1;
    }
    return 0 ; 
}
uint8 unsigned_sum(uint8 a, uint8 b)
{
    if(CheckOverflow(a,b) == 1)
    {
        // Handle overflow condition
        Det_ReportError(SUM_FUNC,SUM_OVERFLOW); 
        return 0 ;
    }
    else 
    {
        uint8 sum = (a+b) ; 
        return sum ;
    }
    return 0;
}
```
In this example, our return type is uint8, so we need to check if overflow occurs or not. If it happens, we report it in the Diagnostics Event Manager (Det).  
**Let's test the scenario of overflow:**  

```c
TEST(SUM_FUNC, test_sum_withOverflow)
{
    uint16_t sum = 0 ;
    uint8_t a = 255 , b = 7 ;
    // Scope of Det_ReportError
    {
        // bla bla bla 
    }
    sum = unsigned_sum(a,b);
    TEST_ASSERT_EQUAL(0,sum); 
}
```
We don't need to test the `Det_ReportError` function as it is currently out of scope. To focus on unit testing the `unsigned_sum` function, we'll mock or stub this function using the `CMock` framework.  
Here are the steps to mock any out-of-scope component:  
1. Include the mock header, typically found under `mock_ComponentName.h`, for instance, `mock_Det.h`. *Configuration options for this can be adjusted later*.
```cpp
#include "mock_ComponantName.h" // or as configured
```  
2. Utilize it in the following manner:  

```cpp
functionName_ExpectAndReturn(arg1,arg2,returnVal)
```

So the test function will be 
```cpp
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
TEST(SUM_FUNC, test_sum_withOverflow)
{
    uint16_t sum = 0 ;
    uint8_t a = 255 , b = 7;
    Det_ReportError_ExpectAndReturn(SUM_FUNC,SUM_OVERFLOW,E_OK);
    sum = unsigned_sum(a,b);
    TEST_ASSERT_EQUAL(0,sum); 
}
```
For any mocked file:

- `_init`: This function is used to initialize the mock object or any associated resources before running the test cases. It sets up the environment necessary for the tests to execute accurately.

- `_Verify`: This function is used to verify that the expected interactions with the mock object occurred during the execution of the test cases. It checks if the mock object received the correct method calls with the correct parameters.

- `_Destroy`: This function is used to clean up any resources allocated during the test execution or to reset the state of the mock object. It ensures that the test environment returns to its original state after the tests are completed.


## Run the Test suit 
 * take a look on [Makefile](./example/Makefile)
 * ![Output](images/image.png)

## CMock Config file
We can optimize the output of cmock by using config file [cmockConfig.yml](./example/cmockConfig.yml)
CMock offers a variety of plugins to enhance its functionality and flexibility:
1. Plugins  
```yml 
:cmock:
  :plugins:
  - :array
  - :ignore
  - :callback
  - :return_thru_ptr
  - :ignore_arg
  - :expect_any_args
```
- `Array Plugin`: Allows mocking functions that accept arrays as arguments, providing support for array parameters in function expectations and returns.
- `Ignore Plugin`: Enables ignoring specific function.
- `Callback Plugin`: Facilitates defining custom callbacks for function parameters, allowing dynamic behavior in function mocks.
- `Return Through Pointer Plugin`: Enables returning values through pointers provided as function arguments.
- `Ignore Argument Plugin`: Allows ignoring specific arguments of mocked functions while still validating other arguments, enhancing flexibility in function mocking.
- `Expect Any Arguments Plugin`: Allows specifying that any argument value is acceptable during function expectation, useful for situations where the exact argument values are not important for the test case.

These plugins extend the capabilities of CMock, making it more versatile and adaptable to various mocking scenarios encountered during unit testing.  

**More about each one with example [Mock using CMock in Embedded](https://embetronicx.com/tutorials/unit_testing/unit-testing-in-c-mock-using-cmock-in-embedded/)**

2. Configuration Options
```yml
  :mock_path: ./mocks
  :mock_prefix: mock_
  :treat_externs: :include
  :treat_as:
    uint8: HEX8
    uint16: HEX16
    uint32: UINT32
    int8: INT8
    bool: UINT8
    void: void
```
- `mock_path`: Specifies the path to the directory containing the mock files.
- `mock_prefix`: Sets the prefix to be added to the generated mock files.
- `treat_externs`: Specifies how to treat extern declarations in the code `include` --> will mock extern functions.
- `treat_as`: Provides custom type mappings for specific data types.

## Resources
* [Throwtheswitch](https://www.throwtheswitch.org/build/which)  
* [Unity Assertions Cheat Sheet](https://github.com/ThrowTheSwitch/Unity/blob/master/docs/UnityAssertionsCheatSheetSuitableforPrintingandPossiblyFraming.pdf)  
* [embetronicx](https://embetronicx.com/tutorials/unit_testing/)