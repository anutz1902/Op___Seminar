#include <iostream>

bool istPrim(int n) {

    if (n<2) return false;
    if (n==2) return true;
    if (n%2==0) return false;
    for (int i=3;i*i<=n;i+=2) {
        if (n%i==0) return false;
    }
    return true;
}


//grosste gemeinsame Teiler
int cmmdc(int a, int b) {
    while (b!=0) {
        int r = a%b;
        a = b;
        b = r;
    }
    return a;
}

void losung_a() {
    int n;
    std::cout<<" Geben sie an, wie viele Primzahlen generiert werden sollen: ";
    std::cin>>n;

    int gefunden = 0;
    int zahl = 2;

    std::cout << "Die ersten " << n << " Primzahlen: ";
    while (gefunden < n) {
        if (istPrim(zahl)) {
            std::cout << zahl << " ";
            gefunden++;
        }
        zahl++;
    }
    std::cout << std::endl;
}

void losung_b() {
    int n, arr[100];
    std::cout<< "Geben sie die Anzahl der Elemente ein: ";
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
        if (cmmdc(arr[i], arr[i-1]) == 1)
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

    std::cout<<" Die langste relativ prime Teilfolge: ";
    for (int i=bestStart; i<bestStart+maxLen; i++) {
        std::cout<< arr[i] << " ";
    }
    std::cout<< std::endl;
}

int main() {
    losung_a();
    losung_b();
}