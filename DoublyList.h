#pragma once

//Simple implementation of doubly list to create Routing Tables
template<typename N>
class Node
{
public:
	N data;
	Node* next;
	Node* prev;

	Node()
	{
		//data = NULL;
		next = NULL;
		prev = NULL;
	}
};

template<typename D>
class DoublyList
{
public:
	Node<D>* head;
	
	DoublyList()
	{
		head = NULL;
	}

	bool isEmpty()
	{
		if (head == NULL)
			return true;
		return false;
	}

	void insert(D data)
	{
		Node<D>* new_node = new Node<D>;
		new_node->data = data;
		new_node->next = NULL;
		new_node->prev = NULL;
		if (isEmpty())
		{
			head = new_node;
		}
		else
		{
			Node<D>* temp = head;
			while (temp->next != NULL)
				temp = temp->next;

			new_node->next = NULL;
			new_node->prev = temp;
			temp->next = new_node;
		}
	}

	void insertAtHead(D data)
	{
		Node<D>* new_node = new Node<D>;
		new_node->data = data;
		new_node->next = NULL;
		new_node->prev = NULL;
		if (isEmpty())
		{
			head = new_node;
		}
		else
		{
			new_node->next = head;
			head->prev = new_node;
			head = new_node;
		}
	}

	void deleteAtHead()
	{
		if (isEmpty())
			return;
		Node<D>* temp = head;
		head = head->next;
		if (head != NULL)
			head->prev = NULL;
		delete temp;
	}

	void deleteAtTail()
	{
		if (isEmpty())
			return;

		if (head->next == NULL)
		{
			delete head;
			head = NULL;
			return;
		}

		Node<D>* temp = head;
		while (temp->next != NULL)
			temp = temp->next;
		temp->prev->next = NULL;
		delete temp;
	}

	void clear()
	{
		while (!isEmpty())
		{
			deleteAtTail();
		}
	}
};