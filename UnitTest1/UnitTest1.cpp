#include "pch.h"
#include "CppUnitTest.h"
#include "../LR9.3/LR9.3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			int num1 = 5;
			int num2 = 7;
			int expectedResult = 12;
			int actualResult = AddNumbers(num1, num2);

			Assert::AreEqual(expectedResult, actualResult);
		}
	};
}
