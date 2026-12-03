#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include "Trie.h"
#include "MaxHeap.h"
#include "Pair.h"

class BookParser {
private:
    char toLowercase(char c) {
        switch (static_cast<unsigned char>(c)) {
        case 0xC1: return static_cast<char>(0xE1); // Á -> á
        case 0xC9: return static_cast<char>(0xE9); // É -> é
        case 0xCD: return static_cast<char>(0xED); // Í -> í
        case 0xD1: return static_cast<char>(0xF1); // Ñ -> ñ
        case 0xD3: return static_cast<char>(0xF3); // Ó -> ó
        case 0xDA: return static_cast<char>(0xFA); // Ú -> ú
        case 0xDC: return static_cast<char>(0xFC); // Ü -> ü
        default:
            if (c >= 'A' && c <= 'Z')
                return c + ('a' - 'A');
            return c;
        }   
    }

    void fillHeap(Trie& tree, MaxHeap<Pair<int, std::string>>& heap) {
        List<string>* words = tree.getMatches("");
        words->goToStart();
        while (!words->atEnd()) {
            string w = words->getElement();
            TrieNode* node = tree.getWordNode(w);
            Pair<int, std::string> p(node->getFrequency(), w);
            heap.insert(p);
            words->next();
        }
        delete words;
    }

public:
    void loadIgnoreFile(const std::string& path, Trie& ignored) {
        std::ifstream f(path);
        if (!f.is_open()) {
            std::cout << "Unable to open ignore file.\n";
            return;
        }
        ignored.clear();
        std::string line, word;
        while (std::getline(f, line)) {
            for (char c : line) {
                c = this->toLowercase(c);
                if (Trie::rankOf(c) == Trie::NOT_A_LETTER) {
                    if (!word.empty()) {
                        ignored.insert(word, 0);
                        word.clear();
                    }
                }
                else {
                    word += c;
                }
            }
            if (!word.empty()) {
                ignored.insert(word, 0);
                word.clear();
            }
        }
        f.close();
    }

    void parseFile(const std::string& filePath, Trie& tree, MaxHeap<Pair<int, std::string>>& heap) {
        std::ifstream file(filePath);

        if (!file.is_open()) {
            std::cout << "Unable to open file.\n";
            return;
        }

        tree.clear();
        heap.clear();

        std::string line;
        std::string word;
        int lineNumber = 0;
        while (std::getline(file, line)) {  // toma en cuenta lineas vacias como lineas
            //if (line.empty()) {
            //    continue;
            //}

            lineNumber++;
            for (char& c : line) {
                c = this->toLowercase(c);
                int idx = Trie::rankOf(c);

                if (idx == Trie::NOT_A_LETTER) {
                    if (!word.empty()) {
                        tree.insert(word, lineNumber);
                        word.clear();
                    }
                    continue;
                }
                else {
                    word += c;
                }
            }

            if (!word.empty()) {  // porsi
                tree.insert(word, lineNumber);
                word.clear();
            }
        }
        file.close();
        this->fillHeap(tree, heap);


        // Testing. Borrar luego.

        List<string>* prefixes = tree.getMatches("ga");
        //List<string>* prefixes = tree.getMatchesByLength(5);
        DLinkedList<string>* ll = dynamic_cast<DLinkedList<string>*>(prefixes);
        if (ll != nullptr) {
            ll->goToStart();
            while (!ll->atEnd()) {
                std::cout << ll->getElement() << " ";
                ll->next();
            }
        }

        DLinkedList<Pair<int, std::string>>* tops = dynamic_cast<DLinkedList<Pair<int, std::string>>*>(heap.getTop(500));
        tops->goToStart();
        while (!tops->atEnd()) {
            Pair<int, std::string> p = tops->getElement();
            std::cout << "\n" << p.key << " - " << p.value;
            tops->next();
        }
        delete tops;

        // Fin Testing.
    }
};

