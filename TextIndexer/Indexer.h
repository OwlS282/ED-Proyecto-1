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
Clase: Indexer
	Clase coordinadora entre la interfaz y las estructuras de datos. Es la única que
    la interfaz utiliza: contiene el Trie, el Trie de palabras ignoradas, el MaxHeap,
    el LineStorage y el BookParser. Expone las operaciones del programa: cargar un libro,
    cargar la lista de palabras a ignorar, consultar por prefijo, por cantidad de letras,
    obtener el nodo de una palabra, obtener el texto de una línea y obtener el top de
    palabras más usadas (saltando las ignoradas).
*/

#pragma once

#include <string>
#include "BookParser.h"
#include "LineStorage.h"
#include "Trie.h"
#include "MaxHeap.h"
#include "Pair.h"
#include "DLinkedList.h"

using std::string;

class Indexer {
private:
	Trie trie;
	Trie ignored;
	MaxHeap<Pair<int, string>> heap;
	LineStorage lines;
	BookParser parser;

public:
	//crea el Indexer con el MaxHeap en su capacidad inicial de 1024.
	// El Trie, el Trie de ignoradas, el LineStorage y el BookParser se inicializan solos.
	Indexer() : heap(1024) {}
	
	// carga el libro ubicado en path. Delega en BookParser, que llena el Trie,
	// el MaxHeap y el LineStorage, borrando antes lo que hubiera de un libro anterior. 
	void loadBook(const string& path) {
		parser.parseFile(path, trie, heap, lines);
	}

	// carga el archivo de palabras a ignorar(ignorar.txt) en el Trie
	// de ignoradas. Delega en BookParser. Estas palabras se saltan en getTop.
	void loadIgnoreFile(const string& path) {
		parser.loadIgnoreFile(path, ignored);
	}

	// devuelve una copia del texto con todas las mayúsculas pasadas a minúsculas,
	// incluidas tildes, ü y ñ. Sirve para normalizar lo que escribe el usuario antes de buscar.
	string toLower(string text) {
		for (size_t i = 0; i < text.size(); i++)
			text[i] = parser.toLowercase(text[i]);
		return text;
	}

	// devuelve una lista con todas las palabras del Trie que empiezan con prefix.
	// Con prefijo vacío devuelve todas las palabras. La lista es nueva y quien la
	// reciba debe liberarla con delete.
	List<string>* getMatches(const string& prefix) {
		return trie.getMatches(prefix);
	}

	// devuelve una lista con todas las palabras del Trie que tienen
	// exactamente length letras. La lista es nueva y quien la reciba debe liberarla con delete.
	List<string>* getMatchesByLength(int length) {
		return trie.getMatchesByLength(length);
	}

	// devuelve el nodo del Trie que corresponde a la palabra, desde el cual se
	// obtiene su frecuencia y las líneas donde aparece. Si la palabra no existe devuelve nullptr.
	TrieNode* getWordNode(const string& word) {
		return trie.getWordNode(word);
	}

	// devuelve el texto original de la línea lineNumber (empieza en 1).
	// Lanza runtime_error si el número está fuera de rango.
	string getLine(int lineNumber) {
		return lines.get(lineNumber);
	}

	// Top q palabras más frecuentes que no estén en ignorar.txt.
	// Saca del heap solo lo necesario y luego lo devuelve todo.
	List<Pair<int, string>>* getTop(int q) {
		List<Pair<int, string>>* result = new DLinkedList<Pair<int, string>>();
		List<Pair<int, string>>* removed = new DLinkedList<Pair<int, string>>();
		while (result->getSize() < q && !heap.isEmpty()) {
			Pair<int, string> p = heap.removeMax();
			removed->append(p);
			if (!ignored.containsWord(p.value))
				result->append(p);
		}
		removed->goToStart();
		while (!removed->atEnd()) {
			heap.insert(removed->getElement());
			removed->next();
		}
		delete removed;
		result->goToStart();
		return result;
	}
};