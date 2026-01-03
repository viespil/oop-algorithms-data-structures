//
// Created by kuurt on 6/25/2023.
//

#include "../src/cola_de_prioridad.h"
#include "gtest-1.8.1/gtest.h"

using namespace std;

TEST(colaPrior, vacio){
    colaPrior<int> cola;
    ASSERT_TRUE(cola.vacia());
}

TEST(colaPrior, un_elemento){
    colaPrior<int> cola;
    cola.encolar(5);

    ASSERT_EQ(cola.proximo(), 5);
}

TEST(colaPrior, desencolar){
    colaPrior<int> cola;

    for(int i = 5; i >= 0; i--){
        cola.encolar(i);
    }

    for(int i = 0; i <= 5; i++){
        ASSERT_EQ(cola.proximo(), i);
        cola.desencolar();
    }

    ASSERT_TRUE(cola.vacia());
}

TEST(colaPrior, encolar_varios_iguales){
    colaPrior<int> cola;

    cola.encolar(6);
    cola.encolar(1);
    cola.encolar(1);
    cola.encolar(1);
    cola.encolar(5);

    ASSERT_EQ(cola.proximo(), 1);
    cola.desencolar();
    ASSERT_EQ(cola.proximo(), 1);
    cola.desencolar();
    ASSERT_EQ(cola.proximo(), 1);
    cola.desencolar();
    ASSERT_EQ(cola.proximo(), 5);
    cola.desencolar();
    ASSERT_EQ(cola.proximo(), 6);
    cola.desencolar();

    ASSERT_TRUE(cola.vacia());
}

TEST(colaPrior, encolar_n){
    colaPrior<int> cola;

    cola.encolarN(5,10);
    cola.encolar(1);

    ASSERT_EQ(cola.proximo(), 1);
    cola.desencolar();

    for(int i = 0; i < 10; i++){
        ASSERT_EQ(cola.proximo(), 5);
        cola.desencolar();
    }

    ASSERT_TRUE(cola.vacia());
}