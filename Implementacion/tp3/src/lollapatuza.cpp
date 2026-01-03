#include "lollapatuza.h"

Lollapatuza::Lollapatuza(const map<IdPuesto, Puesto>& puestos, const set<Persona>& personas) {
    Puestos = completarInformacionDePuestos(puestos);
    Personas = get<0>(completarInformacionDePersonas(personas));
    rankingGastos = get<1>(completarInformacionDePersonas(personas));
    rankingStock = completarInformacionDeItems(puestos);
    masGasto = get<2>(completarInformacionDePersonas(personas));
    cp = personas;
}
map<IdPuesto, Puesto*> Lollapatuza::completarInformacionDePuestos(const map<IdPuesto, Puesto>& puestos) const{
    map<IdPuesto, Puesto*> diccPuestos;

    //Creacion de diccLog de tipo (IdPuesto, puntero(Puesto))
    for (const auto& puesto : puestos) {
        diccPuestos[puesto.first] = new Puesto(puesto.second);
    }

    return diccPuestos;
}

tuple<map<Persona, Consumos>, map<Nat, colaPrior<Persona>>, Persona> Lollapatuza::completarInformacionDePersonas(const set<Persona>& personas) {
    //Declaracion de variables a usar
    map<Persona, Consumos> diccPersonas;
    map<Nat, colaPrior<Persona>> rankingGastadores;
    auto it = personas.begin();
    Persona gastador = *it;

    //Itera sobre todas las personas que estan habilitadas para comprar en el evento
    for (const auto& personaActual : personas) {

        //Inicializa las compras de cada persona en 0
        diccPersonas[personaActual] = { 0, {} };
        rankingGastadores[0].encolar(personaActual);

        //Como el gasto de todos va a ser 0, se define al masGastador por menor ID
        if (personaActual < gastador ) {
            gastador = personaActual;
        }
    }

    return make_tuple(diccPersonas, rankingGastadores, gastador);
}


map<Producto, colaPrior<idstock>> Lollapatuza::completarInformacionDeItems(const map<IdPuesto, Puesto>& puestos)  const{
    map<Producto, colaPrior<idstock>> rankingPuestos;

    //Itera sobre la variable privada de Puestos
    for (auto & puesto : puestos) {
        //Toma uno de los <IdPuesto, puntero(Puesto)>
        IdPuesto idpuestoActual = puesto.first;
        Puesto puestoActual = puesto.second;

        //Toma el diccionario del Stock
        Stock stockPuesto = puestoActual.obtenerStockTotal();

        //Itera sobre cada par clave-significado (Item, Nat)
        for (auto & itStockPuesto : stockPuesto) {
            Producto item = itStockPuesto.first;
            Nat stockDisponible = itStockPuesto.second;

            //Se verifica si en el proceso de armado ya se habia registrado el ranking de cada item que compara
            //su stock en los distintos puestos que se vende
            if (!rankingPuestos.count(item)) {
                rankingPuestos[item].vacia();
            }

            //Se agrega el puesto en su posicion correspondiente del ranking, determinando la cantidad de stock, y en
            //caso de ser necesario, desempatando por el Id de los puestos.
            colaPrior<idstock> producto = rankingPuestos.at(item);
            idstock itemStock { idpuestoActual, stockDisponible };
            rankingPuestos[item].encolar(itemStock);
        }
    }

    return rankingPuestos;
}

const set<Persona>& Lollapatuza::personasLolla() const {
    return cp;
}

map<IdPuesto, Puesto*> Lollapatuza::obtenerPuestosLolla() const {
    return Puestos;
}

void Lollapatuza::registrarCompra(IdPuesto idpc, Persona p, Producto i, Nat n) {
    //Declaracion de las variables que se van a usar a lo largo de la funcion
    Puesto* puestoDeComida = Puestos[idpc];
    Consumos& consumosPersona = Personas[p];
    Nat descuentoCompra = puestoDeComida->obtenerDescuento(i, n);
    Nat costoCompra = puestoDeComida->obtenerPrecio(i) * (100 - descuentoCompra) / 100 * n;
    Nat stockAntesCompra = puestoDeComida->obtenerStock(i);

    //Como van a cambiar sus valores, se sacan a la persona y al puesto involucrados de la "competencia"
    //por masGastador y cantidad de stock del item, respectivamente
    sacarDelRankingStockTemporalmente(idpc, i, stockAntesCompra);
    sacarDelRankingTemporalmente(p);

    //Se lleva a cabo la compra
    puestoDeComida->Vender(p, i, n);

    //Se renueva la data correspondiente
    consumosPersona.gastoTotal += costoCompra;
    if (descuentoCompra == 0) {
        consumosPersona.sinDescuento[i].encolarN({idpc, puestoDeComida}, n);
    }
    Personas[p] = consumosPersona;
    actualizarRankingGastos(p);
    actualizarRankingStock(idpc, i, stockAntesCompra - n);
}

//Funcion corregida
void Lollapatuza::hackear(Persona p, Producto i) {
    //Declaracion de variables que se van a necesitar
    Consumos& consumosPersona = Personas[p];
    colaPrior<idPuntero>& puestosSinDescuento = consumosPersona.sinDescuento[i];
    IdPuesto idPuestoHackeado = puestosSinDescuento.proximo().id;
    Puesto* puestoHackeado = puestosSinDescuento.proximo().punteroP;
    Nat stockAntesHackeo = puestoHackeado->obtenerStock(i);

    //Como sus valores van a modificarse, se remueven temporalmente
    sacarDelRankingStockTemporalmente(idPuestoHackeado, i, stockAntesHackeo);
    sacarDelRankingTemporalmente(p);
    consumosPersona.gastoTotal -= puestoHackeado->obtenerGasto(p);

    //Se hace el hackeo en el puesto
    puestoHackeado->olvidarItem(p, i);

    //Se actualiza la data correspondiente
    consumosPersona.gastoTotal += puestoHackeado->obtenerGasto(p);
    puestosSinDescuento.desencolar();

    Personas[p] = consumosPersona;

    actualizarRankingGastos(p);
    actualizarRankingStock(idPuestoHackeado, i, stockAntesHackeo + 1);
}

Nat Lollapatuza::gastoTotal(Persona p) const {
    return Personas.at(p).gastoTotal;
}

Persona Lollapatuza::gastoMas() const {
    return masGasto;
}

IdPuesto Lollapatuza::menorStock(Producto i) const {
    const colaPrior<idstock>& rankingStockItem = rankingStock.at(i);
    idstock itemMenorStock = rankingStockItem.proximo();
    return itemMenorStock.id;
}

void Lollapatuza::sacarDelRankingTemporalmente(Persona p) {
    Nat gastoPersona = Personas[p].gastoTotal;
    colaPrior<Persona>& personasConEseGasto = rankingGastos[gastoPersona];
    personasConEseGasto.remover(p);

    if (personasConEseGasto.vacia()) {
        rankingGastos.erase(gastoPersona);
    }
}

void Lollapatuza::actualizarRankingGastos(Persona p) {
    Nat gastoPersona = Personas[p].gastoTotal;

    if (rankingGastos.count(gastoPersona) == 0) {
        rankingGastos[gastoPersona].vacia();
    }

    rankingGastos[gastoPersona].encolar(p);

    auto itUltimo = rankingGastos.rbegin();
    Persona personaMasGasto = (itUltimo->second).proximo();
    masGasto = personaMasGasto;

}

void Lollapatuza::sacarDelRankingStockTemporalmente(IdPuesto p, Producto i, Nat s){
    colaPrior<idstock>& rankingPuestosItem = rankingStock.at(i);
    idstock itemCant = {p, s};
    rankingPuestosItem.remover(itemCant);
}

//Correccion de funcion para que se cumpla la complejidad
void Lollapatuza::actualizarRankingStock(IdPuesto p, Producto i, Nat s) {
    colaPrior<idstock>& rankingPuestosItem = rankingStock.at(i);
    idstock itemCant = {p, s};
    rankingPuestosItem.encolar(itemCant);
}

Lollapatuza::~Lollapatuza() {
    for (auto p : Puestos) {
        delete p.second;
    }
}
