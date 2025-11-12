#include <iostream>
#include <cstdlib> // para rand()
using namespace std;

int main() {
    srand(1); // semente fixa

    int pos1 = 1, pos2 = 1;
    bool fim = false;
    int turno = 1;

    cout << "=== JOGO DA GLORIA ===\n";
    cout << "Casas especiais:\n";
    cout << "5: Perde a vez | 10: Volta 3 | 15: Avanca 3 | 20: Joga novamente | 25: Espera ultrapassagem\n\n";

    bool perde1 = false, perde2 = false;
    bool espera1 = false, espera2 = false;

    while (!fim) {
        // se os dois estão esperando, desbloqueia
        if (espera1 && espera2) {
            cout << "\nAmbos estavam esperando ultrapassagem. São liberados!\n";
            espera1 = espera2 = false;
        }

        int &pos = (turno == 1 ? pos1 : pos2);
        int &posOutro = (turno == 1 ? pos2 : pos1);
        bool &perde = (turno == 1 ? perde1 : perde2);
        bool &espera = (turno == 1 ? espera1 : espera2);
        string nome = (turno == 1 ? "Jogador1" : "Jogador2");

        cout << "\n---------------------------------\n";
        cout << "Posicoes -> Jogador1: " << pos1 << " | Jogador2: " << pos2 << "\n";
        cout << "-- Vez de " << nome << " --\n";

        if (espera) {
            if (posOutro > pos) {
                cout << nome << " foi ultrapassado e volta a jogar!\n";
                espera = false;
            } else {
                cout << nome << " espera ser ultrapassado...\n";
                turno = (turno == 1 ? 2 : 1);
                continue;
            }
        }

        if (perde) {
            cout << nome << " perdeu a vez!\n";
            perde = false;
            turno = (turno == 1 ? 2 : 1);
            continue;
        }

        int dado = rand() % 6 + 1;
        cout << nome << " rolou o dado: " << dado << "\n";
        

        pos += dado;
        if (pos > 30) pos = 30 - (pos - 30);
        cout << nome << " foi para a casa " << pos << ".\n";

        if (pos == 30) {
            cout << "\n🎉 " << nome << " chegou à Glória e venceu o jogo! 🎉\n";
            fim = true;
            break;
        }

        bool jogaDeNovo = false;
        switch (pos) {
            case 5:  cout << "Perde a proxima vez!\n"; perde = true; break;
            case 10: cout << "Volta 3 casas!\n"; pos -= 3; if (pos < 1) pos = 1; break;
            case 15: cout << "Avanca 3 casas!\n"; pos += 3; if (pos > 30) pos = 30; break;
            case 20: cout << "Joga novamente!\n"; jogaDeNovo = true; break;
            case 25: cout << "Espera ser ultrapassado!\n"; espera = true; break;
        }

        if (!jogaDeNovo)
            turno = (turno == 1 ? 2 : 1);
        cin.get();   
        }



    return 0;
}

