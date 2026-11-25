class dzwiek {
    public:
        int oktawa4[8];
        int pin = -1;
    
    void graj(int i) {
        tone(pin, oktawa4[i]);
    }

    void inicjuj(int i) {
        this->pin = i;
        pinMode(pin, OUTPUT);
    }

    void wycisz() {
        noTone(pin);
    }
    
    dzwiek() {
        this->oktawa4[0] = 262; // C4
        this->oktawa4[1] = 294; // D4
        this->oktawa4[2] = 330; // E4
        this->oktawa4[3] = 349; // F4
        this->oktawa4[4] = 392; // G4
        this->oktawa4[5] = 440; // A4
        this->oktawa4[6] = 494; // B4
        this->oktawa4[7] = 523; // C4
    }
};
