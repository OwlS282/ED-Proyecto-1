#include <iostream>
#include <fstream>
#include <string>
#include <Windows.h>
#include "BookParser.h"
#include "Trie.h"
#include "MaxHeap.h"

int main()
{
	SetConsoleOutputCP(1252);  // ANSI
	SetConsoleCP(1252);
	std::string filePath = "books/Don-Quijote.txt";

	Trie trie;
	MaxHeap<Pair<int, string>> heap(1);

	BookParser parser;
	parser.parseFile(filePath, trie, heap);
	return 0;
}
