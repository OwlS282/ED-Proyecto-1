/*
Instituto Tecnologico de Costa Rica

Integrantes:	Owel Jafet Gutiérrez Ortiz,		2026800869
				Miranda Jiménez Alvarado,		2026008616
				Keishiro Gabriel Cubero Abe,	2026091245
				Eduardo Alfonso Moreno Pérez,	2025080891

Profesor : Mauricio Aviles Cisneros

Semana 18 : Proyecto 1 - Indización de Texto con Tries

Fecha de entrega : 01 / 12 / 2026

*/

/*
Clase: TextIndexer (main)
	........
*/
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <Windows.h>
#include <stdexcept>
#include <filesystem>
#include "BookParser.h"
#include "Trie.h"
#include "MaxHeap.h"
#include "Indexer.h"

using std::cout;
using std::string;
using std::cin;
using std::runtime_error;
using std::ofstream;


void mensajeBienvenida()
{
	int op = 0;
	string basura;
	cout << "Bienvenido al sistema de búsqueda con tries." << endl;
	cout << "El sistema consiste en que usted pueda realizar diferentes búsquedas ";
	cout << "en archivos de texto muy grandes." << endl;
	cout << "Entre las cosas que puede hacer están: " << endl;
	cout << "- Cargar archivos propios." << endl;
	cout << "- Consultar por prefijos." << endl;
	cout << "- Buscar palabras." << endl;
	cout << "- Buscar por cantidad de letras." << endl;
	cout << "- Buscar palabras mas utilizadas." << endl;
	while (op != 1)
	{
		cout << "Cuando desee iniciar digite '1':  " << endl;
		if (!(cin >> op))
		{
			if (cin.eof() || cin.bad())
				throw runtime_error("Fin de entrada.");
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
	cout << "Escriba la ruta en la que se encuentra el archivo a utilizar: " << endl;
	getline(cin, archivo);
	if (!validarArchivo(archivo))
		throw runtime_error("La ruta del archivo es inválida.");
	return archivo;
}
int escogerOpcion()
{
	int op = 0;
	string basura;
	cout << "Las opciones a realizar son: " << endl;
	cout << "1.  Consultar por prefijos." << endl;
	cout << "2.  Buscar palabra." << endl;
	cout << "3.  Buscar por cantidad de letras." << endl;
	cout << "4.  Buscar palabras más utilizadas." << endl;
	cout << "5.  Cargar otro archivo." << endl;
	cout << "6.  Salir" << endl;
	while (op > 6 || op < 1)
	{
		cout << "Digite el número designado a su eleccion: " << endl;
		if (!(cin >> op))
		{
			if (cin.eof() || cin.bad())
				throw runtime_error("Fin de entrada.");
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
			if (cin.eof() || cin.bad())
				throw runtime_error("Fin de entrada.");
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
			if (cin.eof() || cin.bad())
				throw runtime_error("Fin de entrada.");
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
std::filesystem::path carpetaProyecto()
{
	char ruta[MAX_PATH];
	DWORD longitud = GetModuleFileNameA(nullptr, ruta, MAX_PATH);
	if (longitud == 0 || longitud == MAX_PATH)
		throw runtime_error("No se pudo localizar la carpeta del programa.");
	std::filesystem::path carpeta = std::filesystem::path(ruta).parent_path();
	while (!std::filesystem::is_directory(carpeta / "books"))
	{
		if (carpeta == carpeta.root_path())
			throw runtime_error("No se encontro la carpeta books junto al programa o en sus carpetas superiores.");
		carpeta = carpeta.parent_path();
	}
	return carpeta;
}

string crearArchivo()
{
	time_t now = time(nullptr); 									   // obtenemos fecha y hora actual
	tm t; 															  // almacenamos los datos, año, dia, hora, seg
	localtime_s(&t, &now);											 // se convierte a horario local
	char buffer[32];												// reservamos el espacio para el archivo
	strftime(buffer, sizeof(buffer), "%Y-%m-%d_%H_%M_%S.txt", &t); // nos permite formatear la fecha
	std::filesystem::path base = carpetaProyecto() / buffer;
	for (unsigned int i = 0; ; i++)
	{
		std::filesystem::path archivo = i == 0 ? base : base.parent_path() /
			(base.stem().string() + "_" + std::to_string(i) + ".txt");
		HANDLE creado = CreateFileW(archivo.c_str(), GENERIC_WRITE, 0, nullptr,
			CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
		if (creado != INVALID_HANDLE_VALUE)
		{
			CloseHandle(creado);
			return archivo.string(); // return del nombre
		}
		DWORD error = GetLastError();
		if (error != ERROR_FILE_EXISTS && error != ERROR_ALREADY_EXISTS)
			throw runtime_error("No se pudo crear el archivo de salida.");
	}
}
template <typename Imprimir>
void guardarResultado(Imprimir imprimir)
{
	try
	{
		string nombreArchivo = crearArchivo();
		ofstream archivo(nombreArchivo);
		if (!archivo)
			throw runtime_error("No se pudo abrir el archivo de salida.");
		imprimir(archivo);
		archivo.close();
		if (!archivo)
			throw runtime_error("No se pudo escribir el archivo de salida.");
		cout << "El nombre del archivo creado es:  " << nombreArchivo << endl;
	}
	catch (const std::exception& e)
	{
		cout << "Error: " << e.what() << endl;
	}
}

string pedirString()
{
	string elemento = " ";
	cout << "Digite la palabra/prefijo a utilizar:  " << endl;
	if (!getline(cin, elemento))
		throw runtime_error("Fin de entrada.");
	while (elemento.empty())
	{
		cout << "Digite la palabra/prefijo:  " << endl;
		if (!getline(cin, elemento))
			throw runtime_error("Fin de entrada.");
		if (elemento.empty())
			cout << "Diguite una palabra/prefijo válido" << endl;
	}
	return elemento;
}
int obteneropcion4()
{
	int op = 0;
	string basura;
	cout << "Las opciones a realizar son: " << endl;
	cout << "1.  Conseguir TOP de palabras." << endl;
	cout << "2.  Regresar al menú principal" << endl;
	while (op > 2 || op < 1)
	{
		cout << "Digite el número designado a su eleccion: " << endl;
		if (!(cin >> op))
		{
			if (cin.eof() || cin.bad())
				throw runtime_error("Fin de entrada.");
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
void ImprimirOpcion1(ostream& modo, List<string>* listaPrex, Indexer& control, bool completo)
{
	if (listaPrex->getSize() == 0)
		modo << "No se encontraron coincidencias." << endl;
	else
	{
		listaPrex->goToStart();
		TrieNode* palabra;
		while (!listaPrex->atEnd())
		{
			palabra = control.getWordNode(listaPrex->getElement());
			modo << listaPrex->getElement() << ":" << palabra->getFrequency() << endl;
			if (completo)
			{
				List<int>* lineas;
				lineas = palabra->getLines();
				lineas->goToStart();
				while (!lineas->atEnd())
				{
					int num = lineas->getElement();
					modo << "Línea " << num << ": " << control.getLine(num) << endl;
					lineas->next();
				}
			}
			listaPrex->next();
		}
	}
}
void ImprimirOpcion2(ostream& modo, TrieNode*& coincidencia, Indexer& control, bool completo)
{
	if (coincidencia == nullptr)
		modo << "No se encontraron coincidencias." << endl;
	else
	{
		modo << "La frecuencia de aparición de la palabra es: " << coincidencia->getFrequency() << endl;
		modo << "Las líneas donde aparece son: " << endl;
		List<int>* lineas;
		lineas = coincidencia->getLines();
		lineas->goToStart();
		while (!lineas->atEnd())
		{
			int num = lineas->getElement();
			modo << "línea:  " << num << endl;
			if (completo)
			{
				modo << "Línea " << num << ": " << control.getLine(num) << endl;
			}
			lineas->next();
		}
	}
}
void ImprimirOpcion3(ostream& modo, List<string>*& coincidencias, Indexer& control, bool completo)
{
	if (coincidencias->getSize() == 0)
		modo << "No se encontraron coincidencias." << endl;
	else
	{
		TrieNode* palabra;
		coincidencias->goToStart();
		while (!coincidencias->atEnd())
		{
			palabra = control.getWordNode(coincidencias->getElement());
			modo << coincidencias->getElement() << ":" << palabra->getFrequency() << endl;
			if (completo)
			{
				List<int>* lineas;
				lineas = palabra->getLines();
				lineas->goToStart();
				while (!lineas->atEnd())
				{
					int num = lineas->getElement();
					modo << "Línea " << num << ": " << control.getLine(num) << endl;
					lineas->next();
				}
			}
			coincidencias->next();
		}
	}
}
void ImprimirOpcion4(ostream& modo, int top, Indexer& control, bool completo)
{
	List<Pair<int, string>>* TOP;
	TOP = control.getTop(top);
	modo << "El TOP " << top << " es: " << endl;
	TOP->goToStart();
	while (!TOP->atEnd())
	{
		Pair<int, string> par = TOP->getElement();
		modo << par.key << " : " << par.value << endl;
		if (completo)
		{
			TrieNode* palabra = control.getWordNode(par.value);
			List<int>* lineas = palabra->getLines();
			lineas->goToStart();
			while (!lineas->atEnd())
			{
				int num = lineas->getElement();
				modo << "Línea " << num << ": " << control.getLine(num) << endl;
				lineas->next();
			}
		}
		TOP->next();
	}
	delete TOP;
}
int main()
{
	SetConsoleOutputCP(1252);
	SetConsoleCP(1252);
	Indexer control;
	bool continuar = true;
	try
	{
		mensajeBienvenida();
		string ruta = solicitarArchivo();
		control.loadBook(ruta);
		control.loadIgnoreFile((carpetaProyecto() / "books" / "ignorar.txt").string());

		while (continuar)
		{
			int op = escogerOpcion();
			if (op == 1)
			{
				string prex = pedirString();
				bool textCompleto = incluirTextoCompleto();
				int archivoOpantalla = pantallaOarchivo();
				prex = control.toLower(prex);
				List<string>* listaPrex;
				listaPrex = control.getMatches(prex);
				if (archivoOpantalla == 1)
					ImprimirOpcion1(cout, listaPrex, control, textCompleto);
				if (archivoOpantalla == 2)
				{
					guardarResultado([&](ostream& archivo) {
						ImprimirOpcion1(archivo, listaPrex, control, textCompleto);
					});
				}
				delete listaPrex;
			}
			else if (op == 2)
			{
				string buscar = pedirString();
				bool textCompleto = incluirTextoCompleto();
				int archivoOpantalla = pantallaOarchivo();
				buscar = control.toLower(buscar);
				TrieNode* coincidencia = control.getWordNode(buscar);
				if (archivoOpantalla == 1)
					ImprimirOpcion2(cout, coincidencia, control, textCompleto);
				if (archivoOpantalla == 2)
				{
					guardarResultado([&](ostream& archivo) {
						ImprimirOpcion2(archivo, coincidencia, control, textCompleto);
					});
				}
			}
			else if (op == 3)
			{
				int letras = 0;
				string basura;
				bool textCompleto = incluirTextoCompleto();
				int archivoOpantalla = pantallaOarchivo();
				cout << "Digite la cantidad de letras de la palabra a buscar: " << endl;
				while (letras < 1)
				{
					cout << "Digite la cantidad de letras: " << endl;
					if (!(cin >> letras))
					{
						if (cin.eof() || cin.bad())
							throw runtime_error("Fin de entrada.");
						cin.clear();
						getline(cin, basura);
						cout << "Por favor limitese a digitar alguno de los caracteres solicitados." << endl;
						letras = 0;
						continue;
					}
					getline(cin, basura);
					if (letras < 1)
						cout << "Palabra inválida: No existen palabras con cero letras o menos" << endl;
				}
				List<string>* coincidencias;
				coincidencias = control.getMatchesByLength(letras);
				if (archivoOpantalla == 1)
					ImprimirOpcion3(cout, coincidencias, control, textCompleto);
				if (archivoOpantalla == 2)
				{
					guardarResultado([&](ostream& archivo) {
						ImprimirOpcion3(archivo, coincidencias, control, textCompleto);
					});
				}
				delete coincidencias;

			}
			else if (op == 4)
			{
				bool regresar = true;
				while (regresar)
				{
					int seleccion = obteneropcion4();
					if (seleccion == 1)
					{
						bool textCompleto = incluirTextoCompleto();
						int archivoOpantalla = pantallaOarchivo();
						int top = 0;
						string basura;
						while (top < 1)
						{
							cout << "Digite el top a utilizar: " << endl;
							if (!(cin >> top))
							{
								if (cin.eof() || cin.bad())
									throw runtime_error("Fin de entrada.");
								cin.clear();
								getline(cin, basura);
								cout << "Por favor limitese a digitar alguno de los caracteres solicitados." << endl;
								top = 0;
								continue;
							}
							getline(cin, basura);
							if (top < 1)
								cout << "No se puede realizar un Top menor que uno." << endl;
						}
						if (archivoOpantalla == 1)
							ImprimirOpcion4(cout, top, control, textCompleto);
						if (archivoOpantalla == 2)
						{
							guardarResultado([&](ostream& archivo) {
								ImprimirOpcion4(archivo, top, control, textCompleto);
							});
						}
					}
					else
						regresar = false;
				}
			}
			else if (op == 5)
			{
				ruta = solicitarArchivo();
				control.loadBook(ruta);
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
