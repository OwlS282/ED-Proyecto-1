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
Clase: BSTNode
	Nodo de un árbol binario de búsqueda. Guarda un elemento y los punteros a sus
    hijos izquierdo y derecho. Lo usan BSTree y AVLTree.
*/

#pragma once

template <typename E>
class BSTNode {
public:
	E element;
	BSTNode<E>* left;
	BSTNode<E>* right;

	BSTNode(E element) {
		this->element = element;
		left = right = nullptr;
	}
	int childrenCount() {
		return (left == nullptr ? 0 : 1) + (right == nullptr ? 0 : 1);
	}
	BSTNode<E>* onlyChild() {
		return left == nullptr ? right : left;
	}
};