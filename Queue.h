#pragma once
#include<iostream>
#include "DoublyList.h"
using namespace std;

//Simple implementation of queue using doubly list as helper
template<typename Q>
class Queue
{
public:
	DoublyList<Q> queue;

	Queue()
	{}

	bool empty()
	{
		return queue.isEmpty();
	}

	int size()
	{
		Node<Q>* temp = queue.head;
		int count = 0;
		while (temp)
		{
			count += 1;
			temp = temp->next;
		}
		return count;
	}

	Q front()
	{
		return queue.head->data;
	}

	void push(Q data)
	{
		queue.insert(data);
	}

	void pop()
	{
		queue.deleteAtHead();
	}

	void display()
	{
		Node<Q>* temp = queue.head;
		while (temp)
		{
			cout << temp->data << endl;
			temp = temp->next;
		}
	}
};