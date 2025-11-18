#include "pch.h"
#include "CppUnitTest.h"
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

// =====================
// ORIGINAL STRUCT & ENUM
// =====================

enum Specialty {
    COMPUTER_SCIENCE,
    MATHEMATICS,
    PHYSICS,
    ENGINEERING
};

struct Student {
    string surname;
    int course;
    Specialty specialty;
    int physicsGrade;
    int mathGrade;
    int informaticsGrade;
};

// =====================
// FUNCTIONS UNDER TEST
// =====================

string getSpecialtyName(Specialty spec) {
    switch (spec) {
    case COMPUTER_SCIENCE: return "Комп'ютерні науки";
    case MATHEMATICS: return "Математика";
    case PHYSICS: return "Фізика";
    case ENGINEERING: return "Інженерія";
    default: return "Невідома";
    }
}

bool isExcellentStudent(const Student& student) {
    return (student.physicsGrade == 5 &&
        student.mathGrade == 5 &&
        student.informaticsGrade == 5);
}

double calculateExcellentPercentage(const Student* students, int count) {
    int excellentCount = 0;
    for (int i = 0; i < count; i++) {
        if (isExcellentStudent(students[i])) {
            excellentCount++;
        }
    }
    return (count > 0) ? (excellentCount * 100.0 / count) : 0.0;
}

// =====================
// UNIT TESTS
// =====================

namespace StudentTests
{
    TEST_CLASS(SpecialtyNameTests)
    {
    public:
        TEST_METHOD(TestSpecialtyNames)
        {
            Assert::AreEqual(string("Комп'ютерні науки"), getSpecialtyName(COMPUTER_SCIENCE));
            Assert::AreEqual(string("Математика"), getSpecialtyName(MATHEMATICS));
            Assert::AreEqual(string("Фізика"), getSpecialtyName(PHYSICS));
            Assert::AreEqual(string("Інженерія"), getSpecialtyName(ENGINEERING));
        }
    };

    TEST_CLASS(ExcellentStudentTests)
    {
    public:
        TEST_METHOD(TestExcellentStudent_True)
        {
            Student s = { "Ivanov", 1, PHYSICS, 5, 5, 5 };
            Assert::IsTrue(isExcellentStudent(s));
        }

        TEST_METHOD(TestExcellentStudent_False)
        {
            Student s = { "Petrov", 1, MATHEMATICS, 5, 4, 5 };
            Assert::IsFalse(isExcellentStudent(s));
        }
    };

    TEST_CLASS(ExcellentPercentageTests)
    {
    public:
        TEST_METHOD(TestExcellentPercentage)
        {
            Student st[3] = {
                {"A", 1, PHYSICS, 5, 5, 5}, // excellent
                {"B", 2, MATHEMATICS, 4, 5, 5},
                {"C", 3, ENGINEERING, 3, 3, 4}
            };

            double result = calculateExcellentPercentage(st, 3);

            Assert::AreEqual(33.333, result, 0.1);
        }

        TEST_METHOD(TestExcellentPercentage_Empty)
        {
            double result = calculateExcellentPercentage(nullptr, 0);
            Assert::AreEqual(0.0, result, 0.0001);
        }
    };
}