
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <cctype>

using namespace std;

// ===================== Clase Paciente =====================
class Paciente {
private:
    int expediente;
    string nombre;
    string cedula;
    string telefono;

public:
    Paciente() : expediente(0) {}
    Paciente(int exp, const string& nom, const string& ced, const string& tel)
        : expediente(exp), nombre(nom), cedula(ced), telefono(tel) {}

    // Getters
    int getExpediente() const { return expediente; }
    const string& getNombre() const { return nombre; }
    const string& getCedula() const { return cedula; }
    const string& getTelefono() const { return telefono; }

    // Setters
    void setExpediente(int exp) { expediente = exp; }
    void setNombre(const string& nom) { nombre = nom; }
    void setCedula(const string& ced) { cedula = ced; }
    void setTelefono(const string& tel) { telefono = tel; }

    void mostrar() const {
        cout << "Expediente: " << expediente
             << ", Nombre: " << nombre
             << ", Cedula: " << cedula
             << ", Telefono: " << telefono << endl;
    }
}; 

// ===================== Clase Medico =====================
class Medico {
private:
    string nombre;
    string especialidad;

public:
    Medico() {}
    Medico(const string& nom, const string& esp)
        : nombre(nom), especialidad(esp) {}

    const string& getNombre() const { return nombre; }
    const string& getEspecialidad() const { return especialidad; }
    void setNombre(const string& nom) { nombre = nom; }
    void setEspecialidad(const string& esp) { especialidad = esp; }

    void mostrar() const {
        cout << "Nombre: " << nombre
             << ", Especialidad: " << especialidad << endl;
    }
}; // <-- IMPORTANTE: punto y coma

// ===================== Clase Consulta =====================
class Consulta {
private:
    int expedientePaciente;
    string nombreMedico;
    string fecha; // dd/mm/aaaa
    string hora;  // HH:mm

public:
    Consulta() : expedientePaciente(0) {}
    Consulta(int expPac, const string& nomMed, const string& f, const string& h)
        : expedientePaciente(expPac), nombreMedico(nomMed), fecha(f), hora(h) {}

    int getExpedientePaciente() const { return expedientePaciente; }
    const string& getNombreMedico() const { return nombreMedico; }
    const string& getFecha() const { return fecha; }
    const string& getHora() const { return hora; }

    void setExpedientePaciente(int exp) { expedientePaciente = exp; }
    void setNombreMedico(const string& nom) { nombreMedico = nom; }
    void setFecha(const string& f) { fecha = f; }
    void setHora(const string& h) { hora = h; }

    void mostrar() const {
        cout << "Expediente: " << expedientePaciente
             << ", Medico: " << nombreMedico
             << ", Fecha: " << fecha
             << ", Hora: " << hora << endl;
    }
}; 

// ===================== Clase SistemaClinica =====================
class SistemaClinica {
private:
    vector<Paciente> pacientes;
    vector<Medico> medicos;
    vector<Consulta> consultas;

    // ---------- Utilidades internas ----------
    static bool validarFecha(const string& fecha) {
        if (fecha.size() != 10) return false;
        // dd/mm/aaaa
        if (!isdigit(fecha[0]) || !isdigit(fecha[1]) || fecha[2] != '/' ||
            !isdigit(fecha[3]) || !isdigit(fecha[4]) || fecha[5] != '/' ||
            !isdigit(fecha[6]) || !isdigit(fecha[7]) ||
            !isdigit(fecha[8]) || !isdigit(fecha[9])) {
            return false;
        }
        return true;
    }

    int buscarPacientePorExpediente(int expediente) const {
        for (size_t i = 0; i < pacientes.size(); ++i)
            if (pacientes[i].getExpediente() == expediente) return (int)i;
        return -1;
    }

    int buscarPacientePorCedula(const string& cedula) const {
        for (size_t i = 0; i < pacientes.size(); ++i)
            if (pacientes[i].getCedula() == cedula) return (int)i;
        return -1;
    }

    int buscarMedicoPorNombre(const string& nombreMedico) const {
        for (size_t i = 0; i < medicos.size(); ++i)
            if (medicos[i].getNombre() == nombreMedico) return (int)i;
        return -1;
    }

    int buscarConsultaPorExpediente(int expediente) const {
        for (size_t i = 0; i < consultas.size(); ++i)
            if (consultas[i].getExpedientePaciente() == expediente) return (int)i;
        return -1;
    }

public:
    // ---------- PACIENTES ----------
    void registrarPaciente() {
        string nombre, cedula, telefono;
        cout << "Ingrese nombre del paciente: ";
        getline(cin, nombre);
        cout << "Ingrese cedula: ";
        getline(cin, cedula);

        if (buscarPacientePorCedula(cedula) != -1) {
            cout << "Error: Ya existe un paciente con esa cedula.\n";
            return;
        }

        cout << "Ingrese telefono: ";
        getline(cin, telefono);

        Paciente p;           // <--- 'p' TIENE TIPO (Paciente) DECLARADO ARRIBA
        int expediente = (int)pacientes.size() + 1;
        p.setExpediente(expediente);
        p.setNombre(nombre);
        p.setCedula(cedula);
        p.setTelefono(telefono);

        pacientes.push_back(p);
        cout << "Paciente registrado con expediente #" << expediente << endl;
    }

    void editarPaciente() {
        int expediente;
        cout << "Ingrese expediente del paciente a editar: ";
        cin >> expediente; cin.ignore();

        int id = buscarPacientePorExpediente(expediente);
        if (id == -1) { cout << "Paciente no encontrado.\n"; return; }

        string nombre, cedula, telefono;
        cout << "Nuevo nombre: "; getline(cin, nombre);
        cout << "Nueva cedula: "; getline(cin, cedula);
        cout << "Nuevo telefono: "; getline(cin, telefono);

        pacientes[id].setNombre(nombre);
        pacientes[id].setCedula(cedula);
        pacientes[id].setTelefono(telefono);
        cout << "Paciente actualizado.\n";
    }

    void eliminarPaciente() {
        int expediente;
        cout << "Ingrese expediente del paciente a eliminar: ";
        cin >> expediente; cin.ignore();

        int id = buscarPacientePorExpediente(expediente);
        if (id == -1) { cout << "Paciente no encontrado.\n"; return; }

        char confirm;
        cout << "¿Esta seguro de eliminar este paciente? (s/n): ";
        cin >> confirm; cin.ignore();

        if (tolower(confirm) == 's') {
            pacientes.erase(pacientes.begin() + id);
            cout << "Paciente eliminado.\n";
        } else {
            cout << "Operación cancelada.\n";
        }
    }

    
void mostrarPacientes() const {
    cout << "\n--- Lista de Pacientes ---\n";
    for (size_t i = 0; i < pacientes.size(); ++i) {
        pacientes[i].mostrar();
    }
}


    void buscarPaciente() const {
        string cedula;
        cout << "Ingrese cedula del paciente: ";
        getline(cin, cedula);
        int id = buscarPacientePorCedula(cedula);
        if (id != -1) {
            cout << "Encontrado: " << pacientes[id].getNombre()
                 << " (Expediente #" << pacientes[id].getExpediente() << ")\n";
        } else {
            cout << "Paciente no encontrado.\n";
        }
    }

    // ---------- MEDICOS ----------
    void registrarMedico() {
        string nombre, especialidad;
        cout << "Ingrese nombre del medico: ";
        getline(cin, nombre);
        if (buscarMedicoPorNombre(nombre) != -1) {
            cout << "Error: Ya existe un medico con ese nombre.\n";
            return;
        }
        cout << "Ingrese especialidad: ";
        getline(cin, especialidad);

        Medico m;
        m.setNombre(nombre);
        m.setEspecialidad(especialidad);
        medicos.push_back(m);
        cout << "Medico registrado.\n";
    }

    void editarMedico() {
        string nombre;
        cout << "Ingrese nombre del medico a editar: ";
        getline(cin, nombre);

        int id = buscarMedicoPorNombre(nombre);
        if (id == -1) { cout << "Medico no encontrado.\n"; return; }

        string esp;
        cout << "Nueva especialidad: ";
        getline(cin, esp);
        medicos[id].setEspecialidad(esp);
        cout << "Medico actualizado.\n";
    }

    void eliminarMedico() {
        string nombre;
        cout << "Ingrese nombre del medico a eliminar: ";
        getline(cin, nombre);

        int id = buscarMedicoPorNombre(nombre);
        if (id == -1) { cout << "Medico no encontrado.\n"; return; }

        char confirm;
        cout << "¿Esta seguro de eliminar este medico? (s/n): ";
        cin >> confirm; cin.ignore();

        if (tolower(confirm) == 's') {
            medicos.erase(medicos.begin() + id);
            cout << "Medico eliminado.\n";
        } else {
            cout << "Operación cancelada.\n";
        }
    }

   
void mostrarMedicos() const {
    cout << "\n--- Lista de Medicos ---\n";
    for (size_t i = 0; i < medicos.size(); ++i) {
        medicos[i].mostrar();
    }
}


    void buscarMedico() const {
        string nombre;
        cout << "Ingrese nombre del medico: ";
        getline(cin, nombre);

        int id = buscarMedicoPorNombre(nombre);
        if (id != -1) {
            cout << "Encontrado: " << medicos[id].getNombre()
                 << " (" << medicos[id].getEspecialidad() << ")\n";
        } else {
            cout << "Medico no encontrado.\n";
        }
    }

    // ---------- CONSULTAS ----------
    void programarConsulta() {
        int expediente;
        cout << "Ingrese expediente del paciente: ";
        cin >> expediente; cin.ignore();

        if (buscarPacientePorExpediente(expediente) == -1) {
            cout << "Error: El paciente no existe.\n";
            return;
        }

        string nombreMedico;
        cout << "Ingrese nombre del medico: ";
        getline(cin, nombreMedico);
        if (buscarMedicoPorNombre(nombreMedico) == -1) {
            cout << "Error: El medico no existe.\n";
            return;
        }

        string fecha, hora;
        cout << "Ingrese fecha (dd/mm/aaaa): ";
        getline(cin, fecha);
        if (!validarFecha(fecha)) {
            cout << "Error: Formato de fecha incorrecto.\n";
            return;
        }

        cout << "Ingrese Hora (HH:mm): ";
        getline(cin, hora);

       consultas.push_back(Consulta(expediente, nombreMedico, fecha, hora));
        cout << "Consulta programada.\n";
    }

    void editarConsulta() {
        int expediente;
        cout << "Ingrese expediente del paciente: ";
        cin >> expediente; cin.ignore();

        int id = buscarConsultaPorExpediente(expediente);
        if (id == -1) { cout << "Consulta no encontrada.\n"; return; }

        string nuevoMedico;
        cout << "Nuevo medico: ";
        getline(cin, nuevoMedico);
        if (buscarMedicoPorNombre(nuevoMedico) == -1) {
            cout << "Error: El medico no existe.\n";
            return;
        }
        consultas[id].setNombreMedico(nuevoMedico);

        string fecha;
        cout << "Nueva fecha (dd/mm/aaaa): ";
        getline(cin, fecha);
        if (!validarFecha(fecha)) {
            cout << "Error: Formato incorrecto.\n";
            return;
        }
        consultas[id].setFecha(fecha);

        string hora;
        cout << "Nueva Hora (HH:mm): ";
        getline(cin, hora);
        consultas[id].setHora(hora);

        cout << "Consulta actualizada.\n";
    }

    void eliminarConsulta() {
        int expediente;
        cout << "Ingrese expediente del paciente: ";
        cin >> expediente; cin.ignore();

        int id = buscarConsultaPorExpediente(expediente);
        if (id == -1) { cout << "Consulta no encontrada.\n"; return; }

        char confirm;
        cout << "¿Eliminar consulta? (s/n): ";
        cin >> confirm; cin.ignore();

        if (tolower(confirm) == 's') {
            consultas.erase(consultas.begin() + id);
            cout << "Consulta eliminada.\n";
        } else {
            cout << "Operacion cancelada.\n";
        }
    }

    
	void mostrarConsultas() const {
    cout << "\n--- Consultas ---\n";
    for (size_t i = 0; i < consultas.size(); ++i) {
        consultas[i].mostrar();
    }
}


   
void filtrarConsultasPorMedico() const {
    string nombre;
    cout << "Ingrese nombre del medico: ";
    getline(cin, nombre);

    cout << "\n--- Consultas del medico " << nombre << " ---\n";
    for (size_t i = 0; i < consultas.size(); ++i) {
        if (consultas[i].getNombreMedico() == nombre) {
            cout << "Paciente expediente: " << consultas[i].getExpedientePaciente()
                 << ", Fecha: " << consultas[i].getFecha() << endl;
        }
    }
}


  
void filtrarConsultasPorFecha() const {
    string fecha;
    cout << "Ingrese fecha (dd/mm/aaaa): ";
    getline(cin, fecha);

    cout << "\n--- Consultas en fecha " << fecha << " ---\n";
    for (size_t i = 0; i < consultas.size(); ++i) {
        if (consultas[i].getFecha() == fecha) {
            cout << "Paciente expediente: " << consultas[i].getExpedientePaciente()
                 << ", Medico: " << consultas[i].getNombreMedico() << endl;
        }
    }
}



    
// ---------- REPORTES ----------
void generarReportes() const {
    cout << "\n--- Reporte Estadistico ---\n";
    cout << "Total pacientes: " << pacientes.size() << endl;
    cout << "Total medicos: " << medicos.size() << endl;
    cout << "Total consultas: " << consultas.size() << endl;

    // Contador por nombre de medico
    map<string, int> contador;

  
    for (size_t i = 0; i < consultas.size(); ++i) {
        contador[consultas[i].getNombreMedico()]++;
    }

    string medicoTop = "";
    int maxConsultas = 0;

    
    for (map<string, int>::iterator it = contador.begin(); it != contador.end(); ++it) {
        if (it->second > maxConsultas) {
            maxConsultas = it->second;
            medicoTop = it->first;
        }
    }

    if (!medicoTop.empty()) {
        cout << "Medico mas consultado: " << medicoTop
             << " (" << maxConsultas << " consultas)\n";
    } else {
        cout << "No hay consultas registradas.\n";
    }
}


    // ---------- MENUS ----------
    void menuPacientes() {
        int op;
        do {
            cout << "\n--- Gestion de Pacientes ---\n"
                 << "1. Registrar\n"
                 << "2. Editar\n"
                 << "3. Eliminar\n"
                 << "4. Mostrar\n"
                 << "5. Buscar\n"
                 << "0. Volver\nOpcion: ";
            cin >> op; cin.ignore();
            switch (op) {
                case 1: registrarPaciente(); break;
                case 2: editarPaciente(); break;
                case 3: eliminarPaciente(); break;
                case 4: mostrarPacientes(); break;
                case 5: buscarPaciente(); break;
                case 0: break;
                default: cout << "Opcion invalida.\n";
            }
        } while (op != 0);
    }

    void menuMedicos() {
        int op;
        do {
            cout << "\n--- Gestion de Medicos ---\n"
                 << "1. Registrar\n"
                 << "2. Editar\n"
                 << "3. Eliminar\n"
                 << "4. Mostrar\n"
                 << "5. Buscar\n"
                 << "0. Volver\nOpcion: ";
            cin >> op; cin.ignore();
            switch (op) {
                case 1: registrarMedico(); break;
                case 2: editarMedico(); break;
                case 3: eliminarMedico(); break;
                case 4: mostrarMedicos(); break;
                case 5: buscarMedico(); break;
                case 0: break;
                default: cout << "Opcion invalida.\n";
            }
        } while (op != 0);
    }

    void menuConsultas() {
        int op;
        do {
            cout << "\n--- Gestion de Consultas ---\n"
                 << "1. Programar\n"
                 << "2. Editar\n"
                 << "3. Eliminar\n"
                 << "4. Mostrar\n"
                 << "5. Filtrar por Medico\n"
                 << "6. Filtrar por Fecha\n"
                 << "0. Volver\nOpcion: ";
            cin >> op; cin.ignore();
            switch (op) {
                case 1: programarConsulta(); break;
                case 2: editarConsulta(); break;
                case 3: eliminarConsulta(); break;
                case 4: mostrarConsultas(); break;
                case 5: filtrarConsultasPorMedico(); break;
                case 6: filtrarConsultasPorFecha(); break;
                case 0: break;
                default: cout << "Opcion invalida.\n";
            }
        } while (op != 0);
    }

    void menuReportes() {
        int op;
        do {
            cout << "\n--- Reportes ---\n"
                 << "1. Mostrar Pacientes\n"
                 << "2. Mostrar Medicos\n"
                 << "3. Mostrar Consultas\n"
                 << "4. Reporte Estadistico\n"
                 << "0. Volver\nOpcion: ";
            cin >> op; cin.ignore();
            switch (op) {
                case 1: mostrarPacientes(); break;
                case 2: mostrarMedicos(); break;
                case 3: mostrarConsultas(); break;
                case 4: generarReportes(); break;
                case 0: break;
                default: cout << "Opcion invalida.\n";
            }
        } while (op != 0);
    }

    void ejecutar() {
        int opcion;
        do {
            cout << "\n=== Sistema Clinica UTC ===\n"
                 << "1. Gestion de Pacientes\n"
                 << "2. Gestion de Medicos\n"
                 << "3. Gestion de Consultas\n"
                 << "4. Reportes y Estadisticas\n"
                 << "0. Salir\nOpcion: ";
            cin >> opcion; cin.ignore();
            switch (opcion) {
                case 1: menuPacientes(); break;
                case 2: menuMedicos(); break;
                case 3: menuConsultas(); break;
                case 4: menuReportes(); break;
                case 0: cout << "Saliendo del sistema...\n"; break;
                default: cout << "Opcion invalida.\n";
            }
        } while (opcion != 0);
    }
}; 


int main() {
   

    SistemaClinica app;
    app.ejecutar();
    return 0;
}

