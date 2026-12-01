#include "pch.h"
#include "CppUnitTest.h"
#define UNIT_TEST
#include "../lab_11_1_CPP/lab_11_1_CPP.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest111
{
	TEST_CLASS(UnitTest111)
	{
	public:
		int countIn(const std::string& content)
		{
			{
				std::ofstream f("tmp_test.txt");
				f << content;
			}
			std::ifstream f("tmp_test.txt");
			return countCommaDashPairs(f);
		}

		TEST_METHOD(TestCountCommaDashPairs)
		{
			Assert::AreEqual(1, countIn("a,b-c"));
			Assert::AreEqual(1, countIn("a,\xD0\x96-")); // кирилиця між комою і тире
			Assert::AreEqual(0, countIn("a,-b"));        // немає символу між ними
			Assert::AreEqual(2, countIn(",x-,y-"));      // дві пари в рядку
			Assert::AreEqual(0, countIn(""));            // порожній файл
		}
	};
}