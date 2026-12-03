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
Clase: AVLDictionary
	Implementación de Dictionary que guarda objetos Pair en un árbol AVL. Es el
    diccionario que usa cada TrieNode para asociar letras con sus hijos, como cada
	nodo tiene como máximo 33 hijos el costo es muy bajo.
    Al devolver las llaves y los valores en orden, mantiene las palabras en orden
    alfabético.
*/

#pragma once

#include <stdexcept>
#include "AVLTree.h"
#include "Pair.h"
#include "Dictionary.h"
#include "DLinkedList.h"

using std::runtime_error;

template <typename K, typename V>
class AVLDictionary : public Dictionary<K, V> {
private:
	AVLTree<Pair<K, V>>* pairs;

public:
	AVLDictionary() {
		pairs = new AVLTree<Pair<K, V>>();
	}
	~AVLDictionary() {
		delete pairs;
	}
	void insert(K key, V value) {
		Pair<K, V> p(key, value);
		pairs->insert(p);
	}
	V remove(K key) {
		Pair<K, V> p(key);
		p = pairs->remove(p);
		return p.value;
	}
	V getValue(K key) {
		Pair<K, V> p(key);
		p = pairs->find(p);
		return p.value;
	}
	void setValue(K key, V value) {
		remove(key);
		insert(key, value);
	}
	bool contains(K key) {
		Pair<K, V> p(key);
		return pairs->contains(p);
	}
	void clear() {
		pairs->clear();
	}
	bool isEmpty() {
		return pairs->isEmpty();
	}
	List<K>* getKeys() {
		List<Pair<K, V>>* elements = pairs->getElements();
		List<K>* keys = new DLinkedList<K>();
		elements->goToStart();
		while (!elements->atEnd()) {
			Pair<K, V> p = elements->getElement();
			keys->append(p.key);
			elements->next();
		}
		delete elements;
		return keys;
	}
	List<V>* getValues() {
		List<Pair<K, V>>* elements = pairs->getElements();
		List<V>* values = new DLinkedList<V>();
		elements->goToStart();
		while (!elements->atEnd()) {
			Pair<K, V> p = elements->getElement();
			values->append(p.value);
			elements->next();
		}
		delete elements;
		return values;
	}
	int getSize() {
		return pairs->getSize();
	}
	void print() {
		pairs->print();
	}
};


