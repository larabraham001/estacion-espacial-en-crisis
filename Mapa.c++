#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Sala{
    int id;
    string nombre;
};

class Nave{
    private:
        vector<Sala> salas;
        vector<vector<int>> conexiones;

    public:

        void agregarSala(string nombre){
            Sala nueva;

            nueva.id = salas.size();
            nueva.nombre = nombre;

            salas.push_back(nueva);
            conexiones.push_back({});
        }

        void conectar(int a, int b){
            conexiones[a].push_back(b);
            conexiones[b].push_back(a);
        }

        void mostrarMapa(){
            cout << "\n=== MAPA DE LA NAVE ===\n";
            for(size_t i = 0; i < salas.size(); i++){
                cout << salas[i].nombre << " conecta con: ";

                for(int vecino : conexiones[i]){
                    cout << salas[vecino].nombre << " ";
                }

                cout << endl;
            }
        }

        void mostrarMovimientos(int salaActual){
            cout << "\nEstas en: "
                << salas[salaActual].nombre
                << endl;

            cout << "Puedes ir a:\n";

            for(int vecino : conexiones[salaActual]){
                cout<<vecino<<" - "<<salas[vecino].nombre<<endl;
            }
        }

        bool esVecina(int origen, int destino){
            for(int vecino : conexiones[origen]){
                if(vecino == destino)
                    return true;
            }

            return false;
        }

        string obtenerNombre(int id){
            return salas[id].nombre;
        }
};

int main(){
    Nave nave;

    nave.agregarSala("Puente");
    nave.agregarSala("Cafeteria");
    nave.agregarSala("Reactor");
    nave.agregarSala("Laboratorio");
    nave.agregarSala("Motores");
    nave.agregarSala("Seguridad");

    nave.conectar(0,1);
    nave.conectar(1,2);
    nave.conectar(1,3);
    nave.conectar(2,5);
    nave.conectar(3,5);
    nave.conectar(5,4);

    nave.mostrarMapa();

    int posicionJugador = 0;
    int destino;

    while(true){
        nave.mostrarMovimientos(posicionJugador);

        cout << "\nDestino (-1 para salir): ";
        cin >> destino;

        if(destino == -1)
            break;

        if(nave.esVecina(posicionJugador, destino)){
            posicionJugador = destino;

            cout << "\nTe moviste a "
                 << nave.obtenerNombre(posicionJugador)
                 << endl;
        }
        else
        {
            cout << "\nNo existe conexion.\n";
        }
    }

    return 0;
}