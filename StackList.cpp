// StackList.cpp
#include "StackList.h"
#include <iostream>

bool IsEmpty(const Node* top)
{
    return top == nullptr;
}

void Push(Node*& top, int value)
{
    Node* newNode = new Node{ value, top };
    top = newNode;
}

bool Pop(Node*& top, int& value)
{
    if (top == nullptr)
    {
        return false;
    }

    Node* nodeToDelete = top;
    value = nodeToDelete->data;
    top = nodeToDelete->next;
    delete nodeToDelete;
    return true;
}

void ClearStack(Node*& top)
{
    int ignored = 0;
    while (Pop(top, ignored))
    {
    }
}

void BuildStackFromVector(Node*& top, const std::vector<int>& values)
{
    ClearStack(top);
    for (int value : values)
    {
        Push(top, value);
    }
}

void PrintStackTopToBottom(const Node* top, const char* label, std::ostream& out)
{
    out << label << ": ";
    if (top == nullptr)
    {
        out << "(empty)\n";
        return;
    }

    const Node* current = top;
    while (current != nullptr)
    {
        out << current->data;
        current = current->next;
        if (current != nullptr)
        {
            out << " ";
        }
    }
    out << "\n";
}

void CopyStackPreserveOrder(const Node* source, Node*& target)
{
    ClearStack(target);

    Node* temp = nullptr;
    for (const Node* current = source; current != nullptr; current = current->next)
    {
        Push(temp, current->data);
    }

    int value = 0;
    while (Pop(temp, value))
    {
        Push(target, value);
    }
}

bool MoveFirstOccurrenceToTop(Node*& top, int targetValue)
{
    Node* buffer = nullptr;
    int currentValue = 0;
    bool found = false;

    while (Pop(top, currentValue))
    {
        if (currentValue == targetValue)
        {
            found = true;
            break;
        }
        Push(buffer, currentValue);
    }

    if (!found)
    {
        while (Pop(buffer, currentValue))
        {
            Push(top, currentValue);
        }
        return false;
    }

    while (Pop(buffer, currentValue))
    {
        Push(top, currentValue);
    }

    Push(top, targetValue);
    return true;
}

std::vector<int> StackToVectorTopToBottom(const Node* top)
{
    std::vector<int> result;
    const Node* current = top;

    while (current != nullptr)
    {
        result.push_back(current->data);
        current = current->next;
    }

    return result;
}