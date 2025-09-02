#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Cliente {
    string nombre;
    double saldo;
};

struct Transaccion {
    string tipo;
    string clienteOrigen;
    string clienteDestino;
    double monto;
    double nuevoSaldo;
};

vector<Cliente> clientes;
vector<Transaccion> historial;

int buscarCliente(const string& nombre) {
    for (int i = 0; i < clientes.size(); i++) {
        if (clientes[i].nombre == nombre) {
            return i;
        }
    }
    return -1;
}

void agregarCliente() {
    if (clientes.size() >= 100) {
        cout << "Error: No se pueden agregar más clientes (límite alcanzado)." << endl;
        return;
    }
    string nombre;
    cout << "Nombre= ";
    cin >> nombre;
    if (buscarCliente(nombre) != -1) {
        cout << "El cliente ya existe." << endl;
        return;
    }
    clientes.push_back({nombre, 0.0});
    cout << "Cliente agregado exitosamente." << endl;
}

void listarClientes() {
    if (clientes.empty()) {
        cout << "No hay clientes registrados." << endl;
        return;
    }
    for (const auto& c : clientes) {
        cout << c.nombre << " " << fixed << setprecision(2) << c.saldo << endl;
    }
}

void consignar() {
    string nombre;
    double monto;
    cout << "Nombre= ";
    cin >> nombre;
    int idx = buscarCliente(nombre);
    if (idx == -1) {
        cout << "Cliente no encontrado." << endl;
        return;
    }
    cout << "Monto a consignar= ";
    cin >> monto;
    clientes[idx].saldo += monto;

    historial.push_back({"Consignar", nombre, "-", monto, clientes[idx].saldo});

    cout << "Consignacion exitosa." << endl;
}

void retirar() {
    string nombre;
    double monto;
    cout << "Nombre= ";
    cin >> nombre;
    int idx = buscarCliente(nombre);
    if (idx == -1) {
        cout << "Cliente no encontrado." << endl;
        return;
    }
    cout << "Monto a retirar= ";
    cin >> monto;
    if (clientes[idx].saldo < monto) {
        cout << "Fondos insuficientes." << endl;
        return;
    }
    clientes[idx].saldo -= monto;

    historial.push_back({"Retirar", nombre, "-", monto, clientes[idx].saldo});

    cout << "Retiro exitoso." << endl;
}

void transferir() {
    string origen, destino;
    double monto;
    cout << "Cliente origen= ";
    cin >> origen;
    cout << "Cliente destino= ";
    cin >> destino;
    int idxOrigen = buscarCliente(origen);
    int idxDestino = buscarCliente(destino);
    if (idxOrigen == -1 || idxDestino == -1) {
        cout << "Uno o ambos clientes no existen." << endl;
        return;
    }
    cout << "Monto= ";
    cin >> monto;
    if (clientes[idxOrigen].saldo < monto) {
        cout << "Fondos insuficientes." << endl;
        return;
    }
    clientes[idxOrigen].saldo -= monto;
    clientes[idxDestino].saldo += monto;

    historial.push_back({"Transferir", origen, destino, monto, clientes[idxOrigen].saldo});

    cout << "Transferencia exitosa." << endl;
}

void totales() {
    double total = 0;
    for (const auto& c : clientes) {
        total += c.saldo;
    }
    cout << "Total de saldos en el banco: " << fixed << setprecision(2) << total << endl;
}

void verHistorial() {
    if (historial.empty()) {
        cout << "No hay transacciones registradas." << endl;
        return;
    }
    for (const auto& h : historial) {
        cout << h.tipo << " | " << h.clienteOrigen;
        if (h.tipo == "Transferir") cout << " -> " << h.clienteDestino;
        cout << " | Monto: " << h.monto << " | Nuevo saldo: " << h.nuevoSaldo << endl;
    }
}

int main() {
    int opcion;
    do {
        cout << "\nMENU MI BANCO\n";
        cout << "1. Agregar cliente\n";
        cout << "2. Listar clientes\n";
        cout << "3. Consignar\n";
        cout << "4. Retirar\n";
        cout << "5. Transferir\n";
        cout << "6. Totales\n";
        cout << "7. Ver historial\n";
        cout << "0. Salir\n";
        cout << "opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: agregarCliente(); break;
            case 2: listarClientes(); break;
            case 3: consignar(); break;
            case 4: retirar(); break;
            case 5: transferir(); break;
            case 6: totales(); break;
            case 7: verHistorial(); break;
            case 0: cout << "Saliendo del programa..." << endl; break;
            default: cout << "Opcion invalida." << endl;
        }
    } while (opcion != 0);

    return 0;
}
