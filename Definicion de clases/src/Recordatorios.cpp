#include <iostream>
#include <list>

using namespace std;

using uint = unsigned int;

// Pre: 0 <= mes < 12
uint dias_en_mes(uint mes) {
    uint dias[] = {
        // ene, feb, mar, abr, may, jun
        31, 28, 31, 30, 31, 30,
        // jul, ago, sep, oct, nov, dic
        31, 31, 30, 31, 30, 31
    };
    return dias[mes - 1];
}

// Ejercicio 7, 8, 9 y 10

// Clase Fecha
class Fecha {
  public:
    Fecha(int mes, int dia);
    int mes();
    int dia();
    void incrementar_dia();
    #if EJ >= 9 // Para ejercicio 9
    bool operator==(Fecha o);
    #endif

  private:
    int mes_;
    int dia_;
};

Fecha::Fecha(int mes, int dia): mes_(mes), dia_(dia) {}

int Fecha::mes() {
    return mes_;
}

int Fecha::dia() {
    return dia_;
}

ostream& operator<<(ostream& os, Fecha f) {
    os << f.dia() << "/" << f.mes();
    return os;
}

#if EJ >= 9
bool Fecha::operator==(Fecha o) {
    return this->dia() == o.dia() && this->mes() == o.mes();
}

void Fecha::incrementar_dia() {
    if (dias_en_mes(mes_) == dia_) {
        dia_ = 1;
        mes_++;
    }
    else
        dia_++;
}

#endif

// Ejercicio 11, 12

class Horario {
    public:
        Horario(uint hora, uint min);
        uint hora();
        uint min();
        bool operator==(Horario h);
        bool operator<(Horario h);

    private:
        int hora_;
        int min_;
};

Horario::Horario(uint hora, uint min): hora_(hora), min_(min) {}

uint Horario::hora() {
    return hora_;
}

uint Horario::min() {
    return min_;
}

ostream& operator<<(ostream& os, Horario h) {
    os << h.hora() << ":" << h.min();
    return os;
}

bool Horario::operator==(Horario h) {
    return this->hora() == h.hora() && this->min() == h.min();
}

bool Horario::operator<(Horario h) {
    return (this->hora() < h.hora()) || (this->hora() == h.hora() && this->min() < h.min());
}


// Ejercicio 13

class Recordatorio {
    public:
        Recordatorio(Fecha fecha, Horario hora, string m);
        Fecha fecha();
        Horario horario();
        string mensaje();

    private:
        Fecha f_;
        Horario h_;
        string mensaje_;
};

Recordatorio::Recordatorio(Fecha fecha, Horario hora, string m): f_(fecha), h_(hora), mensaje_(m) {}

string Recordatorio::mensaje() {
    return mensaje_;
}

Fecha Recordatorio::fecha() {
    return f_;
}

Horario Recordatorio::horario() {
    return h_;
}

ostream& operator<<(ostream& os, Recordatorio r) {
    os << r.mensaje() << " @ " << r.fecha() << " " << r.horario();
    return os;
}


// Ejercicio 14

class Agenda {
public:
    Agenda(Fecha fecha_inicial);
    void agregar_recordatorio(Recordatorio rec);
    void incrementar_dia();
    list<Recordatorio> recordatorios_de_hoy();
    Fecha hoy();

private:
    Fecha f_;
    vector<Recordatorio> lr_;
};

Agenda::Agenda(Fecha fecha_inicial): f_(fecha_inicial) {}

void Agenda::agregar_recordatorio(Recordatorio rec) {
    lr_.push_back(rec);
}

void Agenda::incrementar_dia() {
    f_.incrementar_dia();
}

list <Recordatorio> Agenda::recordatorios_de_hoy() {
    list<Recordatorio> r_hoy;
    for (Recordatorio x: lr_) {
        if (x.fecha() == f_) {
            r_hoy.push_back(x);
        }
    }
    r_hoy.sort([](Recordatorio r1, Recordatorio r2) { return r1.horario() < r2.horario(); });
    return r_hoy;
}

Fecha Agenda::hoy() {
    return f_;
}

ostream& operator<<(ostream& os, Agenda a) {
    os << a.hoy() << "\n=====" <<""<<"\n";
    for (Recordatorio x: a.recordatorios_de_hoy()) {
        os << x<<"\n";
    }
    return os;
}
