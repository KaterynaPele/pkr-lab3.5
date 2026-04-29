// UnitTest1.cpp
#include "pch.h"
#include "CppUnitTest.h"
#include "../StackList.h"
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    static void AssertVectorEqual(const std::vector<int>& expected, const std::vector<int>& actual)
    {
        Assert::AreEqual(static_cast<int>(expected.size()), static_cast<int>(actual.size()));
        for (size_t i = 0; i < expected.size(); ++i)
        {
            Assert::AreEqual(expected[i], actual[i]);
        }
    }

    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(CopyStackPreserveOrder_CreatesExactCopy)
        {
            Node* s1 = nullptr;
            Node* s2 = nullptr;

            BuildStackFromVector(s1, { 1, 2, 3, 4 });
            CopyStackPreserveOrder(s1, s2);

            AssertVectorEqual({ 4, 3, 2, 1 }, StackToVectorTopToBottom(s2));

            ClearStack(s1);
            ClearStack(s2);
        }

        TEST_METHOD(MoveFirstOccurrenceToTop_WhenFound_MovesCorrectly)
        {
            Node* s1 = nullptr;
            BuildStackFromVector(s1, { 12, 7, 5, 18, 7, -2, 9 });

            bool moved = MoveFirstOccurrenceToTop(s1, 7);

            Assert::IsTrue(moved);
            AssertVectorEqual({ 7, 9, -2, 18, 5, 7, 12 }, StackToVectorTopToBottom(s1));

            ClearStack(s1);
        }

        TEST_METHOD(MoveFirstOccurrenceToTop_WhenNotFound_LeavesStackUnchanged)
        {
            Node* s1 = nullptr;
            BuildStackFromVector(s1, { 1, 2, 3 });

            bool moved = MoveFirstOccurrenceToTop(s1, 99);

            Assert::IsFalse(moved);
            AssertVectorEqual({ 3, 2, 1 }, StackToVectorTopToBottom(s1));

            ClearStack(s1);
        }
    };
}