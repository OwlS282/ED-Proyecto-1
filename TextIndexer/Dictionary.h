/*
Instituto Tecnologico de Costa Rica

Integrantes:	Owel Jafet Gutiérrez Ortiz,		2026800869
				Miranda Jiménez Alvarado,		2026008616
				Keishiro Gabriel Cubero Abe,	2026091245
				Eduardo Alfonso Moreno Pérez,	2025080891

Profesor : Mauricio Aviles Cisneros

Semana 18 : Proyecto 1 - Indización de Texto con Tries

Fecha de entrega : 01 / 12 / 2026

*/

/*
Clase: Dictionary
	Clase abstracta que define la interfaz de un diccionario genérico llave-valor:
    insertar, eliminar, obtener y modificar un valor, consultar si existe una llave,
    obtener todas las llaves y todos los valores, y limpiar.
*/

#pragma once

#include "List.h"

template <typename K, typename V>
class Dictionary {
public:
	Dictionary(const Dictionary<K, V>&) = delete;
	void operator=(const Dictionary<K, V>&) = delete;
	Dictionary() {}
	virtual ~Dictionary() {}
	virtual void insert(K key, V value) = 0;
	virtual V remove(K key) = 0;
	virtual V getValue(K key) = 0;
	virtual void setValue(K key, V value) = 0;
	virtual bool contains(K key) = 0;
	virtual void clear() = 0;
	virtual bool isEmpty() = 0;
	virtual List<K>* getKeys() = 0;
	virtual List<V>* getValues() = 0;
	virtual int getSize() = 0;
	virtual void print() = 0;
};

