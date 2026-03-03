#include <iostream>

bool gleicheZiffern(int a, int b){
    if (a == b) return true;

    bool gefunden1[10] = {false};
    bool gefunden2[10] = {false};

    int aux_a = a;
    int aux_b = b;
    //falls die zahlen negativ sind
    if (aux_a<0) aux_a = -a;
    if (aux_b<0) aux_b = -b;

    //erste zahl - a
    if (aux_a == 0) {
        gefunden1[0] = true;
    }
    while (aux_a>0) {
        int ziffer = aux_a % 10;
        gefunden1[ziffer] = true;
        aux_a = aux_a / 10;
    }

    //zweite zahl - b
    if (aux_b == 0) {
        gefunden2[0] = true;
    }
    while (aux_b>0) {
        int ziffer = aux_b % 10;
        gefunden2[ziffer] = true;
        aux_b = aux_b / 10;
    }

    //vergleich zw den listen
    for (int i=0;i<10;i++) {
        if (gefunden1[i] != gefunden2[i]) {
            return false;
        }
    }

    return true;
}

//Aufgabe 6
//a - Primfaktoren

void losung_a() {
    int n;
    std::cout<<"Geben sie den gewunschten Zahl: ";
    std::cin>>n;

    std::cout<< n << " = ";
    int d = 2;
    bool erstes = true;

    if (n<2) {
        std::cout<< n;
    }
    else {
        int aux = n;
        while (aux>1) {
            int p = 0;
            while (aux%d == 0) {
                p = p+1;
                aux = aux/d;
            }
            if (p>0) {
                if (!erstes)
                    std::cout<<" * ";
                std::cout<< d << " ^ "<< p;
                erstes = false;
            }
            d = d+1;
            if (d*d > aux && aux>1) {
                if (!erstes) std::cout<<" * ";
                std::cout<< aux << " ^ 1 ";
                break;
            }
        }
    }
    std::cout<< std::endl;
}

//b - langste Teilfolge relativ prim
void losung_b() {
    int n, arr[100];
    std::cout<< "Geben sie den Anzahl von Elemente: ";
    std::cin>>n;

    if (n<=0) return;

    for (int i=0;i<n;i++) {
        std::cin>> arr[i];
    }

    int maxLen = 1; //die langste bis jetzt gefundene Teilfolge
    int currentLen = 1; //zahlt wv aufeinanderfolgende Elem. die Regel behalten
    int bestStart = 0; //fur den Anfang des grossten Teilfolge
    int currentStart = 0;

    for (int i=1;i<n;i++) {
        if (gleicheZiffern(arr[i], arr[i-1]))
            currentLen++;
        else {
            //falls kette gebrochen - prufen wir ob sie die grosste war
            if (currentLen > maxLen) {
                maxLen = currentLen;
                bestStart = currentStart;
            }
            currentLen = 1;
            currentStart = i;
        }
    }

    //letzte uberprufung fur die letzte teilfolge
    if (currentLen > maxLen) {
        maxLen = currentLen;
        bestStart = currentStart;
    }

    std::cout<<" Die langste Teilfolge mit gleichen Ziffern: ";
    for (int i=bestStart; i<bestStart+maxLen; i++) {
        std::cout<< arr[i] << " ";
    }
    std::cout<< std::endl;
}

int main() {
    losung_a();
    losung_b();
}