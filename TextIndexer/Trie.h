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
Clase: Trie
	Árbol de prefijos donde cada camino desde la raíz representa una palabra. Guarda
    las palabras del archivo con su frecuencia y las líneas donde aparecen. Permite
    insertar, buscar palabras y prefijos, contar palabras por prefijo, eliminar y
    limpiar. Devuelve las palabras que coinciden con un prefijo (getMatches) o con una
    cantidad exacta de letras (getMatchesByLength) en orden alfabético. La búsqueda por
    longitud usa recursión y se detiene al llegar a la longitud pedida, sin recorrer
    todo el árbol. El alfabeto es de 33 letras del español y cada letra se convierte
    a un rank (posición) para usarlo como llave.
*/

#pragma once
#include <string>
#include <stdexcept>
#include "TrieNode.h"
#include "DLinkedList.h"

using std::string;
using std::runtime_error;

class Trie {
private:
	TrieNode* root;

	// Recorre el arbol letra por letra siguiendo el string. Devuelve el nodo donde
	// termina, o nullptr si el camino no existe. Con el string vacio devuelve la raiz.
	TrieNode* findNode(const string& s) {
		TrieNode* node = root;
		for (size_t i = 0; i < s.size(); i++) {
			node = node->getChild(rankOf(s[i]));
			if (node == nullptr)
				return nullptr;
		}
		return node;
	}
	// Recursion de getMatches. En cada nodo, si es final de palabra agrega "current"
	// al resultado, y luego baja por cada hijo en orden (de ahi sale el orden
	// alfabetico). Usa push_back/pop_back para armar la palabra sin copiar strings.
	void getMatchesAux(TrieNode* node, string& current, List<string>* result) {
		if (node->getIsFinal())
			result->append(current);
		List<unsigned char>* chars = node->getChildren();
		List<TrieNode*>* nodes = node->getChildrenPointers();
		chars->goToStart();
		nodes->goToStart();
		while (!chars->atEnd()) {
			current.push_back((char)letterAt(chars->getElement()));
			getMatchesAux(nodes->getElement(), current, result);
			current.pop_back();
			chars->next();
			nodes->next();
		}
		delete chars;
		delete nodes;
	}
	// Recursion de getMatchesByLength. Igual que getMatchesAux, pero al llegar a la
	// longitud pedida agrega la palabra (si es final) y deja de bajar. Asi nunca
	// recorre nodos mas profundos de lo necesario.
	void getMatchesByLengthAux(TrieNode* node, string& current, int length, List<string>* result) {
		if ((int)current.size() == length) {
			if (node->getIsFinal())
				result->append(current);
			return; // poda: no se baja más
		}
		List<unsigned char>* chars = node->getChildren();
		List<TrieNode*>* nodes = node->getChildrenPointers();
		chars->goToStart();
		nodes->goToStart();
		while (!chars->atEnd()) {
			current.push_back((char)letterAt(chars->getElement()));
			getMatchesByLengthAux(nodes->getElement(), current, length, result);
			current.pop_back();
			chars->next();
			nodes->next();
		}
		delete chars;
		delete nodes;
	}

public:
	// Constructor: crea el arbol con solo la raiz, sin palabras.
	Trie() {
		root = new TrieNode();
	}
	// Destructor: libera la raiz, que libera todos los nodos que cuelgan de ella.
	~Trie() {
		delete root;
	}

	static const int ALPHABET_SIZE = 33;
	static const int NOT_A_LETTER = 255;

	// Convierte un rank (0 a 32) en la letra que representa. El orden del arreglo es
	// el orden alfabetico del español, con cada tilde justo despues de su vocal.
	static unsigned char letterAt(int rank) {
		static const unsigned char ALPHABET[ALPHABET_SIZE] = {
			'a', 0xE1, 'b', 'c', 'd', 'e', 0xE9, 'f', 'g', 'h', 'i', 0xED,
			'j', 'k', 'l', 'm', 'n', 0xF1, 'o', 0xF3, 'p', 'q', 'r', 's',
			't', 'u', 0xFA, 0xFC, 'v', 'w', 'x', 'y', 'z'
		};
		return ALPHABET[rank];
	}

	// Convierte una letra en su rank (posicion en el alfabeto). Si el caracter no es
	// una letra del alfabeto devuelve NOT_A_LETTER. Recibe solo minusculas.
	static unsigned char rankOf(char c) {
		// tecnicamente se puede hacer mas rapido al revisar cada bit del byte de char (256 valores)
		// y solo modificamos los primeros i <= ALPHABET_SIZE a tener el rank = i. Los demas == -1.
		// En practica, da igual.
		for (int i = 0; i < ALPHABET_SIZE; i++) {
			if (letterAt(i) == (unsigned char)c) {
				return (unsigned char)i;
			}
		}
		return NOT_A_LETTER;
	}

	// Un Trie no se puede copiar, porque dos arboles compartirian los mismos nodos.
	Trie(const Trie&) = delete;
	void operator=(const Trie&) = delete;

	// Si la palabra ya existe solo agrega la línea; los contadores no cambian
	// Inserta la palabra y registra la linea donde aparecio. Si ya existe, solo suma
	// una aparicion. Si es nueva, crea los nodos que falten y aumenta el prefixCount
	// de cada nodo del camino. Lanza error si la palabra esta vacia.
	void insert(const string& word, int line) {
		if (word.empty())
			throw runtime_error("Error, empty word.");

		TrieNode* last = findNode(word);
		if (last != nullptr && last->getIsFinal()) {
			last->addOccurence(line);
			return;
		}
		TrieNode* node = root;
		node->increaseCount();
		for (size_t i = 0; i < word.size(); i++) {
			unsigned char c = rankOf(word[i]);
			if (!node->contains(c))
				node->addChild(c);
			node = node->getChild(c);
			node->increaseCount();
		}
		node->setIsFinal(true);
		node->addOccurence(line);
	}

	// Retorna true si la palabra existe completa en el arbol (su nodo esta marcado
	// como final). Lanza error si la palabra esta vacia.
	bool containsWord(const string& word) {
		if (word.empty())
			throw runtime_error("Error, empty word.");
		TrieNode* node = findNode(word);
		return node != nullptr && node->getIsFinal();
	}

	// Retorna true si existe el camino del prefijo en el arbol, sin importar si ese
	// nodo es final de palabra. Lanza error si el prefijo esta vacio.
	bool containsPrefix(const string& prefix) {
		if (prefix.empty())
			throw runtime_error("Error, empty prefix.");
		return findNode(prefix) != nullptr;
	}

	// Retorna cuantas palabras distintas empiezan con el prefijo (0 si no existe).
	// Con el prefijo vacio retorna el total de palabras distintas.
	int prefixCount(const string& prefix) {
		TrieNode* node = findNode(prefix);
		return node == nullptr ? 0 : node->getPrefixCount();
	}
	// Elimina una palabra. Baja restando uno al prefixCount de cada nodo; en cuanto
	// uno llega a cero, borra ese nodo con todo lo que cuelga de el. Si la palabra es
	// prefijo de otras, el nodo se queda y solo deja de ser final. Lanza error si la
	// palabra no existe.
	void remove(const string& word) {
		if (!containsWord(word))
			throw runtime_error("Error, word not found.");
		TrieNode* node = root;
		node->decreaseCount();
		for (size_t i = 0; i < word.size(); i++) {
			unsigned char c = rankOf(word[i]);
			TrieNode* child = node->getChild(c);
			child->decreaseCount();
			if (child->getPrefixCount() == 0) {
				node->removeChild(c); // borra este nodo y todo lo que cuelga de él
				return;
			}
			node = child;
		}
		// la palabra es prefijo de otras: el nodo se queda
		node->setIsFinal(false);
		node->clearLines();
	}

	// Vacia el arbol por completo: libera todos los nodos y crea una raiz nueva.
	// Se usa al cargar otro archivo.
	void clear() {
		delete root;
		root = new TrieNode();
	}

	// Palabras en orden alfabético. El prefijo vacío devuelve todas.
	// Quien llama debe hacer delete de la lista.
	List<string>* getMatches(const string& prefix) {
		List<string>* result = new DLinkedList<string>();
		TrieNode* node = findNode(prefix);
		if (node == nullptr)
			return result;
		string current = prefix;
		getMatchesAux(node, current, result);
		return result;
	}

	// Palabras con exactamente "length" letras, sin filtrar después
	List<string>* getMatchesByLength(int length) {
		List<string>* result = new DLinkedList<string>();
		if (length < 1)
			return result;
		string current;
		getMatchesByLengthAux(root, current, length, result);
		return result;
	}

	// Nodo de una palabra (para sus líneas y frecuencia); nullptr si no es palabra
	TrieNode* getWordNode(const string& word) {
		TrieNode* node = findNode(word);
		return (node != nullptr && node->getIsFinal()) ? node : nullptr;
	}
};