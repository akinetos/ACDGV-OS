#include "silnik/dzwiek.h";
dzwiek glosniki[2];

#include "ArduinoJson.h";
#include "silnik/piksel.h";

#include "silnik/katalog.h";

#include "silnik/magistrala.h";
magistrala i2c;

#include "silnik/przestrzen.h";
int liczbaPrzestrzeni;
przestrzen * przestrzenie;

#include "silnik/animacja.h";
animacja animacja1;

#include "silnik/program.h";
const int maksymalnaLiczbaProgramow = 8;
program * programy[maksymalnaLiczbaProgramow];
int aktywnyProgram = -1;
int indeksOstatniegoProgramu = -1;

#include "wykonawca.h";
wykonawca agent;

#include "interfejs.h";
interfejs menu;

void setup() {
  Serial.begin(9600);

  glosniki[0].inicjuj(14);
  glosniki[1].inicjuj(12);

  katalog::inicjuj();

  const String sciezkaKonfiguracjiPrzestrzeni = "/config/przestrzenie/8.json";
  JsonArray & konfiguracjaPrzestrzeni = katalog::laduj(sciezkaKonfiguracjiPrzestrzeni);
  const int liczbaKanalow = przestrzen::policzKanaly(konfiguracjaPrzestrzeni);
  
  i2c.inicjuj(liczbaKanalow);

  agent.inicjujCzujniki();

  liczbaPrzestrzeni = konfiguracjaPrzestrzeni.size();
  przestrzenie = new przestrzen[liczbaPrzestrzeni];
  for (int i = 0; i < liczbaPrzestrzeni; i++)
    przestrzenie[i].inicjuj(konfiguracjaPrzestrzeni[i]);

  menu.inicjuj();

  //agent.wykonaj("[uruchom,logo]");
  //agent.wykonaj("[uruchom,instrument]");
}

void loop() {
  i2c.aktualizuj();

  for (int i = 0; i < liczbaPrzestrzeni; i++)
    przestrzenie[i].aktualizuj();

  menu.aktualizuj();

  animacja1.aktualizuj();

  for (int i = 0; i <= indeksOstatniegoProgramu; i++)
    programy[i]->aktualizuj();

  for (int i = 0; i < liczbaPrzestrzeni; i++)
    przestrzenie[i].czysc();

  for (int i = 0; i <= indeksOstatniegoProgramu; i++)
    programy[i]->rysuj();

  menu.rysuj();

  animacja1.rysuj();

  for (int i = 0; i < liczbaPrzestrzeni; i++)
    przestrzenie[i].rysuj();
}
