#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <unordered_map>

// Ejemplo de implementación de una cola de prioridad como min_heap
struct Tarea {
    int id;
    int prioridad;
    // Por si dos tareas tienen la misma prioridad.
    int ordenLlegada;

    /**
     * Sobrecargamos el operador > para poder hacer comprobaciones entre tareas.
     * Si tienen prioridades diferentes, es mayor el que tenga mayor prioridad.
     * Si las prioridades son iguales, es mayor el que llegó antes.
     *
     * NOTA: si en vez de un min_heap queremos un max_heap, basta con cambiar las
     * comparaciones a < para que se ordenen en orden descendiente. El resto del código
     * tanto del struct como de la clase de abajo permanece igual.
     */
    bool operator>(const Tarea& otra) const {
        if (prioridad != otra.prioridad) {
            return prioridad > otra.prioridad;
        }
        return ordenLlegada > otra.ordenLlegada;
    }
};

class Scheduler {
    // Vector donde almacenamos los elementos de un heap. Es un árbol disfrazado de lista
    std::vector<Tarea> heap;
    // Mapa para almacenar posiciones y evitar búsquedas de nodos. O(1).
    // Key: ID Value: posición en el vector
    std::unordered_map<int, int> posicion;
    // Contador para enumerar el orden de llegada de los elementos
    int contadorGlobal = 0;

    // Métodos para obtener las posiciones del padre, izquierdo y derecho
    int padre(int i) { return (i - 1) / 2; }
    int izq(int i) { return (2 * i) + 1; }
    int der(int i) { return (2 * i) + 2; }

    // Intercambia dos elementos del heap y actualiza sus posiciones en el mapa.
    // Los parámetros de entradas son posiciones
    void intercambiar(int i, int j) {
        // Intercambiamos la posición del elemento en posición i con la posición de j
        posicion[heap[i].id] = j;
        // Intercambiamos la posición del elemento en posición j con la posición de i
        posicion[heap[j].id] = i;
        // Hacemos swap
        std::swap(heap[i], heap[j]);
    }

    // Flotar toma un elemento que se encuentra en un nivel mayor y lo
    // sube hasta su nivel correspondiente.
    void flotar(int i) {
        // Mientras que i sea positivo y lo que hay en el padre es mayor
        while (i > 0 && heap[padre(i)] > heap[i]) {
            // Subimos el nodo i a la posición del padre.
            intercambiar(i, padre(i));
            // Actualizamos el iterador a la nueva posición del nodo que queremos flotar.
            i = padre(i);
        }
    }

    // Hundir toma un elemento que se encuentra en un nivel menor al que le
    // corresponde y lo desplaza hacia abajo a su posición correcta.
    void hundir(int i) {
        // Como cada nivel tiene más hijos, tenemos que quedarnos con el menor
        // Asumo que el menor es el elemento que quiero hundir y compruebo con
        // el izquierdo y el derecho.
        int menor = i;
        int l = izq(i);
        int r = der(i);

        // Para comprobar si los elementos están en posiciones correctas del heap.
        int n = (int)heap.size();
        // Si el elemento a la izquierda es menor, el menor pasa a ser el izquierdo
        if (l < n && heap[menor] > heap[l]) menor = l;
        // Si el elemento a la derecha es menor, el menor pasa a ser el derecho
        if (l < n && heap[menor] > heap[r]) menor = r;

        // Si el menor ya no es el actual, lo intercambiamos
        if (menor != i) {
            intercambiar(i, menor);
            // Volvemos a hundirlo recursivamente.
            hundir(menor);
        }
    }

public:

    bool vacio() const { return heap.empty(); }

    // Encolar, crea una tarea nueva, la inserta al final y luego
    // la flota a su posición correcta.
    void encolar(int id, int prio) {
        // Creamos la tarea con orden de llegada inicializado al contador global.
        Tarea nueva = {id, prio, contadorGlobal++};
        // Añadimos la tarea nueva al final de la lista heap
        heap.push_back(nueva);
        // Actualizamos el valor de su posición en el mapa. Está al final, posición = size - 1
        posicion[id] = (int)heap.size() - 1;
        // Flotamos. Como está al final, flotamos el último elemento, en posición = size - 1
        flotar(heap.size() - 1);
    }

    // Actualiza la prioridad
    void actualizarPrioridad(int id, int nuevaPrio) {
        // Si el elemento no está indexado en posición, no lo creamos. Cancelamos
        if (posicion.find(id) != posicion.end()) return;

        // Obtenemos la posición del elemento al que queremos actualizar la prioridad
        int i = posicion[id];
        // Guardamos la prio antigua
        int prioAntigua = heap[i].prioridad;
        // Actualizamos a la nueva prioridad
        heap[i].prioridad = nuevaPrio;

        // Si la nueva prioridad es menor, flotamos. En caso contrario hundimos.
        if (nuevaPrio > prioAntigua) {
            flotar(i);
        }else {
            hundir(i);
        }
    }

    // Extrae la próxima tarea (top() y pop() a la vez)
    Tarea extraerSiguiente() {
        // Nos quedamos con la tarea que hay más arriba (la que hay que extraer)
        Tarea top = heap[0];
        // La eliminamos del map de posiciones
        posicion.erase(top.id);

        // Si hay más de un elemento en el heap
        if (heap.size() > 1) {
            // Idea clave: añadimos el último elemento al principio, eliminamos el último que
            // ahora está primero y hundimos el primero para que vuelva a su posición.

            // PASO 1: añadir el último elemento a la primera posición y actualizar su posición en el map
            heap[0] = heap.back();
            posicion[heap[0].id] = 0;
            // PASO 2: eliminamos el último elemento
            heap.pop_back();
            // PASO 3: hundimos el primer elemento para que vuelva a su posición
            hundir(0);
        }else {
            // Si hay solo un elemento, simplemente lo eliminamos.
            heap.pop_back();
        }

        return top;
    }
};
