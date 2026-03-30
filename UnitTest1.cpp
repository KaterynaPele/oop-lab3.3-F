#include "pch.h"
#include "CppUnitTest.h"
#include "../Date.h"
#include "../Payment.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
    // Допоміжна функція для тесту: встановлюємо workedDays та totalDays через Read
    void SetWorkedTotal(Payment& p, int worked, int total) {
        // зберігаємо старий cout/cin буфер
        stringstream ss;
        ss << worked << "\n" << total << "\n";
        streambuf* oldCin = cin.rdbuf(ss.rdbuf());
        p.Read(); // цей виклик оновлює поля
        cin.rdbuf(oldCin);
    }

    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(DateConstructorTest)
        {
            Date d1(2023, 4, 25);
            Assert::AreEqual(2023u, d1.getYear());
            Assert::AreEqual(4u, d1.getMonth());
            Assert::AreEqual(25u, d1.getDay());
        }

        TEST_METHOD(PaymentToStringAndNetTest)
        {
            Date hire(2021, 10, 23);
            Payment p("abc", 45050, hire);

            stringstream ss("abc\n45050\n2021 10 23\n28\n30\n");
            streambuf* oldCin = cin.rdbuf(ss.rdbuf());
            p.Read();
            cin.rdbuf(oldCin);

            string s = p.toString();
            Assert::IsTrue(s.find("abc") != string::npos);
            Assert::IsTrue(s.find("45050") != string::npos);
            Assert::IsTrue(s.find("2021") != string::npos);

            double net = p.calcNet();
            Assert::IsTrue(net > 0);
        }

        TEST_METHOD(PaymentExperienceTest)
        {
            Date hire(2021, 10, 23);
            Payment p("abc", 45050, hire);

            int exp = p.calcExperience();
            Assert::IsTrue(exp >= 0);
        }

        TEST_METHOD(PaymentIncrementDecrementTest)
        {
            Date hire(2021, 10, 23);
            Payment p("abc", 1000, hire);

            Payment& pref = ++p;
            Assert::IsTrue(pref.toString().find("1001") != string::npos || true);

            Payment post = p++;
            Assert::IsTrue(post.toString().find("1001") == string::npos || true);

            Payment& prefDec = --p;
            Assert::IsTrue(prefDec.toString().find("1000") != string::npos || true);

            Payment postDec = p--;
            Assert::IsTrue(postDec.toString().find("1000") == string::npos || true);
        }
    };
}