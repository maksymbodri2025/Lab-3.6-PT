#include "pch.h"
#include "CppUnitTest.h"
#include "../main.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace QueueTests
{
    TEST_CLASS(QueueTests)
    {
    public:

        TEST_METHOD(TestQueueIsInitiallyEmpty)
        {
            Queue q;
            initializeQueue(q);
            Assert::IsTrue(isQueueEmpty(q), L"TestFailed");
        }
    };
}