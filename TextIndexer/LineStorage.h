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
Clase: LineStorage
	Almacena el texto original de cada línea del archivo en un arreglo dinámico de
    strings que se duplica al llenarse. Permite agregar una línea al final y obtener
    el texto de una línea por su número (empezando en 1) en tiempo constante, lo que
    evita volver a abrir el archivo al mostrar las líneas donde aparece una palabra.
*/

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

	// Duplica la capacidad del arreglo. Crea un arreglo nuevo del doble de tamaño,
	// copia las líneas existentes, libera el arreglo anterior y actualiza los
	// atributos. Se llama solo desde append cuando el arreglo está lleno.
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
	// Reserva el arreglo de strings con la capacidad inicial indicada y deja el
	// almacenamiento vacío.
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

	// agregamos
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

	// obtenemos el tamaño
	int getSize() {
		return size;
	}
};