#include "pch.h"
#include "CppUnitTest.h"
#include "../lab2.7/DigitString.h" 
#include "../lab2.7/Fraction.h"
#include "../lab2.7/Fraction.cpp"
#include "../lab2.7/DigitString.cpp"
#include "../lab2.7/Source.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestLab17
{
	TEST_CLASS(DigitStringTests)
	{
	public:

		TEST_METHOD(TestInitialization)
		{
			DigitString ds("0012345");
			// Перевіряємо, чи правильно видаляються нулі спереду
			Assert::AreEqual(string("12345"), ds.GetValue());

			DigitString empty("");
			// Порожній рядок має стати нулем
			Assert::AreEqual(string("0"), empty.GetValue());
		}

		TEST_METHOD(TestBigAddition)
		{
			DigitString a("99999999999999999999");
			DigitString b("1");
			DigitString c = a + b;
			// Перевіряємо перехід розряду
			Assert::AreEqual(string("100000000000000000000"), c.GetValue());
		}

		TEST_METHOD(TestBigSubtraction)
		{
			DigitString a("1000");
			DigitString b("1");
			DigitString c = a - b;
			// Перевіряємо "позучання" розрядів
			Assert::AreEqual(string("999"), c.GetValue());
		}

		TEST_METHOD(TestComparison)
		{
			DigitString a("123");
			DigitString b("99");
			// 123 має бути більше за 99, хоча лексикографічно '1' < '9'
			Assert::IsTrue(a > b);
			Assert::IsFalse(a < b);
		}
	};

	TEST_CLASS(FractionTests)
	{
	public:

		TEST_METHOD(TestFractionInitialization)
		{
			Fraction f("12", 5000);
			Assert::AreEqual(string("12"), f.GetIntPart().GetValue());
			Assert::AreEqual((unsigned short)5000, f.GetFracPart());
		}

		TEST_METHOD(TestFractionAdditionOverload)
		{
			// Додавання з переповненням дробової частини (база 10000)
			// 12.5000 + 1.6000 = 14.1000
			Fraction f1("12", 5000);
			Fraction f2("1", 6000);
			Fraction result = f1 + f2;

			Assert::AreEqual(string("14"), result.GetIntPart().GetValue());
			Assert::AreEqual((unsigned short)1000, result.GetFracPart());
		}

		TEST_METHOD(TestFractionIncrement)
		{
			Fraction f("10", 9999);

			// Постфіксний інкремент (збільшує дробову частину)
			f++;
			// 9999 + 1 = 10000, що дає перехід +1 у цілу частину, а дріб стає 0
			Assert::AreEqual(string("11"), f.GetIntPart().GetValue());
			Assert::AreEqual((unsigned short)0, f.GetFracPart());

			// Префіксний інкремент (збільшує цілу частину)
			++f;
			Assert::AreEqual(string("12"), f.GetIntPart().GetValue());
			Assert::AreEqual((unsigned short)0, f.GetFracPart());
		}

		TEST_METHOD(TestStringConversion)
		{
			Fraction f("5", 7);
			// Перевіряємо, чи правильно підставляються нулі (має бути 5.0007)
			string str = string(f);
			Assert::AreEqual(string("5.0007"), str);
		}
	};
}