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
Clase: BookParser
    Lee un archivo de texto en formato ANSI y lo carga en las estructuras del programa.
    Procesa el archivo línea por línea: guarda la línea original en el LineStorage,
    convierte las mayúsculas a minúsculas (incluidas tildes, ü y ñ), separa las palabras
    y las inserta en el Trie junto con su número de línea. Al terminar llena el MaxHeap
    con pares (frecuencia, palabra). También carga el archivo "ignorar.txt" en un Trie
    aparte con las palabras que no deben aparecer en el top.
*/

#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include "Trie.h"
#include "MaxHeap.h"
#include "Pair.h"
#include "LineStorage.h"

class BookParser {
private:
    // llena el MaxHeap con un par (frecuencia, palabra) por cada palabra
    // distinta del Trie. Obtiene todas las palabras con getMatches("") y consulta la
    // frecuencia de cada una en su nodo. Se llama al final de parseFile.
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
    // devuelve el carácter en minúscula. Convierte A-Z y también las mayúsculas
    // con tilde (Á, É, Í, Ó, Ú), la Ñ y la Ü, usando sus códigos del formato ANSI.
    // Cualquier otro carácter se devuelve sin cambios.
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

    // carga en el Trie ignored las palabras del archivo de palabras a ignorar
    // (ignorar.txt). Limpia el Trie antes de cargar. Recorre el archivo línea por línea,
    // pasa cada carácter a minúscula y separa las palabras en cualquier carácter que no sea
    // una letra. Las inserta con número de línea 0, porque aquí solo importa saber si la
    // palabra existe. Si el archivo no se puede abrir, lanza un error sin
    // modificar nada.
    void loadIgnoreFile(const std::string& path, Trie& ignored) {
        std::ifstream f(path);
        if (!f.is_open()) {
            throw std::runtime_error("No se pudo abrir el archivo de palabras a ignorar.");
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
        if (f.bad())
            throw std::runtime_error("Error al leer el archivo de palabras a ignorar.");
        f.close();
    }

    // lee el libro ubicado en filePath y llena las estructuras del programa.
    // Antes de cargar, limpia el Trie, el MaxHeap y el LineStorage. Procesa el archivo línea
    // por línea (las líneas vacías cuentan como línea): guarda el texto original en el
    // LineStorage, pasa los caracteres a minúscula, separa las palabras en cualquier carácter
    // que no sea una letra y las inserta en el Trie con su número de línea (empieza en 1).
    // Al terminar llena el MaxHeap con fillHeap. Si el archivo no se puede abrir, lanza
    // un error sin modificar las estructuras.
    void parseFile(const std::string & filePath, Trie & tree, MaxHeap<Pair<int, std::string>>&heap, LineStorage & lines) {
        std::ifstream file(filePath);

        if (!file.is_open()) {
            throw std::runtime_error("No se pudo abrir el archivo de texto.");
        }

        tree.clear();
        heap.clear();
        lines.clear();

        std::string line;
        std::string word;
        int lineNumber = 0;
        while (std::getline(file, line)) {  // toma en cuenta lineas vacias como lineas
            //if (line.empty()) {
            //    continue;
            //}

            lineNumber++;
            lines.append(line);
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
        if (file.bad())
            throw std::runtime_error("Error al leer el archivo de texto.");
        file.close();
        this->fillHeap(tree, heap);
    }
};

