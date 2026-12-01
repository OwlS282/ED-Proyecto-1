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
	bool getIsFinal() {
		return isFinal;
	}
	void setIsFinal(bool value) {
		isFinal = value;
	}
	int getPrefixCount() {
		return prefixCount;
	}
	void setPrefixCount(int value) {
		prefixCount = value;
	}
	void increaseCount() {
		prefixCount++;
	}
	void decreaseCount() {
		prefixCount--;
	}
	void clearLines() {
		delete lines;
		lines = nullptr;
	}
	bool contains(unsigned char child) {
		return children != nullptr && children->contains(child);
	}
	void addChild(unsigned char child) {
		if (children == nullptr)
			children = new AVLDictionary<unsigned char, TrieNode*>();
		children->insert(child, new TrieNode());
	}
	void removeChild(unsigned char childTemp) {
		TrieNode* child = children->remove(childTemp);
		delete child;
	}
	TrieNode* getChild(unsigned char child) {
		if (children == nullptr)
			return nullptr;
		if (!children->contains(child))
			return nullptr;
		return children->getValue(child);
	}
	List<unsigned char>* getChildren() {
		if (children == nullptr)
			return new DLinkedList<unsigned char>();
		return children->getKeys();
	}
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
	void addLine(int line) {
		if (lastSeenLine == line) {
			return;
		}

		if (lines == nullptr)
			lines = new DLinkedList<int>();
		lines->append(line);
		lastSeenLine = line;
	}

	List<int>* getLines() {
		return lines;
	} // puede ser nullptr

	int getFrequency() {
		return this->frequency;
		//return lines == nullptr ? 0 : lines->getSize();
	}
};