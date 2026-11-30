class oktawa: public program {
    public:
        int nuta = 1000;
        int poprzedniCzas = 0;
        int indeksNuty = 0;

    void nastepnaNuta() {
        this->indeksNuty++;
        if (this->indeksNuty >= 8)
            this->indeksNuty = 0;
    }

    void inicjuj() {}

    void aktualizuj() {
        if (this->active) {
            if (millis() - this->poprzedniCzas >= this->nuta) {
                this->nastepnaNuta();
                if (this->indeksNuty % 2 == 0) {
                    glosniki[1].wycisz();
                    glosniki[0].graj(indeksNuty);
                } else {
                    glosniki[0].wycisz();
                    glosniki[1].graj(indeksNuty);
                }
                this->poprzedniCzas = millis();
            }
        }
    }

    void zamknij() {
        glosniki[0].wycisz();
        glosniki[1].wycisz();
    }
};
