#include "pch.h"
#include "CppUnitTest.h"
#include <cmath>
#include "../PKR.Lab.3.7.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;


namespace LinkedListLabTests
{
    TEST_CLASS(LinkedListLabTests)
    {
    public:

        // 1. Тестуємо математику (числа, які є і квадратом, і кубом)
        TEST_METHOD(TestMath_IsSquareAndCube)
        {
            // Правильні числа (64 = 8^2 та 4^3; 729 = 27^2 та 9^3; 1 = 1^2 та 1^3)
            Assert::IsTrue(isSquareAndCube(1));
            Assert::IsTrue(isSquareAndCube(64));
            Assert::IsTrue(isSquareAndCube(729));

            // Неправильні числа
            Assert::IsFalse(isSquareAndCube(4));   // Тільки квадрат
            Assert::IsFalse(isSquareAndCube(8));   // Тільки куб
            Assert::IsFalse(isSquareAndCube(10));  // Ні те, ні інше
            Assert::IsFalse(isSquareAndCube(-64)); // Куб є, але квадрата з від'ємного не буває
            Assert::IsTrue(isSquareAndCube(0));   // 0 зазвичай ігнорують в таких задачах, але він технічно підходить (можна додати)
        }

        // 2. Тестуємо додавання елементів (append)
        TEST_METHOD(TestList_AppendNode)
        {
            Node* first = nullptr;
            Node* last = nullptr;

            appendNode(first, last, 10);
            appendNode(first, last, 20);

            Assert::IsNotNull(first);
            Assert::AreEqual(10, first->info);
            Assert::IsNotNull(first->link);
            Assert::AreEqual(20, first->link->info);
            Assert::IsNull(first->link->link); // Третього елемента немає

            freeList(first);
        }

        // 3. Тестуємо головний алгоритм (фільтрацію списку)
        TEST_METHOD(TestList_CreateFilteredList)
        {
            // Підготовка: створюємо вхідний список: [4, 64, 10, 1]
            Node* inFirst = nullptr;
            Node* inLast = nullptr;
            appendNode(inFirst, inLast, 4);
            appendNode(inFirst, inLast, 64);
            appendNode(inFirst, inLast, 10);
            appendNode(inFirst, inLast, 1);

            // Дія: формуємо вихідний список
            Node* outFirst = createFilteredList(inFirst);

            // Перевірка: у новому списку мають бути ЛИШЕ 64 та 1
            Assert::IsNotNull(outFirst);
            Assert::AreEqual(64, outFirst->info);

            Assert::IsNotNull(outFirst->link);
            Assert::AreEqual(1, outFirst->link->info);

            Assert::IsNull(outFirst->link->link); // Більше нічого не повинно бути

            // Прибираємо за собою
            freeList(inFirst);
            freeList(outFirst);
        }
    };
}
