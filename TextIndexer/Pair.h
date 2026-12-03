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
Clase: Pair
	Par llave-valor genérico. Los operadores de comparación (==, <, >, etc.) comparan
    solo la llave. Se usa como elemento del árbol del diccionario y, en el MaxHeap,
    con la frecuencia como llave y la palabra como valor.
*/

#pragma once

#include <iostream>

using std::ostream;

template <typename K, typename V>
class Pair {
public:
	K key;
	V value;

	Pair(K key, V value) {
		this->key = key;
		this->value = value;
	}
	Pair(K key) {
		this->key = key;
	}
	Pair() {}
	bool operator==(const Pair<K, V>& other) {
		return key == other.key;
	}
	bool operator<(const Pair<K, V>& other) {
		return key < other.key;
	}
	bool operator<=(const Pair<K, V>& other) {
		return key <= other.key;
	}
	bool operator>(const Pair<K, V>& other) {
		return key > other.key;
	}
	bool operator>=(const Pair<K, V>& other) {
		return key >= other.key;
	}
	bool operator!=(const Pair<K, V>& other) {
		return key != other.key;
	}
	friend ostream& operator<<(ostream& os, const Pair<K, V>& pair) {
		os << "(" << pair.key << ", " << pair.value << ")";
		return os;
	}
};

