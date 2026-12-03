#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <Windows.h>
#include <stdexcept>
#include "BookParser.h"
#include "Trie.h"
#include "MaxHeap.h"
#include "Indexer.h"

using std::cout;
using std::string;
using std::cin;
using std::runtime_error;


void mensajeBienvenida()
{
	int op = 0;
	string basura;
	cout << "Bienvenido al sistema de busqueda con tries." << endl;
	cout << "El sistema consiste en que usted pueda realizar diferentes busquedas";
	cout << "en archivos de texto muy grandes." << endl;
	cout << "Entre las cosas que puede hacer estan: " << endl;
	cout << "- Cargar archivos propios" << endl;
	cout << "- Consultar por prefijos" << endl;
	cout << "- Buscar palabras" << endl;
	cout << "- Buscar por cantidad de letras" << endl;
	cout << "- Buscar palabras mas utilizadas" << endl;
	while (op != 1)
	{
		cout << "Cuando desee iniciar digite '1':  " << endl;
		if (!(cin >> op)) 
		{          
			cin.clear();             
			getline(cin, basura);    
			cout << "Por favor limitese a digitar alguno de los caracteres solicitados." << endl;
			op = 0;
			continue;
		}
		getline(cin, basura);       
		if (op != 1)
			cout << "Por favor limitese a digitar alguno de los caracteres solicitados." << endl;
	}
}

bool validarArchivo(const string& ruta)
{
	std::ifstream archivo(ruta);
	return archivo.is_open();
}

string solicitarArchivo()
{
	string archivo;
	cout << "Escriba la ruta en la que se encuentra el archico a utilizar: " << endl;
	getline(cin, archivo);
	if (!validarArchivo(archivo))
		throw runtime_error("La ruta del archivo es invalida");
	return archivo;
}
int escogerOpcion()
{
	int op = 0;
	string basura;
	cout << "Las opciones a realizar son: " << endl;
	cout << "1.  Consultar por prefijos" << endl;
	cout << "2.  Buscar palabras" << endl;
	cout << "3.  Buscar por cantidad de letras" << endl;
	cout << "4.  Buscar palabras mas utilizadas" << endl;
	cout << "5.  Cargar otro archivo" << endl;
	cout << "6.  Salir" << endl;
	while (op > 6 || op < 1)
	{
		cout << "Digite el numero designado a su eleccion: " << endl;
		if (!(cin >> op))
		{
			cin.clear();
			getline(cin, basura);
			cout << "Por favor limitese a digitar alguno de los caracteres solicitados." << endl;
			op = 0;
			continue;
		}
		getline(cin, basura);
		if (op > 6 || op < 1)
			cout << "Por favor limitese a digitar alguno de los caracteres solicitados." << endl;
	}
	return op;
}

bool incluirTextoCompleto()
{
	int op = 0;
	string basura;
	cout << "Desea incluir el texto completo de las lineas?" << endl;
	while (op > 2 || op < 1)
	{
		cout << "Digite '1' para si y '2' para no" << endl;
		if (!(cin >> op))
		{
			cin.clear();
			getline(cin, basura);
			cout << "Por favor limitese a digitar alguno de los caracteres solicitados." << endl;
			op = 0;
			continue;
		}
		getline(cin, basura);
		if (op > 2 || op < 1)
			cout << "Por favor limitese a digitar alguno de los caracteres solicitados." << endl;
	}
	return (op == 1);
}
int pantallaOarchivo()
{
	int op = 0;
	string basura;
	cout << "Desea que la salida se haga mediante un archivo o mediante la pantalla?" << endl;
	while (op > 2 || op < 1)
	{
		cout << "Digite '1' para pantalla y '2' para archivo" << endl;
		if (!(cin >> op))
		{
			cin.clear();
			getline(cin, basura);
			cout << "Por favor limitese a digitar alguno de los caracteres solicitados." << endl;
			op = 0;
			continue;
		}
		getline(cin, basura);
		if (op > 2 || op < 1)
			cout << "Por favor limitese a digitar alguno de los caracteres solicitados." << endl;
	}
	return op;
}
string crearArchivo()
{

}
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
int main()
{
	BookParser parser;
	Trie arbol;
	MaxHeap<Pair<int, string>> heap(1);
	LineStorage lineas;
	bool continuar = true;
	try
	{
		mensajeBienvenida();
		string ruta = solicitarArchivo(); 
		//parser.parseFile(ruta, arbol, heap);
		parser.parseFile(ruta, arbol, heap, lineas);
		while (continuar)
		{
			int op = escogerOpcion();
			if (op == 1)
			{
				string prex;
				cout << "Digite el prefijo a utilizar" << endl;
				getline(cin, prex);
				for (char& c : prex)
					toLowercase(c);
				List<string>* listaPrex;
				listaPrex = arbol.getMatches(prex);
				listaPrex->goToStart();
				while (!listaPrex->atEnd())
				{
					cout << listaPrex->getElement() << endl;
					listaPrex->next();
				}
				delete listaPrex;
			}
			else if (op == 2)
			{

			}
			else if (op == 3)
			{


			}
			else if (op == 4)
			{

			}
			else if (op == 5)
			{
				ruta = solicitarArchivo();
				//parser.parseFile(ruta, arbol, heap);
				parser.parseFile(ruta, arbol, heap, lineas);
			}
			else
			{
				cout << "Gracias por utilizar el sistema, hasta luego." << endl;
				continuar = false;
			}
		}
	}
	catch (const runtime_error& e)
	{
		cout << "Error capturado: " << e.what() << endl;
	}
	return 0;
}
