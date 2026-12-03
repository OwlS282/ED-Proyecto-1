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
Clase: TrieNode
	Nodo del Trie. Guarda si el nodo es final de palabra, la cantidad de palabras que
    pasan por él (prefixCount), la frecuencia de la palabra y la lista de números de
    línea donde aparece. Sus hijos se guardan en un Dictionary (AVLDictionary) que
    asocia cada letra con un puntero a otro TrieNode. Al usar un árbol AVL, los hijos
    se obtienen siempre ordenados, lo que da el orden alfabético sin ordenar después.
    Al destruirse, libera todos sus hijos y su lista de líneas.
*/


#pragma once

#include "AVLDictionary.h"
#include "DLinkedList.h"

class TrieNode {
public:
	int prefixCount;
	bool isFinal;
	//unsigned sirve para evitar que ñ o tildes y evitar que se conviertan en numeros negativos
	Dictionary<unsigned char, TrieNode*>* children;
	List<int>* lines;
	int frequency;
	int lastSeenLine;

	// Constructor: crea un nodo vacio. No es final de palabra, sus contadores
	// estan en cero y no tiene hijos ni lista de lineas (se crean cuando se necesitan).
	TrieNode() {
		prefixCount = 0;
		isFinal = false;
		children = nullptr;
		lines = nullptr; //wordLines
		lastSeenLine = 0;
		frequency = 0;
	}
	~TrieNode() {
		if (children != nullptr) { //nodes = childNodes 
			List<TrieNode*>* nodes = children->getValues();
			nodes->goToStart();
			while (!nodes->atEnd()) {
				delete nodes->getElement();
				nodes->next();
			}
			delete nodes;
			delete children;
		}
		delete lines;
	}
	// Retorna true si el nodo representa el final de una palabra.
	bool getIsFinal() {
		return isFinal;
	}
	// Marca o desmarca el nodo como final de palabra.
	void setIsFinal(bool value) {
		isFinal = value;
	}
	// Retorna cuantas palabras tienen como prefijo el camino que llega a este nodo.
	int getPrefixCount() {
		return prefixCount;
	}
	// Asigna directamente el contador de prefijos.
	void setPrefixCount(int value) {
		prefixCount = value;
	}
	// Suma uno al contador de prefijos. Se usa al insertar una palabra nueva.
	void increaseCount() {
		prefixCount++;
	}
	// Resta uno al contador de prefijos. Se usa al eliminar una palabra.
	void decreaseCount() {
		prefixCount--;
	}
	// Elimina la lista de lineas del nodo y la deja en nullptr.
	void clearLines() {
		delete lines;
		lines = nullptr;
		frequency = 0;
		lastSeenLine = 0;
	}
	// Retorna true si el nodo tiene un hijo con la letra (rank) indicada.
	bool contains(unsigned char child) {
		return children != nullptr && children->contains(child);
	}
	// Agrega un hijo nuevo para la letra indicada. Crea el diccionario (AVL)
	// la primera vez que el nodo recibe un hijo.
	void addChild(unsigned char child) {
		if (children == nullptr)
			children = new AVLDictionary<unsigned char, TrieNode*>();
		children->insert(child, new TrieNode());
	}
	// Quita del diccionario el hijo de la letra indicada y libera su memoria,
	// junto con todo lo que cuelga de el.
	void removeChild(unsigned char childTemp) {
		TrieNode* child = children->remove(childTemp);
		delete child;
	}
	// Retorna el hijo asociado a la letra indicada, o nullptr si no existe.
	TrieNode* getChild(unsigned char child) {
		if (children == nullptr)
			return nullptr;
		if (!children->contains(child))
			return nullptr;
		return children->getValue(child);
	}
	// Retorna una lista nueva con las letras de todos los hijos, en orden.
	// Si no tiene hijos retorna una lista vacia. Quien llama debe hacer delete.
	List<unsigned char>* getChildren() {
		if (children == nullptr)
			return new DLinkedList<unsigned char>();
		return children->getKeys();
	}
	// Retorna una lista nueva con los punteros a todos los hijos, en el mismo orden
	// que getChildren. Si no tiene hijos retorna una lista vacia. Quien llama debe hacer delete.
	List<TrieNode*>* getChildrenPointers() {
		if (children == nullptr)
			return new DLinkedList<TrieNode*>();
		return children->getValues();
	}

	// Aumenta la frecuencia de la palabra. Si en esta linea no se ha agregado la palabra, se agrega la linea.
	void addOccurence(int line) {
		this->frequency++;
		if (lastSeenLine == line) {
			return;
		}

		if (lines == nullptr)
			lines = new DLinkedList<int>();
		lines->append(line);
		lastSeenLine = line;
	}
	// Agrega el numero de linea a la lista sin tocar la frecuencia. Ignora la linea
	// si es igual a la ultima agregada. El Trie no la usa (usa addOccurence).
	void addLine(int line) {
		if (lastSeenLine == line) {
			return;
		}

		if (lines == nullptr)
			lines = new DLinkedList<int>();
		lines->append(line);
		lastSeenLine = line;
	}

	// Retorna la lista de lineas donde aparece la palabra. No se debe hacer delete
	// de ella porque pertenece al nodo.
	List<int>* getLines() {
		return lines;
	} // puede ser nullptr

	// Retorna la cantidad total de veces que aparece la palabra en el archivo.
	int getFrequency() {
		return this->frequency;
	}
};