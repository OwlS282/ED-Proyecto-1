#pragma once

#include <string>
#include <stdexcept>

using std::string;
using std::runtime_error;

class LineStorage {
private:
	string* lines;
	int capacity;
	int size;

	void grow() {
		int newCapacity = capacity * 2;
		string* newLines = new string[newCapacity];
		for (int i = 0; i < size; i++)
			newLines[i] = lines[i];
		delete[] lines;
		lines = newLines;
		capacity = newCapacity;
	}

public:
	LineStorage(int initialCapacity = 1024) {
		capacity = initialCapacity;
		lines = new string[capacity];
		size = 0;
	}
	LineStorage(const LineStorage&) = delete;
	void operator=(const LineStorage&) = delete;
	~LineStorage() {
		delete[] lines;
	}

	void append(const string& line) {
		if (size == capacity)
			grow();
		lines[size] = line;
		size++;
	}

	// lineNumber empieza en 1, igual que en el Trie
	string get(int lineNumber) {
		if (lineNumber < 1 || lineNumber > size)
			throw runtime_error("Error, line out of range.");
		return lines[lineNumber - 1];
	}

	// libera la memoria y deja la estructura vacía
	void clear() {
		delete[] lines;
		capacity = 1024;
		lines = new string[capacity];
		size = 0;
	}

	int getSize() {
		return size;
	}
};