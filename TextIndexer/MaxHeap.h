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
Clase: MaxHeap
	Valor máximo implementado con un arreglo dinámico que se duplica cuando se llena.
    Mantiene el mayor elemento en la raíz. Permite insertar, consultar el máximo,
    eliminar el máximo y obtener los q mayores (getTop), sacándolos y volviéndolos a
    insertar para no perder datos. En el proyecto guarda pares (frecuencia, palabra)
    para obtener las palabras más utilizadas.
*/

#pragma once

#include <stdexcept>
#include "DLinkedList.h"

using std::runtime_error;


template <typename E>
class MaxHeap {
private:
	E* elements;
	int capacity;
	int size;

	int parent(int pos) {
		return (pos - 1) / 2;
	}

	int leftChild(int pos) {
		return 2 * pos + 1;
	}

	int rightChild(int pos) {
		return 2 * pos + 2;
	}

	void swap(int i, int j) {
		E temp = elements[i];
		elements[i] = elements[j];
		elements[j] = temp;
	}

	void grow() {
		int newCapacity = capacity * 2;
		E* newElements = new E[newCapacity];
		for (int i = 0; i < size; i++)
			newElements[i] = elements[i];
		delete[] elements;
		elements = newElements;
		capacity = newCapacity;
	}

	void siftUp(int pos) {
		while (pos > 0 && elements[parent(pos)] < elements[pos]) {
			swap(pos, parent(pos));
			pos = parent(pos);
		}
	}

	void siftDown(int pos) {
		while (leftChild(pos) < size) {
			int biggest = leftChild(pos);
			int right = rightChild(pos);
			if (right < size && elements[biggest] < elements[right])
				biggest = right;
			if (!(elements[pos] < elements[biggest]))
				return;
			swap(pos, biggest);
			pos = biggest;
		}
	}

public:
	MaxHeap(int initialCapacity = 1024) {
		if (initialCapacity < 1)
			initialCapacity = 1;
		capacity = initialCapacity;
		elements = new E[capacity];
		size = 0;
	}

	MaxHeap(const MaxHeap<E>&) = delete;
	
	void operator=(const MaxHeap<E>&) = delete;
	~MaxHeap() {
		delete[] elements;
	}

	void insert(E element) {
		if (size == capacity)
			grow();
		elements[size] = element;
		siftUp(size);
		size++;
	}

	// Retorna el elemento sin eliminarlo
	E getMax() {
		if (size == 0) {
			throw runtime_error("Error, Heap is empty.");
		}
		return elements[0];
	}

	// Retorna y elimina el elemento mayor
	E removeMax() {
		if (size == 0) {
			throw runtime_error("Error, Heap is empty.");
		}
		E result = elements[0];
		size--;
		elements[0] = elements[size];
		siftDown(0);
		return result;
	}

	List<E>* getTop(int q) {  // muy simple. Puede mejorarse.
		if (q < 0 || q > this->size) { throw runtime_error("Error, beyond size of the Heap."); }
		List<E>* res = new DLinkedList<E>();
		
		for (int i = 0; i < q; i++) {
			res->append(this->removeMax());
		}
		res->goToStart();
		while (!res->atEnd()) {
			E elem = res->getElement();
			this->insert(elem);
			res->next();
		}

		return res;
	}

	void clear() {
		E* empty = new E[1024];
		delete[] elements;
		elements = empty;
		capacity = 1024;
		size = 0;
	}

	bool isEmpty() {
		return size == 0;
	}

	int getSize() {
		return size;
	}
};