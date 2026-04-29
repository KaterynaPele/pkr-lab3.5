#include <iostream>
#include <vector>
#include <limits>
#include "StackList.h"

int ReadInt(const char* prompt)
{
    int value = 0;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value)
        {
            return value;
        }

        std::cout << "Invalid input. Please enter an integer.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::vector<int> ReadStackValues()
{
    int count = -1;
    while (count < 0)
    {
        count = ReadInt("Enter number of elements in S1: ");
        if (count < 0)
        {
            std::cout << "Count cannot be negative.\n";
        }
    }

    std::vector<int> values;
    values.reserve(static_cast<size_t>(count));

    std::cout << "Enter " << count << " integers for S1 from bottom to top:\n";
    for (int i = 0; i < count; ++i)
    {
        int value = ReadInt("Value: ");
        values.push_back(value);
    }

    return values;
}

int main()
{
    Node* s1 = nullptr;
    Node* s2 = nullptr;

    std::cout << "Stack laboratory work (list-based stack)\n";

    std::vector<int> inputValues = ReadStackValues();
    BuildStackFromVector(s1, inputValues);

    PrintStackTopToBottom(s1, "S1 initial", std::cout);

    CopyStackPreserveOrder(s1, s2);
    PrintStackTopToBottom(s2, "S2 copied from S1", std::cout);

    int targetValue = ReadInt("Enter value N to move first occurrence to top: ");

    bool moved = MoveFirstOccurrenceToTop(s1, targetValue);
    if (moved)
    {
        std::cout << "Operation result: first occurrence moved to top.\n";
    }
    else
    {
        std::cout << "Operation result: value not found, stack unchanged.\n";
    }

    PrintStackTopToBottom(s1, "S1 after operation", std::cout);
    PrintStackTopToBottom(s2, "S2 remains unchanged", std::cout);

    ClearStack(s1);
    ClearStack(s2);

    return 0;
}
