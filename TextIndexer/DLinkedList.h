/*
Instituto Tecnologico de Costa Rica

Integrantes:	Owel Jafet Gutiérrez Ortiz,		2026800869
				Miranda Jiménez Alvarado,		2026008616
				Keishiro Gabriel Cubero Abe,	2026091245
				Eduardo Alfonso Moreno Pérez,	2025080891

Profesor : Mauricio Aviles Cisneros

Semana 18 : Proyecto 1 - Indización de Texto con Tries

Fecha de entrega : 03 / 12 / 2026

*/

/*
Clase: DLinkedList
	Implementación de List como lista doblemente enlazada con nodos centinela al inicio
    y al final. La posición actual se guarda en un puntero al nodo anterior al elemento
    actual. Agregar al final es O(1); llegar a una posición específica es O(n). Se usa
    para las listas de palabras, de números de línea y de resultados de las consultas.
*/

#pragma once

#include <stdexcept>
#include <iostream>
#include "List.h"
#include "DNode.h"

using std::runtime_error;
using std::cout;
using std::endl;

template<typename E>
class DLinkedList : public List<E> {
private:
	DNode<E>* head;
	DNode<E>* tail;
	DNode<E>* current;
	int size;

public:
	DLinkedList() {
		//creacion de los nodos
		current = head = new DNode<E>(nullptr, nullptr);
		tail = new DNode<E>(nullptr, head);
		head->next = tail;
		size = 0;
	}

	~DLinkedList() {
		clear();
		delete head;
		delete tail;
	}

	void insert(E element) {
		current->next = new DNode<E>(element, current->next, current);
		current->next->next->previous = current->next;
		size++;
	}

	void append(E element) {
		tail->previous->next = new DNode<E>(element, tail, tail->previous);
		tail->previous = tail->previous->next;
		size++;
	}

	void setElement(E element) {
		if (size == 0)
			throw runtime_error("Error, List is empty.");
		if (current->next == tail)
			throw runtime_error("Error, no current element.");
		current->next->element = element;
	}

	E remove() {
		if (size == 0)
			throw runtime_error("Error, List is empty.");
		if (current->next == tail)
			throw runtime_error("Error, no current element.");
		E result = current->next->element;
		current->next = current->next->next;
		delete current->next->previous;
		current->next->previous = current;
		size--;
		return result;
	}

	void clear() {
		current = head;
		while (current->next != tail) {
			current->next = current->next->next;
			delete current->next->previous;
		}
		tail->previous = head;
		size = 0;
	}

	E getElement() {
		if (size == 0)
			throw runtime_error("Error, list is empty.");
		if (current->next == tail)
			throw runtime_error("Error, not current element.");
		return current->next->element;
	}

	void goToStart() {
		current = head;
	}

	void goToEnd() {
		current = tail->previous;
	}

	void goToPos(int pos) {
		if (pos < 0 || pos > size)
			throw runtime_error("Error, index out of range.");
		current = head;
		for (int i = 0; i < pos; i++)
			current = current->next;
	}

	void next() {
		if (current != tail->previous)
			current = current->next;
	}

	void previous() {
		if (current != head)
			current = current->previous;
	}

	bool atEnd() {
		return current == tail->previous;
	}

	bool atStart() {
		return current == head;
	}

	int getPos() {
		DNode<E>* temp = head;
		int pos = 0;
		while (temp != current) {
			temp = temp->next;
			pos++;
		}
		return pos;
	}

	int getSize() {
		return size;
	}

	void print() {
		cout << "[";
		DNode<E>* temp = head->next;
		while (temp != tail) {
			cout << temp->element;
			if (temp != tail->previous) {
				cout << ", ";
			}
			temp = temp->next;
		}
		cout << "]" << endl;
	}
};

