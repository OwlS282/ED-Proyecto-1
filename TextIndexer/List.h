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
Clase: List
	Clase abstracta que define la interfaz de una lista genérica: insertar, agregar al
    final, eliminar, obtener el elemento actual y moverse por la lista (inicio, fin,
    siguiente, anterior, posición). Las demás clases devuelven listas a través de
    este tipo.
*/

#pragma once

template <typename E>
class List {
public:
	List(const List <E>&) = delete;
	void operator=(const List <E>&) = delete;
	List() {}
	virtual ~List() {}
	virtual void insert(E element) = 0;
	virtual void append(E element) = 0;
	virtual void setElement(E element) = 0;
	virtual E remove() = 0;
	virtual void clear() = 0;
	virtual E getElement() = 0;
	virtual void goToStart() = 0;
	virtual void goToEnd() = 0;
	virtual void goToPos(int pos) = 0;
	virtual void next() = 0;
	virtual	void previous() = 0;
	virtual bool atEnd() = 0;
	virtual bool atStart() = 0;
	virtual int getPos() = 0;
	virtual int getSize() = 0;
	virtual void print() = 0;


};

