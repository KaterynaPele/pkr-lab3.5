// StackList.h
#pragma once

#include <iosfwd>
#include <vector>

struct Node
{
    int data;
    Node* next;
};

bool IsEmpty(const Node* top);
void Push(Node*& top, int value);
bool Pop(Node*& top, int& value);
void ClearStack(Node*& top);

void BuildStackFromVector(Node*& top, const std::vector<int>& values);
void PrintStackTopToBottom(const Node* top, const char* label, std::ostream& out);

void CopyStackPreserveOrder(const Node* source, Node*& target);
bool MoveFirstOccurrenceToTop(Node*& top, int targetValue);

std::vector<int> StackToVectorTopToBottom(const Node* top);