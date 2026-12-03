#pragma once

#include <string>
#include "BookParser.h"
#include "LineStorage.h"
#include "Trie.h"
#include "MaxHeap.h"
#include "Pair.h"
#include "DLinkedList.h"

using std::string;

class IndexerControl {
private:
	Trie trie;
	Trie ignored;
	MaxHeap<Pair<int, string>> heap;
	LineStorage lines;
	BookParser parser;

public:
	IndexerControl() : heap(1024) {}

	void loadBook(const string& path) {
		parser.parseFile(path, trie, heap, lines);
	}
	void loadIgnoreFile(const string& path) {
		parser.loadIgnoreFile(path, ignored);
	}
	string toLower(string text) {
		for (size_t i = 0; i < text.size(); i++)
			text[i] = parser.toLowercase(text[i]);
		return text;
	}
	List<string>* getMatches(const string& prefix) {
		return trie.getMatches(prefix);
	}
	List<string>* getMatchesByLength(int length) {
		return trie.getMatchesByLength(length);
	}
	TrieNode* getWordNode(const string& word) {
		return trie.getWordNode(word);
	}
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