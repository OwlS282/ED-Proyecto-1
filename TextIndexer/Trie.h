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

	// Devuelve el nodo donde termina el string, o nullptr si no existe
	TrieNode* findNode(const string& s) {
		TrieNode* node = root;
		for (size_t i = 0; i < s.size(); i++) {
			node = node->getChild(rankOf(s[i]));
			if (node == nullptr)
				return nullptr;
		}
		return node;
	}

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
	Trie() { root = new TrieNode(); }
	~Trie() { delete root; }

	static const int ALPHABET_SIZE = 33;
	static const int NOT_A_LETTER = 255;
	static unsigned char letterAt(int rank) {
		static const unsigned char ALPHABET[ALPHABET_SIZE] = {
			'a', 0xE1, 'b', 'c', 'd', 'e', 0xE9, 'f', 'g', 'h', 'i', 0xED,
			'j', 'k', 'l', 'm', 'n', 0xF1, 'o', 0xF3, 'p', 'q', 'r', 's',
			't', 'u', 0xFA, 0xFC, 'v', 'w', 'x', 'y', 'z'
		};
		return ALPHABET[rank];
	}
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

	Trie(const Trie&) = delete;
	void operator=(const Trie&) = delete;

	// Si la palabra ya existe solo agrega la línea; los contadores no cambian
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

	bool containsWord(const string& word) {
		if (word.empty())
			throw runtime_error("Error, empty word.");
		TrieNode* node = findNode(word);
		return node != nullptr && node->getIsFinal();
	}

	bool containsPrefix(const string& prefix) {
		if (prefix.empty())
			throw runtime_error("Eerror, empty prefix.");
		return findNode(prefix) != nullptr;
	}

	int prefixCount(const string& prefix) {
		TrieNode* node = findNode(prefix);
		return node == nullptr ? 0 : node->getPrefixCount();
	}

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