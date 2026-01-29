#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Aquí guardo los datos en 3 matrices 2D porque el deber pide más de 2
// 1) libros: [i][0]=nombre, [i][1]=categoria
// 2) stock : [i][0]=stock disponible, [i][1]=cantidad prestada (acumulado)
// 3) prestamos: [i][0..4]=prestados por día (Lun..Vie)
vector<vector<string>> libros;
vector<vector<int>> stock;
vector<vector<int>> prestamos;

int leerEntero(string msg, int minV, int maxV) {
    // Esto lo hago para que no se rompa si ponen letras o se salen del rango
    int x;
    while (true) {
        cout << msg;
        cin >> x;

        if (!cin.fail() && x >= minV && x <= maxV) return x;

        cin.clear();
        cin.ignore(9999, '\n');
        cout << "Dato invalido. Intenta otra vez.\n";
    }
}

string leerLinea(string msg) {
    // Esto es para leer textos con espacios 
    cin.ignore(9999, '\n');
    string s;
    cout << msg;
    getline(cin, s);
    return s;
}

void mostrarLibros() {
    if (libros.empty()) {
        cout << "No hay libros registrados.\n";
        return;
    }

    cout << "\n=== LISTA DE LIBROS ===\n";
    for (int i = 0; i < (int)libros.size(); i++) {
        cout << i << ") " << libros[i][0]
             << " | Cat: " << libros[i][1]
             << " | Stock: " << stock[i][0]
             << " | Prestados: " << stock[i][1] << "\n";
    }
}

void guardarLibro() {
    // Guardar = agregar al final
    string nombre = leerLinea("Nombre del libro: ");
    string categoria = leerLinea("Categoria: ");
    int st = leerEntero("Stock (0..999): ", 0, 999);

    libros.push_back({nombre, categoria});
    stock.push_back({st, 0});
    prestamos.push_back({0, 0, 0, 0, 0});

    cout << "Listo, libro guardado.\n";
}

void insertarLibro() {
    // Insert lo uso porque el deber lo pide 
    if (libros.empty()) {
        cout << "No hay libros. Primero guarda alguno.\n";
        return;
    }

    int pos = leerEntero("Posicion donde insertar (0..N): ", 0, (int)libros.size());
    string nombre = leerLinea("Nombre del libro: ");
    string categoria = leerLinea("Categoria: ");
    int st = leerEntero("Stock (0..999): ", 0, 999);

    libros.insert(libros.begin() + pos, {nombre, categoria});
    stock.insert(stock.begin() + pos, {st, 0});
    prestamos.insert(prestamos.begin() + pos, {0, 0, 0, 0, 0});

    cout << "Libro insertado.\n";
}

void actualizarPrestamo() {
    // Esto es lo del prestamo: si hay stock, se resta y se registra el día
    if (libros.empty()) {
        cout << "No hay libros.\n";
        return;
    }

    mostrarLibros();
    int idx = leerEntero("Elige el ID del libro: ", 0, (int)libros.size() - 1);

    if (stock[idx][0] <= 0) {
        cout << "Ese libro esta agotado.\n";
        return;
    }

    int dia = leerEntero("Dia (1=Lun,2=Mar,3=Mie,4=Jue,5=Vie): ", 1, 5) - 1;

    stock[idx][0]--;
    stock[idx][1]++;
    prestamos[idx][dia]++;

    cout << "Prestamo registrado.\n";
}

void mostrarDisponibles() {
    bool alguno = false;
    cout << "\n=== DISPONIBLES ===\n";

    for (int i = 0; i < (int)libros.size(); i++) {
        if (stock[i][0] > 0) {
            alguno = true;
            cout << "- " << libros[i][0] << " (" << libros[i][1] << ") stock=" << stock[i][0] << "\n";
        }
    }

    if (!alguno) cout << "No hay libros disponibles.\n";
}

void modificarLibro() {
    // Aquí solo edito directo en la matriz, sin cosas raras
    if (libros.empty()) {
        cout << "No hay libros.\n";
        return;
    }

    mostrarLibros();
    int idx = leerEntero("Elige el ID del libro a modificar: ", 0, (int)libros.size() - 1);

    cout << "1) Cambiar nombre\n2) Cambiar categoria\n3) Cambiar stock\n";
    int op = leerEntero("Opcion: ", 1, 3);

    if (op == 1) {
        libros[idx][0] = leerLinea("Nuevo nombre: ");
    } else if (op == 2) {
        libros[idx][1] = leerLinea("Nueva categoria: ");
    } else {
        int nuevo = leerEntero("Nuevo stock (0..999): ", 0, 999);
        stock[idx][0] = nuevo;
    }

    cout << "Listo, actualizado.\n";
}

void eliminarLibro() {
    // Erase lo uso porque el deber lo pide 
    if (libros.empty()) {
        cout << "No hay libros.\n";
        return;
    }

    mostrarLibros();
    int idx = leerEntero("Elige el ID a eliminar: ", 0, (int)libros.size() - 1);

    libros.erase(libros.begin() + idx);
    stock.erase(stock.begin() + idx);
    prestamos.erase(prestamos.begin() + idx);

    cout << "Libro eliminado.\n";
}

void buscarLibro() {
    // Busqueda por nombre o categoria 
    if (libros.empty()) {
        cout << "No hay libros.\n";
        return;
    }

    cout << "1) Buscar por nombre\n2) Buscar por categoria\n";
    int op = leerEntero("Opcion: ", 1, 2);

    string q = leerLinea("Escribe lo que buscas: ");

    bool encontrado = false;
    cout << "\n=== RESULTADOS ===\n";

    for (int i = 0; i < (int)libros.size(); i++) {
        if ((op == 1 && libros[i][0].find(q) != string::npos) ||
            (op == 2 && libros[i][1].find(q) != string::npos)) {

            encontrado = true;
            cout << "- " << libros[i][0] << " | " << libros[i][1]
                 << " | stock=" << stock[i][0] << " | prestados=" << stock[i][1] << "\n";
        }
    }

    if (!encontrado) cout << "No encontre nada con eso.\n";
}

void ordenarLibros() {
    // Lo ordeno con burbuja par mayor facilidad 
    if (libros.size() < 2) {
        cout << "No hay suficientes libros para ordenar.\n";
        return;
    }

    cout << "1) Ordenar por nombre\n2) Ordenar por stock\n3) Ordenar por prestados\n";
    int op = leerEntero("Opcion: ", 1, 3);

    for (int i = 0; i < (int)libros.size() - 1; i++) {
        for (int j = 0; j < (int)libros.size() - 1; j++) {

            bool cambiar = false;

            if (op == 1 && libros[j][0] > libros[j + 1][0]) cambiar = true;
            if (op == 2 && stock[j][0] < stock[j + 1][0]) cambiar = true;
            if (op == 3 && stock[j][1] < stock[j + 1][1]) cambiar = true;

            if (cambiar) {
                // Si cambio el libro, también cambio su stock y sus prestamos para que no se mezclen
                swap(libros[j], libros[j + 1]);
                swap(stock[j], stock[j + 1]);
                swap(prestamos[j], prestamos[j + 1]);
            }
        }
    }

    cout << "Ordenado.\n";
}

void reportesAvanzados() {
    // Reportes pero hechos con sumas y comparaciones
    if (libros.empty()) {
        cout << "No hay libros.\n";
        return;
    }

    vector<int> totalPorLibro(libros.size(), 0);
    int totalPorDia[5] = {0, 0, 0, 0, 0};
    string dias[5] = {"Lunes","Martes","Miercoles","Jueves","Viernes"};

    for (int i = 0; i < (int)libros.size(); i++) {
        for (int d = 0; d < 5; d++) {
            totalPorLibro[i] += prestamos[i][d];
            totalPorDia[d] += prestamos[i][d];
        }
    }

    int mejorLibro = 0;
    for (int i = 1; i < (int)libros.size(); i++) {
        if (totalPorLibro[i] > totalPorLibro[mejorLibro]) mejorLibro = i;
    }

    int mejorDia = 0;
    for (int d = 1; d < 5; d++) {
        if (totalPorDia[d] > totalPorDia[mejorDia]) mejorDia = d;
    }

    cout << "\n=== REPORTES ===\n";
    cout << "Libro mas prestado: " << libros[mejorLibro][0]
         << " con " << totalPorLibro[mejorLibro] << " prestamos.\n";

    cout << "Dia mas activo: " << dias[mejorDia]
         << " con " << totalPorDia[mejorDia] << " prestamos.\n";

    cout << "\nAgotados:\n";
    bool hayAgotados = false;
    for (int i = 0; i < (int)libros.size(); i++) {
        if (stock[i][0] == 0) {
            hayAgotados = true;
            cout << "- " << libros[i][0] << "\n";
        }
    }
    if (!hayAgotados) cout << "No hay agotados.\n";
}

int main() {
    int op;
    do {
        cout << "\n===== MENU BIBLIOTECA =====\n";
        cout << "1) Guardar libro\n";
        cout << "2) Insertar libro\n";
        cout << "3) Registrar prestamo\n";
        cout << "4) Mostrar disponibles\n";
        cout << "5) Modificar libro\n";
        cout << "6) Eliminar libro\n";
        cout << "7) Buscar libro\n";
        cout << "8) Ordenar\n";
        cout << "9) Reportes\n";
        cout << "10) Mostrar todos\n";
        cout << "0) Salir\n";

        op = leerEntero("Elige opcion: ", 0, 10);

        switch (op) {
            case 1: guardarLibro(); break;
            case 2: insertarLibro(); break;
            case 3: actualizarPrestamo(); break;
            case 4: mostrarDisponibles(); break;
            case 5: modificarLibro(); break;
            case 6: eliminarLibro(); break;
            case 7: buscarLibro(); break;
            case 8: ordenarLibros(); break;
            case 9: reportesAvanzados(); break;
            case 10: mostrarLibros(); break;
        }

    } while (op != 0);

    cout << "Fin del programa.\n";
    return 0;
}
